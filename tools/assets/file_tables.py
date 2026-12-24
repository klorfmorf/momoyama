from collections.abc import Callable
from dataclasses import dataclass
from itertools import groupby

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import File, files
from tools.assets.generated import header_lines, to_bytes, write_if_changed
from tools.assets.paths import DATA
from tools.assets.scenario.script import wave_order
from tools.assets.sound.banks import Params, SoundList, sound_list
from tools.assets.symbol_files import load_textures, load_wave

FOLDER = DATA / "files"

FIRST_TEXTURE = 0x8000


@dataclass(frozen=True)
class NumberedTexture:
    name: str
    number: int
    file: File

    @property
    def enum(self) -> str:
        return f"TEX_{self.name.upper()}"


type Resources = dict[File, list[tuple[NumberedTexture, str]]]


@dataclass(frozen=True)
class Game:
    files: list[File]
    textures: list[NumberedTexture]
    resources: Resources
    sounds: SoundList


def load_game() -> Game:
    textures = number_textures()
    return Game(files(), textures, find_resources(textures), sound_list())


def number_textures() -> list[NumberedTexture]:
    names = [(texture.name, file) for file in files() if file.kind == "pic" for texture in load_textures(file.name)]
    if len({name for name, _ in names}) != len(names):
        raise AssetError("two textures have the same name")
    return [NumberedTexture(name, number, file) for number, (name, file) in enumerate(names, start=FIRST_TEXTURE)]


def find_resources(textures: list[NumberedTexture]) -> Resources:
    by_name = {texture.name: texture for texture in textures}
    resources: Resources = {}
    for file in files():
        if file.kind not in ("wave", "buffers"):
            continue
        found = []
        for buffer in load_wave(file.name).buffers:
            if buffer.pic not in by_name:
                raise AssetError(f"{file.name}: {buffer.name}: there is no texture {buffer.pic}")
            found.append((by_name[buffer.pic], buffer.name))
        if len({texture for texture, _ in found}) != len(found):
            raise AssetError(f"{file.name}: a texture has two buffers")
        if found:
            resources[file] = found
    return resources


def rows(items: list[str], count: int) -> list[str]:
    return [f"    {', '.join(items[i : i + count])}," for i in range(0, len(items), count)]


def end_enum(lines: list[str], name: str) -> list[str]:
    return [*lines[:-1], lines[-1].removesuffix(","), f"}} {name};"]


def enums(game: Game) -> list[str]:
    lines = [
        "#ifndef DATA_FILES_ENUMS_H",
        "#define DATA_FILES_ENUMS_H",
        "",
        "// Index into vram_table and rom_table",
        "typedef enum File {",
        *(f"    {file.enum} = {file.number}," for file in game.files),
    ]
    lines = end_enum(lines, "File")
    lines += [
        "",
        f"#define FILE_END {len(game.files) + 1}",
        "",
        "// Index into tex_offsets, plus 0x8000: the textures in data/tex by name",
        "typedef enum TextureId {",
    ]
    for file, group in groupby(game.textures, key=lambda texture: texture.file):
        lines.append(f"    // {file.name}")
        lines += [f"    {texture.enum} = 0x{texture.number:04X}," for texture in group]
    lines = end_enum(lines, "TextureId")
    return [
        *lines,
        "",
        f"#define TEX_END 0x{FIRST_TEXTURE + len(game.textures):04X}",
        "",
        "#endif  // DATA_FILES_ENUMS_H",
    ]


def segments(game: Game) -> list[str]:
    return [
        *(f"DECLARE_SEGMENT(sound_{bank}_{half});" for half in ("ctl", "tbl") for bank in game.sounds.banks),
        *(
            f"DECLARE_{'' if file.in_rom else 'BSS_'}SEGMENT({file.name});"
            for file in game.files
            if file.kind != "memory"
        ),
    ]


def segment_rows(game: Game) -> list[str]:
    groups = [list(group) for _, group in groupby(game.files, key=lambda file: file.group)]
    ends = [*(group[0].enum for group in groups[1:]), "FILE_END"]
    lines = [f"    {end}, 0x{group[0].segment:02X}," for group, end in zip(groups, ends, strict=True)]
    return [*lines, "    0, 0x00,"]


def ram_rows(game: Game) -> list[str]:
    lines = []
    for file in game.files:
        if file.area:
            lines.append("    0x{:08X}, 0x{:08X},".format(*file.area))
        else:
            kind = "RAM" if file.in_rom else "BSS"
            lines.append(f"    FILE_{kind}_START({file.name}), FILE_{kind}_END({file.name}),")
    return lines


def rom_rows(game: Game) -> list[str]:
    first = game.files[0]
    if not first.in_rom:
        raise AssetError(f"{first.name}: the first file has to be in the ROM")
    items = []
    last = first
    for file in game.files:
        if file.in_rom:
            last = file
            items.append(f"FILE_ROM_START({file.name})")
        else:
            items.append(f"FILE_ROM_END({last.name})")
    return rows([*items, f"FILE_ROM_END({last.name})"], 4)


def texture_file_rows(game: Game) -> list[str]:
    firsts = {texture.file: texture for texture in reversed(game.textures)}
    lines = [f"    {texture.enum}, {file.enum}," for file, texture in reversed(firsts.items())]
    return [*lines, "    0x0000, 0x0000,"]


def texture_offset_rows(game: Game) -> list[str]:
    lines = []
    for file, group in groupby(game.textures, key=lambda texture: texture.file):
        lines.append(f"    // {file.name}")
        lines += rows([f"TEX_OFFSET({texture.name})" for texture in group], 3)
    return [*lines, "    0x00000000,"]


def resource_lists(game: Game) -> list[str]:
    lines = []
    for file, buffers in game.resources.items():
        lines.append(f"static unsigned int {file.name}_textures[] = {{")
        lines += rows([f"TEXTURE({texture.enum}, {name})" for texture, name in buffers], 2)
        lines += ["    0x00000000,", "};", ""]
    return lines[:-1]


def resource_rows(game: Game) -> list[str]:
    return rows(
        [f"{file.name}_textures" if file in game.resources else "&no_textures" for file in game.files],
        4,
    )


def scenario_rows(game: Game) -> list[str]:
    return rows([file.enum for file in wave_order([file for file in game.files if file.kind == "scenario"])], 4)


def sound_counts(game: Game) -> list[str]:
    return header_lines(
        "sound",
        [
            "// The banks of instruments, from config/usa/sound.txt",
            f"#define SD_BANK_COUNT {len(game.sounds.banks)}",
            "// The first banks have an InstParam for each instrument",
            f"#define SD_PARAM_BANK_COUNT {len(game.sounds.param_banks)}",
        ],
    )


def bank_rows(macro: str) -> Callable[[Game], list[str]]:
    return lambda game: rows([macro.format(bank) for bank in game.sounds.banks], 2)


def params_text(params: Params) -> str:
    return f"{{ {', '.join(map(str, params))} }}"


def instrument_tables(game: Game) -> list[str]:
    banks = {f"insts_{bank.name}[{len(bank.instruments)}]": bank for bank in game.sounds.param_banks}
    lines = [f"static InstParam {table};" for table in banks]
    lines += ["", "static InstParam *insts[SD_PARAM_BANK_COUNT] = {"]
    lines += [*rows([f"insts_{bank.name}" for bank in banks.values()], 2), "};"]
    for table, bank in banks.items():
        lines += ["", f"static InstParam {table} = {{"]
        lines += [f"    {params_text(item.params)},  // {item.name}" for item in bank.instruments if item.params]
        lines.append("};")
    return lines


def drum_rows(game: Game) -> list[str]:
    return [
        f"    {{ {drum.instrument.number}, {params_text(drum.params)} }},  // {drum.name}: {drum.instrument.name}"
        for drum in game.sounds.drums.values()
    ]


TABLES: dict[str, Callable[[Game], list[str]]] = {
    "enums.h": enums,
    "segments.h": segments,
    "rom_file_segments.inc": segment_rows,
    "rom_file_ram.inc": ram_rows,
    "rom_file_rom.inc": rom_rows,
    "wave_uty_texture_files.inc": texture_file_rows,
    "wave_uty_texture_offsets.inc": texture_offset_rows,
    "wave_uty_textures.inc": resource_lists,
    "wave_uty_texture_table.inc": resource_rows,
    "scenario_file_ids.inc": scenario_rows,
    "sound.h": sound_counts,
    "sd_main_bank_rom_starts.inc": bank_rows("FILE_ROM_START(sound_{}_ctl)"),
    "sd_main_bank_rom_ends.inc": bank_rows("FILE_ROM_END(sound_{}_ctl)"),
    "sd_main_wave_rom_starts.inc": bank_rows("sound_{}_tbl_ROM_START"),
    "sd_sub2_insts.inc": instrument_tables,
    "sd_sub2_drums.inc": drum_rows,
}


def main() -> None:
    make_parser("Write the file and sound tables to data/files/.").parse_args()
    with errors_to_exit():
        game = load_game()
        for name, table in TABLES.items():
            write_if_changed(FOLDER / name, to_bytes(table(game)))


if __name__ == "__main__":
    main()
