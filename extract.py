#!/usr/bin/env python3
"""
Extract the game assets from a ROM into data/<version>/.

This must be run once before building, since the build reads data/<version>/ instead of the ROM.
"""

import argparse
import hashlib
import logging
import os
import shlex
import shutil
import subprocess
import sys
from collections.abc import Callable, Iterator, Mapping
from concurrent.futures import ProcessPoolExecutor
from functools import cache

from tools.download_tool import download, load_tool
from tools.extract import sound_rom
from tools.extract.bgm import extract_bgm
from tools.extract.code_symbols import (
    MAIN_ADDRESS,
    MAIN_ROM,
    CodeSymbols,
    Symbol,
    load_symbols,
)
from tools.extract.demo_keys import extract_demo_keys
from tools.extract.objects import extract_objects
from tools.extract.ocs import extract_ocs, ocs_header
from tools.extract.rom_files import RomFile, rom_files
from tools.extract.scenario import Script
from tools.extract.se import extract_sounds
from tools.extract.sound import UNDO, extract_samples
from tools.extract.symbol_files import load_textures, load_wave
from tools.extract.texture import convert, extract_textures
from tools.extract.wave.extract import extract_wave
from tools.extract.wave.layout import WaveLayout
from tools.shared.command_line import errors_to_exit
from tools.shared.errors import AssetError
from tools.shared.generated import to_text
from tools.shared.paths import CONFIG, DATA, ROOT, VERSION, shown
from tools.shared.rom import decompress
from tools.shared.sha1check import expected_sha1
from tools.shared.sound.banks import PATH as SOUND_LIST
from tools.shared.sound.banks import sound_list
from tools.shared.text import look_up, plural
from tools.versions import DEFAULT, VARIABLE, VERSIONS

BASEROM = CONFIG / "baserom.z64"
BOOT_CODE = slice(0x40, 0x1000)
# RSP microcode symbols, by file name
MICROCODE = {
    "rspboot": "rspbootTextStart",
    "f3dex": "gspF3DEX_fifoTextStart",
    "aspMain": "aspMainTextStart",
    "f3dex_data": "gspF3DEX_fifoDataStart",
    "aspMain_data": "aspMainDataStart",
}
SOUND_EFFECTS = ("se_tbl_1", "se_tbl_2", "se_tbl_3")
# SDK tool sources compiled together with vadpcm_undo.c
UNDO_SOURCES = ("vencode.c", "vpredictor.c", "quant.c", "util.c")

type Files = Mapping[str, bytes | list[str]]  # File contents, by path in data/<version>/
type Task = tuple[Callable[[str], Files], str]  # An extraction function and its argument


class Rom:
    def __init__(self) -> None:
        packed = BASEROM.read_bytes()
        actual = hashlib.sha1(packed).hexdigest()
        expected = expected_sha1(CONFIG / "mnsg.sha1", shown(BASEROM))
        if actual != expected:
            problem = f"not the {VERSION.title} ROM (expected a big-endian .z64 file)"
            raise AssetError(f"{shown(BASEROM)}: {problem}")

        self.data = bytes(decompress(packed))
        self.files = {file.listed.name: file for file in rom_files(self.data)}

    def read(self, name: str) -> bytes:
        """Read the data of a main segment symbol."""
        symbol = find_symbol(name)
        return self.data[symbol.rom : symbol.rom + symbol.size]


def find_symbol(name: str) -> Symbol:
    return look_up(name, load_symbols(), "symbol")


@cache
def load_rom() -> Rom:
    return Rom()


@cache
def load_code_symbols() -> CodeSymbols:
    rom = load_rom()
    return CodeSymbols(rom.data, list(rom.files))


@cache
def load_layout(name: str) -> WaveLayout:
    file = load_rom().files[name]
    return WaveLayout(name, file.address, file.data, load_wave(name).by_address)


def extract_file(name: str) -> Files:
    file = load_rom().files[name]
    source, data = file.listed.source, file.data
    match file.listed.kind:
        case "model" | "tex_bss_model":
            references = [load_layout(reference) for reference in file.listed.refs]
            return in_folder(f"gfx/{name}", extract_wave(load_layout(name), references))
        case "pic" | "tex":
            return in_folder(f"tex/{name}", extract_textures(name, data))
        case "scenario":
            return {f"txt/{source}.sc": extract_scenario(file)}
        case "objects":
            return {f"objects/{name}.txt": extract_objects(name, data)}
        case "ocs":
            return {f"ocs/{name}.c": extract_ocs(name, data)}
        case "demo_keys":
            return {f"demo_keys/{name}.c": extract_demo_keys(name, data)}
        case "code":
            return extract_code_textures(name, file.address, data)
        case "bss_model":
            return {}
        case kind:
            raise AssetError(f"unknown file kind {kind!r}")


def in_folder(folder: str, files: Files) -> Files:
    return {f"{folder}/{name}": content for name, content in files.items()}


def extract_scenario(file: RomFile) -> list[str]:
    name = file.listed.source.replace("m.", "m_")
    script = Script(
        name=name,
        file=file.listed.name,
        start=file.address,
        data=file.data,
        symbols=load_code_symbols(),
    )
    return script.lines()


def extract_microcode(_: str) -> Files:
    rom = load_rom()
    files = {"rsp/ipl3.bin": rom.data[BOOT_CODE]}
    for name, symbol in MICROCODE.items():
        files[f"rsp/{name}.bin"] = rom.read(symbol)
    return files


def extract_main_textures(_: str) -> Files:
    return extract_code_textures("main", MAIN_ADDRESS, load_rom().data[MAIN_ROM:])


def extract_code_textures(name: str, address: int, data: bytes) -> Files:
    if not (CONFIG / f"tex/{name}.txt").exists():
        return {}

    files = {}
    for texture in load_textures(name):
        files[f"tex/{name}/{texture.file}"] = convert(texture, texture.data(data, address))
    return files


def extract_ocs_header(_: str) -> Files:
    return {"ocs/ocs.h": ocs_header()}


def extract_sound_effects(name: str) -> Files:
    data = load_rom().read(name)
    address = find_symbol(name).address
    return {f"se/{name}.txt": extract_sounds(name, data, address, sound_list())}


def extract_bank(name: str) -> Files:
    bank = sound_list().banks[name]
    rom_banks = list(sound_rom.banks(load_rom().data, find_symbol("bank_rom_starts").rom))
    # sound.txt is user-editable, so it may list banks that do not exist in the ROM
    if bank.number >= len(rom_banks):
        raise AssetError(f"the ROM contains only {len(rom_banks)} sound banks")
    ctl, tbl = rom_banks[bank.number]
    return in_folder(f"sound/{name}", extract_samples(bank, ctl, tbl))


def extract_music(_: str) -> Files:
    starts = find_symbol("bgm_rom_starts").rom
    groups = find_symbol("g_bgm_tbl_group_counts").rom
    files = {}
    for name, entry, data in sound_rom.music(load_rom().data, starts, groups):
        files[f"bgm/{name}.txt"] = extract_bgm(data, entry, sound_list())
    return files


def tasks() -> Iterator[Task]:
    yield extract_microcode, "microcode"
    yield extract_main_textures, "main textures"
    yield extract_ocs_header, "ocs.h"
    yield extract_music, "music"
    yield from ((extract_bank, name) for name in sound_list().banks)
    yield from ((extract_sound_effects, name) for name in SOUND_EFFECTS)
    yield from ((extract_file, name) for name in load_rom().files)


def run(task: Task) -> Files:
    function, name = task
    try:
        return function(name)
    except AssetError as error:
        raise AssetError(f"{name}: {error}") from error


def write(name: str, content: bytes | list[str], *, force: bool) -> bool:
    """
    Write a file in data/<version>/.

    Existing files with different contents are preserved unless force is set. Return False for them.
    """
    path = DATA / name
    data = content if isinstance(content, bytes) else to_text(content).encode()
    if path.exists():
        if path.read_bytes() == data:
            return True
        if not force:
            return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return True


def build_sample_decoder(compiler: list[str]) -> None:
    """Build vadpcm_undo, which decodes the ROM's audio samples."""
    source = ROOT / "tools/extract/vadpcm_undo.c"
    sdk = load_tool("sdk-tools")
    if not (ROOT / sdk.path).exists():
        download(sdk)
    folder = (ROOT / sdk.path).parent
    sources = [str(path) for path in (source, *(folder / name for name in UNDO_SOURCES))]

    # Disable fused multiply-add, which rounds differently
    flags = ["-O2", "-w", "-ffp-contract=off", f"-I{folder}"]
    command = [*compiler, *flags, "-o", str(UNDO), *sources, "-lm"]
    if subprocess.run(command, check=False).returncode:
        raise AssetError(f"{shown(source)}: compilation failed")


def extract(*, force: bool, compiler: list[str]) -> None:
    if not BASEROM.exists():
        raise AssetError(f"{shown(BASEROM)}: not found (place your {VERSION.title} ROM there)")
    load_rom()
    build_sample_decoder(compiler)
    # Delete existing data only after the steps above have succeeded
    if force and DATA.exists():
        shutil.rmtree(DATA)

    kept = []
    sound_list_name = str(SOUND_LIST.relative_to(DATA))
    if not write(sound_list_name, (CONFIG / "sound.txt").read_bytes(), force=force):
        kept.append(sound_list_name)

    count = 0
    with ProcessPoolExecutor() as pool:
        for files in pool.map(run, tasks(), chunksize=4):
            count += len(files)
            for name, content in files.items():
                if not write(name, content, force=force):
                    kept.append(name)

    print(f"extract: extracted {count} files into {shown(DATA)}")
    if kept:
        names = ", ".join(sorted(kept)[:5]) + (", ..." if len(kept) > 5 else "")
        print(
            f"extract: preserved {plural(len(kept), 'modified file')} ({names}). "
            f"Pass --force to delete {shown(DATA)} and extract all files again."
        )


def main() -> None:
    description = "Extract the game assets from your ROM."
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument(
        "--version",
        choices=VERSIONS,
        default=DEFAULT,
        help=f"game version (default: {DEFAULT})",
    )
    parser.add_argument(
        "--force",
        action="store_true",
        help="delete data/<version>/ first, including modified files",
    )
    parser.add_argument(
        "--host-cc",
        metavar="COMPILER",
        default=os.environ.get("HOST_CC", "gcc"),
        help="host C compiler (default: $HOST_CC, or gcc)",
    )
    args = parser.parse_args()

    # The version is read from the environment at import time, so restart with it set
    if args.version != VERSION.name:
        os.environ[VARIABLE] = args.version
        os.execv(sys.executable, [sys.executable, __file__, *sys.argv[1:]])

    logging.basicConfig(format="extract: %(message)s")
    with errors_to_exit():
        extract(force=args.force, compiler=shlex.split(args.host_cc))


if __name__ == "__main__":
    main()
