"""
Read the ROM files. config/<version>/rom_files.txt lists the name and kind of each file, in ROM
order:

    tree model refs:tree_tex            refs: files loaded together with this file
    kai scenario source:m.kai           source: base name of the extracted file, if different
"""

import re
import struct
from collections.abc import Iterator
from dataclasses import dataclass
from itertools import pairwise
from pathlib import Path

from tools.shared.errors import AssetError, SourceError, located
from tools.shared.paths import CONFIG, shown
from tools.shared.rom import SIGNATURE, FileTable
from tools.shared.text import IDENTIFIER, source_lines

PATH = CONFIG / "rom_files.txt"
LINE_RE = re.compile(rf"({IDENTIFIER}) (\w+)(?: source:([\w.]+))?(?: refs:([\w,]+))?", re.ASCII)

ADDRESS_RANGE = struct.Struct(">2I")  # Start and end of a file in RAM


@dataclass(frozen=True)
class Listed:
    name: str
    kind: str
    source: str
    refs: tuple[str, ...]


@dataclass(frozen=True)
class RomFile:
    """A file in the original ROM. The number is the 1-based ID used by the game."""

    listed: Listed
    number: int
    address: int  # Load address
    data: bytes


def parse(path: Path) -> list[Listed]:
    files: dict[str, Listed] = {}
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                file = parse_line(text)
                if file.name in files:
                    raise SourceError(f"{file.name} is listed twice")
                files[file.name] = file

        for file in files.values():
            if unknown := set(file.refs) - files.keys():
                raise SourceError(
                    f"{file.name}: unknown file in refs: {', '.join(sorted(unknown))}"
                )
    return list(files.values())


def parse_line(text: str) -> Listed:
    match = LINE_RE.fullmatch(text)
    if match is None:
        raise SourceError(f"cannot parse {text!r}")
    name, kind, source, refs = match.groups()
    return Listed(name, kind, source or name, tuple(refs.split(",")) if refs else ())


def rom_files(rom: bytes) -> Iterator[RomFile]:
    table = FileTable(rom)
    listed = parse(PATH)
    count = len(table.offsets) - 1
    if count != len(listed):
        raise AssetError(f"{shown(PATH)} lists {len(listed)} files, but the ROM has {count}")

    # The signature is preceded by the RAM address ranges of all files and 4 additional bytes
    signature = table.position - len(SIGNATURE)
    ranges = signature - 4 - ADDRESS_RANGE.size * count

    for index, (file, (start, end)) in enumerate(zip(listed, pairwise(table.offsets), strict=True)):
        address, _ = ADDRESS_RANGE.unpack_from(rom, ranges + ADDRESS_RANGE.size * index)
        yield RomFile(file, index + 1, address, rom[start:end])
