"""
Parse the lists that define the ROM contents for extract.py. Each line specifies a name, an address,
and a size:

    config/<version>/wave/<file>.txt    g_tree_dl = 0x08000120; // type:dl size:0x68 source:tree.c
    config/<version>/tex/<file>.txt     yae_face02_Ytex = 0x1000; // size:0x1000 raw:32x64
    config/<version>/tex/main.txt       I4_font = 0x800629A0; // size:0x900 raw:8x576

The source: option specifies the file that a wave symbol is extracted to.

The following lists cover multiple files:

        config/<version>/ocs.txt              arrays that script object movement
        config/<version>/objects.txt          object definitions, lists, and grid of each stage
        config/<version>/scenario.txt         texts and messages of each scenario
        config/<version>/sound_effects.txt    sound effect tables and unused tracks
"""

import re
from collections.abc import Iterator, Mapping
from functools import cache
from pathlib import Path
from typing import NamedTuple

from tools.extract.coverage import Range, check_coverage
from tools.shared.errors import AssetError, SourceError, located
from tools.shared.paths import CONFIG, shown
from tools.shared.texture import raw
from tools.shared.texture.image import Flaw


def parse_lines(path: Path, pattern: re.Pattern[str]) -> Iterator[tuple[int, re.Match[str]]]:
    """Match all lines except standalone comments. Trailing comments contain options."""
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        if not line or line.startswith("//"):
            continue
        match = pattern.fullmatch(line)
        if match is None:
            raise SourceError(f"cannot parse {line!r}", path=path, line=number)
        yield number, match


# Wave symbols

SYMBOL_RE = re.compile(
    r"(\w+) = (0x[0-9A-Fa-f]+); // type:(\w+) size:(0x[0-9A-F]+)"
    r"(?: source:([\w.]+))?(?: pic:(\w+))?",
    re.ASCII,
)

C_TYPES = {
    "vtx": "Vtx",
    "lights": "Lights1",
    "dl": "Gfx",
    "planes": "ColPlane",
    "tree": "ColNode",
    "keys": "unsigned char",
    "joints": "AnimeJoint",
    "items": "unsigned short",
    "anim": "unsigned int",
    "hit": "unsigned int",
    "se": "unsigned int",
    "tex": "unsigned char",  # RAM buffer for the texture specified by pic:
}


class Symbol(NamedTuple):
    name: str
    kind: str
    size: int
    source: str | None = None
    pic: str | None = None

    @property
    def ctype(self) -> str:
        return C_TYPES[self.kind]


class WaveSymbols(NamedTuple):
    by_address: Mapping[int, Symbol]

    @property
    def buffers(self) -> list[Symbol]:
        """The texture buffers in address order."""
        return [symbol for _, symbol in sorted(self.by_address.items()) if symbol.pic]


@cache
def load_wave(name: str) -> WaveSymbols:
    path = CONFIG / f"wave/{name}.txt"
    symbols: dict[int, Symbol] = {}
    if not path.exists():
        return WaveSymbols(symbols)

    names: set[str] = set()
    for line, match in parse_lines(path, SYMBOL_RE):
        symbol_name, address_text, kind, size, source, pic = match.groups()
        symbol = Symbol(symbol_name, kind, int(size, 16), source, pic)
        address = int(address_text, 16)

        with located(path=path, line=line):
            if symbol.kind not in C_TYPES:
                raise SourceError(f"{symbol.name}: unknown type {symbol.kind!r}")
            if (symbol.kind == "tex") != bool(symbol.pic):
                raise SourceError(
                    f"{symbol.name}: pic: is required for type:tex and invalid for other types"
                )
            if (symbol.kind == "tex") == bool(symbol.source):
                raise SourceError(
                    f"{symbol.name}: source: is invalid for type:tex and required for other types"
                )
            if symbol.name in names:
                raise SourceError(f"{symbol.name} is listed twice")
            if address in symbols:
                raise SourceError(
                    f"{symbol.name}: {address_text} is already named {symbols[address].name}"
                )

        names.add(symbol.name)
        symbols[address] = symbol
    return WaveSymbols(symbols)


# Symbols from lists that cover multiple files

FILE_SYMBOL_RE = re.compile(
    r"(\w+) = (0x[0-9A-Fa-f]+); // file:(\w+) type:(\w+) size:(0x[0-9A-F]+)", re.ASCII
)


class FileSymbol(NamedTuple):
    address: int
    name: str
    file: str
    kind: str
    size: int


@cache
def load_file_symbols(list_name: str) -> list[FileSymbol]:
    """Return the symbols in config/<version>/<list_name>.txt."""
    symbols = []
    for _, match in parse_lines(CONFIG / f"{list_name}.txt", FILE_SYMBOL_RE):
        name, address, file, kind, size = match.groups()
        symbols.append(FileSymbol(int(address, 16), name, file, kind, int(size, 16)))
    return symbols


def symbols_of(list_name: str, file: str) -> list[FileSymbol]:
    """Return a file's symbols in address order."""
    symbols = [symbol for symbol in load_file_symbols(list_name) if symbol.file == file]
    return sorted(symbols, key=lambda symbol: symbol.address)


def symbol_of(list_name: str, file: str, kind: str) -> FileSymbol:
    """Return a file's only symbol of the given kind."""
    symbols = [symbol for symbol in symbols_of(list_name, file) if symbol.kind == kind]
    if len(symbols) != 1:
        path = shown(CONFIG / f"{list_name}.txt")
        raise AssetError(f"{path}: expected one symbol with file:{file} type:{kind}")
    return symbols[0]


def symbol_data(symbol: FileSymbol, data: bytes, start: int) -> bytes:
    """Return a symbol's data. The start is the address of the file data."""
    offset = symbol.address - start
    return data[offset : offset + symbol.size]


def check_symbols(symbols: list[FileSymbol], data: bytes, start: int) -> None:
    """Verify that the symbols cover all of a file's data."""
    ranges = [
        Range(symbol.address, symbol.address + symbol.size, symbol.name) for symbol in symbols
    ]
    check_coverage(data, start, ranges)


# Textures

TEXTURE_RE = re.compile(r"(\w+) = (0x[0-9A-F]+); // size:(0x[0-9A-F]+)(?: (.+))?", re.ASCII)
SIZE_RE = re.compile(r"(\d+)x(\d+)", re.ASCII)


class Texture(NamedTuple):
    name: str
    start: int
    size: int
    raw_size: tuple[int, int] | None
    flaw: Flaw | None

    @property
    def file(self) -> str:
        return f"{self.name}{raw.SUFFIX if self.raw_size else '.png'}"

    def data(self, data: bytes, start: int = 0) -> bytes:
        """Return the texture's data. The start is the address of the file data."""
        offset = self.start - start
        return data[offset : offset + self.size]


@cache
def load_textures(name: str) -> list[Texture]:
    path = CONFIG / f"tex/{name}.txt"
    textures: dict[str, Texture] = {}
    for line, match in parse_lines(path, TEXTURE_RE):
        texture_name, address, size, options = match.groups()
        with located(path=path, line=line):
            texture = parse_texture(texture_name, int(address, 16), int(size, 16), options or "")
            if texture.name in textures:
                raise SourceError(f"{texture.name} is listed twice")
        textures[texture.name] = texture
    return list(textures.values())


def parse_texture(name: str, start: int, size: int, options: str) -> Texture:
    raw_size = None
    flaw = None
    for option in options.split():
        key, _, value = option.partition(":")
        dimensions = SIZE_RE.fullmatch(value)
        if key == "raw" and dimensions:
            raw_size = (int(dimensions[1]), int(dimensions[2]))
        elif key == "flaw" and value in Flaw:
            flaw = Flaw(value)
        else:
            known = f"raw:<width>x<height>, flaw:{'|'.join(Flaw)}"
            raise SourceError(f"{name}: unknown option {option!r} (expected {known})")
    return Texture(name, start, size, raw_size, flaw)
