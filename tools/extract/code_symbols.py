"""Resolve addresses in scenarios to the corresponding variables, functions, and messages."""

import re
from bisect import bisect_right
from functools import cache
from pathlib import Path
from typing import NamedTuple

from tools.extract.symbol_files import load_file_symbols
from tools.shared.errors import AssetError
from tools.shared.paths import CONFIG, ROOT, shown
from tools.shared.scenario.script import (
    DEFAULT_STRUCT,
    FILE_IDS,
    PAK_HEADER,
    STRUCTS,
    VARIABLES,
    Struct,
)

SYMBOL_RE = re.compile(r"^(\w+) = (0x[0-9A-F]+);(?: // (.+))?$", re.MULTILINE | re.ASCII)
FUNCTION = "type:func"
SIZE_RE = re.compile(r"size:(0x[0-9A-F]+)", re.ASCII)

# Start of the main segment in RAM and ROM
MAIN_ADDRESS = 0x80000450
MAIN_ROM = 0x1050

MESSAGE_PREFIX = "scenario_message_"

# A struct member with an offset comment: /* 0x1C */ unsigned short name[4];
MEMBER_RE = re.compile(
    r"/\* 0x([0-9A-F]+) \*/ (?:unsigned |signed )?(int|short|char) (\w+)"
    r"(?:\[(0x[0-9A-Fa-f]+|\d+)\])?;",
    re.ASCII,
)
MEMBER_SIZES = {"int": 4, "short": 2, "char": 1}


class Symbol(NamedTuple):
    address: int
    name: str
    is_function: bool
    size: int  # 0 if not listed

    @property
    def rom(self) -> int:
        return self.address - MAIN_ADDRESS + MAIN_ROM


@cache
def load_symbols() -> dict[str, Symbol]:
    """Return the main segment's symbols by name, in address order."""
    text = (CONFIG / "symbol_addrs.txt").read_text(encoding="utf-8")
    symbols = []
    for name, address, options in SYMBOL_RE.findall(text):
        size = SIZE_RE.search(options)
        size_value = int(size[1], 16) if size else 0
        symbols.append(Symbol(int(address, 16), name, FUNCTION in options, size_value))
    return {symbol.name: symbol for symbol in sorted(symbols)}


class CodeSymbols:
    def __init__(self, rom: bytes, file_names: list[str]) -> None:
        self.rom = rom
        self.file_names = file_names
        # find() requires these to be sorted by address
        self.ordered = sorted(load_symbols().values(), key=lambda symbol: symbol.address)
        self.messages = {
            (symbol.file, symbol.address): int(symbol.name.removeprefix(MESSAGE_PREFIX))
            for symbol in load_file_symbols("scenario")
            if symbol.kind == "message"
        }

    def message(self, file: str, address: int) -> int | None:
        """Return the number of the message that starts at an address, if any."""
        return self.messages.get((file, address))

    def file_at(self, address: int) -> str:
        """Return the name of the file whose ID is stored at an address in g_scenario_file_ids."""
        symbol, _ = self.find(address)
        if symbol.name != FILE_IDS:
            raise AssetError(f"0x{address:08X} is not inside {FILE_IDS}")
        start = address - MAIN_ADDRESS + MAIN_ROM
        number = int.from_bytes(self.rom[start : start + 4], byteorder="big")
        return self.file_names[number - 1]

    def function(self, address: int) -> str:
        symbol, offset = self.find(address)
        if offset:
            raise AssetError(f"no symbol at 0x{address:08X}")
        return symbol.name

    def variable(self, address: int) -> str:
        """Return the script name of a variable."""
        symbol, offset = self.find(address)
        for name, variable in VARIABLES.items():
            if variable == symbol.name and offset == 0:
                return name
        if symbol.name == PAK_HEADER[1]:
            return f"{PAK_HEADER[0]}[{offset}]"
        for prefix, owner in [*STRUCTS.items(), ("", DEFAULT_STRUCT)]:
            if owner.variable != symbol.name:
                continue
            if member := struct_members(owner).get(offset):
                return prefix + member
        raise AssetError(f"no script variable for {symbol.name} + 0x{offset:X}")

    def find(self, address: int) -> tuple[Symbol, int]:
        """Return the closest symbol at or before an address, along with the offset from it."""
        index = bisect_right(self.ordered, address, key=lambda symbol: symbol.address) - 1
        if index < 0:
            raise AssetError(f"no symbol at 0x{address:08X}")
        symbol = self.ordered[index]
        return symbol, address - symbol.address


@cache
def struct_members(struct: Struct) -> dict[int, str]:
    """Map offsets to members using the offset comments in the struct's header."""
    path: Path = ROOT / "src" / struct.header
    definition = re.compile(
        rf"^typedef struct {struct.ctype} \{{\n(.*?)^\}} {struct.ctype};", re.MULTILINE | re.DOTALL
    )
    body = definition.search(path.read_text(encoding="utf-8"))
    if body is None:
        raise AssetError(f"{shown(path)}: struct {struct.ctype} not found")

    members: dict[int, str] = {}
    for offset_text, ctype, name, length in MEMBER_RE.findall(body[1]):
        offset = int(offset_text, 16)
        if not length:
            members[offset] = name
            continue
        for index in range(int(length, 0)):
            members[offset + index * MEMBER_SIZES[ctype]] = f"{name}[{index}]"
    return members
