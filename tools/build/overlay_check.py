import bisect
import re
import struct
from collections import defaultdict
from collections.abc import Iterable, Iterator, Mapping
from pathlib import Path
from typing import NamedTuple

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import File, files

SHT_SYMTAB, SHT_REL = 2, 9
SHF_ALLOC = 2
STT_SECTION = 3

NO_NAME = re.compile(r"\.L|\w+_(VRAM|START|END|SIZE)$")

PLAYER = "douchu_obj"
ENEMY = "enemy_obj"
ACTOR_VRAM = 0x08000000


class Section(NamedTuple):
    name: str
    type: int
    flags: int
    address: int
    offset: int
    size: int
    link: int
    info: int

    @property
    def file(self) -> str:
        return self.name.removeprefix(".").removesuffix("_bss")


class Symbol(NamedTuple):
    name: str
    value: int
    type: int
    section: int


class Reference(NamedTuple):
    file: str
    place: str
    target: str
    symbol: str


class Elf:
    def __init__(self, data: bytes) -> None:
        if data[:6] != b"\x7fELF\x01\x02":
            raise AssetError("this is no 32-bit big-endian ELF")
        self.data = data
        (start,) = struct.unpack_from(">I", data, 0x20)
        count, names = struct.unpack_from(">HH", data, 0x30)
        headers = [struct.unpack_from(">8I", data, start + 40 * index) for index in range(count)]
        self.sections = [Section(self.string(headers[names][4] + name), *rest) for name, *rest in headers]
        self.symbols = [
            Symbol(self.string(self.sections[table.link].offset + name), value, info & 0xF, section)
            for table in self.sections
            if table.type == SHT_SYMTAB
            for name, value, _, info, _, section in struct.iter_unpack(">IIIBBH", self.contents(table))
        ]

    def string(self, offset: int) -> str:
        return self.data[offset : self.data.index(b"\0", offset)].decode()

    def contents(self, section: Section) -> bytes:
        return self.data[section.offset : section.offset + section.size]


def overlay_starts(elf: Elf, listed: Iterable[File]) -> dict[str, int]:
    code = {file.name for file in listed if file.kind == "code"}
    starts = {section.name[1:]: section.address for section in elf.sections if section.name[1:] in code}
    if missing := {PLAYER, ENEMY} - starts.keys():
        raise AssetError(f"there is no overlay {', '.join(sorted(missing))}, which the others are loaded with")
    return {name: start for name, start in starts.items() if start}


def references(elf: Elf, overlays: Iterable[str]) -> Iterator[Reference]:
    names = set(overlays)
    labels: defaultdict[int, list[tuple[int, str]]] = defaultdict(list)
    for symbol in elf.symbols:
        if symbol.type != STT_SECTION and not NO_NAME.match(symbol.name):
            labels[symbol.section].append((symbol.value, symbol.name))
    for found in labels.values():
        found.sort()

    has_relocations = False
    for relocations in elf.sections:
        if relocations.type != SHT_REL:
            continue
        has_relocations = True
        section = elf.sections[relocations.info]
        if not section.flags & SHF_ALLOC or section.file not in names:
            continue
        for address, info in struct.iter_unpack(">II", elf.contents(relocations)):
            symbol = elf.symbols[info >> 8]
            if symbol.section >= len(elf.sections):
                continue
            target = elf.sections[symbol.section].file
            if target in names and target != section.file:
                around = labels[relocations.info]
                position = bisect.bisect_right(around, address, key=lambda label: label[0]) - 1
                place = around[position][1] if position >= 0 else section.name
                yield Reference(section.file, place, target, symbol.name or "data")
    if not has_relocations:
        raise AssetError("the ELF has no relocations; it has to be linked with --emit-relocs")


def is_loaded_with(target: str, file: str, starts: Mapping[str, int]) -> bool:
    if target == file:
        return True
    if starts[file] == ACTOR_VRAM:
        return target in (PLAYER, ENEMY)
    if file in (PLAYER, ENEMY):
        return target in (PLAYER, ENEMY) or starts[target] == ACTOR_VRAM
    return starts[file] == starts[ENEMY] and target == PLAYER


def find_problems(found: Iterable[Reference], starts: Mapping[str, int], listed: Iterable[File]) -> list[str]:
    uses = {file.name: file.uses for file in listed}
    return [
        f"{ref.file}: {ref.place} uses {ref.symbol} of {ref.target}, which is not loaded with it"
        for ref in dict.fromkeys(found)
        if ref.target not in uses[ref.file] and not is_loaded_with(ref.target, ref.file, starts)
    ]


def main() -> None:
    parser = make_parser("Find code that uses an overlay that is not loaded.")
    parser.add_argument("elf", type=Path, help="the linked ELF")
    parser.add_argument("stamp", type=Path, help="file to touch if everything is right")
    args = parser.parse_args()
    with errors_to_exit():
        elf = Elf(args.elf.read_bytes())
        starts = overlay_starts(elf, files())
        if problems := find_problems(references(elf, starts), starts, files()):
            hint = "If it only starts a task there, add uses: to the file in config/files.txt."
            raise AssetError("\n".join([*problems, hint]))
        args.stamp.touch()


if __name__ == "__main__":
    main()
