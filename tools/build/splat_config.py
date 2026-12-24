import re
import struct
from difflib import get_close_matches
from itertools import batched, pairwise
from pathlib import Path
from typing import Any

import yaml

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import File, files, numbers
from tools.assets.generated import to_bytes, write_if_changed
from tools.assets.paths import DATA, ROOT, shown
from tools.assets.rom_files import rom_files
from tools.assets.scenario.script import script_name
from tools.assets.sound.banks import sound_list
from tools.assets.sound.original import Names
from tools.assets.symbol_files import load_wave, textures_path, wave_path
from tools.build.rom import SIGNATURE, FileTable
from tools.build.sound_segments import NOT_IN_ROM, bank_segments, bgm_entries

ANY_SIZE = 16

ACTOR_VRAM = 0x08000000


class RomTables:
    def __init__(self, rom: bytes) -> None:
        table = FileTable(rom)
        offsets = table.offsets
        count = len(offsets) - 1
        if count != len(rom_files()):
            raise AssetError(f"config/usa/rom_files.txt has {len(rom_files())} files, but the original ROM {count}")
        addresses = struct.unpack_from(f">{2 * count}I", rom, table.position - len(SIGNATURE) - 4 - 8 * count)
        self.rom = dict(zip(rom_files(), pairwise(offsets), strict=True))
        self.ram = dict(zip(rom_files(), batched(addresses, 2), strict=True))
        self.end = offsets[-1]
        for name, file in rom_files().items():
            if re.fullmatch(r"file_\d+", name) and name != f"file_{file.number}":
                raise AssetError(f"config/usa/rom_files.txt: {name} is file {file.number} in the ROM")

    def rom_range(self, file: File) -> tuple[int, int]:
        return self.rom.get(file.name, (self.end, self.end))

    def ram_range(self, file: File) -> tuple[int, int]:
        start = ACTOR_VRAM if file.kind == "code" else file.segment << 24
        return self.ram.get(file.name, (start, start))


def code_sources(file: File) -> list[str]:
    if file.source is None:
        raise AssetError(f"config/files.txt: {file.name}: code that is not in the original ROM needs source:")
    return file.source.split(",")


def sources(file: File) -> list[Path]:
    match file.kind:
        case "wave" | "buffers":
            return [wave_path(file.name)]
        case "pic" | "tex":
            return [textures_path(file.name)]
        case "scenario":
            return [DATA / "txt" / script_name(file.source or file.name)]
        case "enemy":
            return [DATA / "enemy" / f"{file.name}.txt"]
        case "ocs" | "demo_keys":
            return [DATA / file.kind / f"{file.name}.c"]
        case "code":
            return [ROOT / "src" / f"{name}.c" for name in code_sources(file)]
        case _:
            return []


def check_sources(file: File) -> None:
    if missing := [str(shown(path)) for path in sources(file) if not path.exists()]:
        guess = get_close_matches(file.name, rom_files(), n=1)
        raise AssetError(
            f"config/files.txt: {file.name} is no file of the original ROM{f' (is it {guess[0]}?)' if guess else ''}, "
            f"and there is no {', '.join(missing)}"
        )


def segment(file: File, tables: RomTables) -> dict[str, Any]:
    start, end = tables.rom_range(file)
    vram, vram_end = tables.ram_range(file)
    if file.kind != "code" and vram != file.segment << 24:
        raise AssetError(f"config/files.txt: {file.name} has to be in segment 0x{vram >> 24:02X}")
    bss_start = vram + end - start
    subsegments: list[dict[str, Any] | list[Any]] = []
    if file.kind == "wave":
        refs = [ref for ref in rom_files()[file.name].refs if ref in numbers()] if file.name in rom_files() else []
        subsegments.append({"start": start, "type": "wave", "name": f"wave/{file.name}", "refs": refs})
    elif file.kind in ("pic", "tex"):
        subsegments.append([start, "pic", file.name])
    elif file.kind == "scenario":
        subsegments.append([start, "scenario", file.source or file.name])
    elif file.kind in ("enemy", "ocs", "demo_keys"):
        subsegments.append([start, file.kind, file.name])
    elif file.kind == "code":
        subsegments += [[start, section, name] for section in ("c", ".data", ".rodata") for name in code_sources(file)]
    elif file.kind == "binary":
        subsegments.append([start, "databin"])
    has_bss = file.kind == "code"
    if has_bss:
        subsegments += [{"start": end, "name": name, "type": ".bss", "vram": bss_start} for name in code_sources(file)]
    has_buffers = file.kind in ("wave", "buffers") and bool(load_wave(file.name).buffers)
    if has_buffers:
        subsegments.append({"start": end, "name": f"wave/{file.name}", "type": "wavebss", "vram": bss_start})
    return {
        "name": file.name,
        "type": "code",
        "start": start,
        "vram": vram,
        **({"bss_size": max(vram_end - bss_start, ANY_SIZE)} if has_buffers or has_bss else {}),
        "subalign": 8 if file.kind == "tex" else 16,
        "overlay": True,
        "exclusive_ram_id": f"ram_{vram:08X}",
        "subsegments": subsegments,
    }


def add_sound(segments: list[Any], rom: bytes) -> list[Any]:
    index, main = next((i, e) for i, e in enumerate(segments) if isinstance(e, dict) and e["name"] == "main")
    entries = bgm_entries(rom, main)
    others = [
        {**entry, **entries.get(entry["name"], NOT_IN_ROM)._asdict()}
        if isinstance(entry, dict) and entry["type"] == "bgm"
        else entry
        for entry in segments[index + 1 :]
    ]
    return [*segments[: index + 1], *bank_segments(rom, main, sound_list()), *others]


def splat_config(path: Path, rom_path: Path) -> str:
    config = yaml.safe_load(path.read_text(encoding="utf-8"))
    by_name = {entry["name"]: entry for entry in config["segments"] if isinstance(entry, dict)}
    rom = rom_path.read_bytes()
    tables = RomTables(rom)
    build = {file.name: file for file in files()}
    *front, end = [e for e in config["segments"] if not isinstance(e, dict) or e["name"] not in rom_files()]

    merged = []
    for name, (start, stop) in tables.rom.items():
        file = build.get(name)
        if file is None:
            if start < stop:
                merged.append({"name": name, "type": "linker_offset", "start": start})
        elif file.kind == "memory":
            if file.area != tables.ram[name]:
                raise AssetError(f"config/files.txt: the area of {name} is another one in the original ROM")
        elif name in by_name:
            merged.append(by_name[name])
        elif file.kind == "code":
            raise AssetError(f"{path}: no segment for {name}")
        else:
            merged.append(segment(file, tables))
    for file in files():
        if file.name not in rom_files():
            check_sources(file)
            if file.kind != "memory":
                merged.append(segment(file, tables))

    config["segments"] = [*add_sound(front, rom), *merged, end]
    starts = [entry["start"] if isinstance(entry, dict) else entry[0] for entry in config["segments"]]
    if starts != sorted(starts):
        raise AssetError(f"{path}: the segments are not in the order of the ROM")
    output: str = yaml.dump(config, Dumper=getattr(yaml, "CSafeDumper", yaml.SafeDumper), sort_keys=False, width=120)
    return output


def main() -> None:
    parser = make_parser("Write the splat configuration.")
    parser.add_argument("yaml", type=Path, help="config/usa/splat.yaml")
    parser.add_argument("rom", type=Path, help="the original ROM, decompressed")
    parser.add_argument("out", type=Path, help="file to write")
    parser.add_argument("sound_names", type=Path, help="file to write the names of the sounds to")
    args = parser.parse_args()
    with errors_to_exit():
        write_if_changed(args.out, splat_config(args.yaml, args.rom).encode())
        write_if_changed(args.sound_names, to_bytes(Names(sound_list()).lines()))


if __name__ == "__main__":
    main()
