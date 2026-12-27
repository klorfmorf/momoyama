"""Generate C headers and tables for sound banks, BGM, and SFX."""

from pathlib import Path

from tools.compile import bgm_tables
from tools.compile.se_header import sound_header
from tools.shared.bgm.script import parse as parse_bgm
from tools.shared.command_line import errors_to_exit, make_parser
from tools.shared.generated import header_lines, write_if_changed
from tools.shared.paths import DATA
from tools.shared.se.script import parse as parse_sounds
from tools.shared.sound.banks import Params, SoundList, sound_list

# Generated files, declared as outputs by configure.py
HEADER_FILES = (
    "sound.h",
    "sound_insts.inc",
    "sound_drums.inc",
    "sound_room.h",
    "se_tbl.h",
    bgm_tables.HEADER,
    bgm_tables.ENTRIES,
    bgm_tables.GROUP_ROWS,
    bgm_tables.COUNTS,
)


def all_headers(ctl_files: list[Path]) -> dict[str, list[str]]:
    sounds = sound_list()
    music = {
        bgm_tables.number_of(path): parse_bgm(path, sounds)
        for path in sorted((DATA / "bgm").glob("*.txt"))
    }
    effects = {
        path.stem: parse_sounds(path, sounds) for path in sorted((DATA / "se").glob("*.txt"))
    }
    return {
        "sound.h": count_header(sounds),
        "sound_insts.inc": instrument_table(sounds),
        "sound_drums.inc": drum_table(sounds),
        "sound_room.h": room_header(ctl_files),
        "se_tbl.h": sound_header(effects),
        **bgm_tables.tables(music),
    }


def count_header(sounds: SoundList) -> list[str]:
    lines = [
        f"#define SD_BANK_COUNT {len(sounds.banks)}",
        "// Number of banks with instrument parameters, which precede all other banks",
        f"#define SD_PARAM_BANK_COUNT {len(sounds.param_banks)}",
    ]
    return header_lines("sound", lines)


def room_header(ctl_files: list[Path]) -> list[str]:
    size = sum(path.stat().st_size for path in ctl_files)
    lines = [
        "// Combined .ctl files, loaded by SdSysInit",
        f"#define SD_BANKS_SIZE 0x{size:X}",
    ]
    return header_lines("sound_room", lines)


def instrument_table(sounds: SoundList) -> list[str]:
    declarations = {
        bank.name: f"static InstParam insts_{bank.name}[{len(bank.instruments)}]"
        for bank in sounds.param_banks
    }
    lines = [f"{declaration};" for declaration in declarations.values()]
    lines += ["", "static InstParam *insts[SD_PARAM_BANK_COUNT] = {"]
    lines += [f"    insts_{name}," for name in declarations]
    lines.append("};")

    for bank in sounds.param_banks:
        lines += ["", f"{declarations[bank.name]} = {{"]
        for instrument in bank.instruments:
            if instrument.params:
                lines.append(f"    {params_c(instrument.params)},  // {instrument.name}")
        lines.append("};")
    return lines


def drum_table(sounds: SoundList) -> list[str]:
    lines = []
    for drum in sounds.drums.values():
        values = f"{drum.instrument.number}, {params_c(drum.params)}"
        lines.append(f"    {{ {values} }},  // {drum.name}: {drum.instrument.name}")
    return lines


def params_c(params: Params) -> str:
    return f"{{ {', '.join(map(str, params))} }}"


def main() -> None:
    parser = make_parser(__doc__)
    parser.add_argument("folder", type=Path, help="output directory")
    parser.add_argument("banks", type=Path, nargs="+", help=".ctl files of all banks")
    args = parser.parse_args()
    with errors_to_exit():
        for name, lines in all_headers(args.banks).items():
            write_if_changed(args.folder / name, lines)


if __name__ == "__main__":
    main()
