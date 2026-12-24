import re
from collections.abc import Iterator, Mapping
from enum import StrEnum
from functools import cache
from pathlib import Path
from types import MappingProxyType
from typing import NamedTuple

from tools.assets.errors import SourceError, located
from tools.assets.paths import CONFIG

SYMBOL_RE = re.compile(r"(\w+)(?: = (0x[0-9A-Fa-f]+))?; // type:(\w+)(?: pic:(\w+))?(?: file:([\w/]+\.(?:c|anim)))?")
TEXTURE_RE = re.compile(r"(\w+)(?: = (0x[0-9A-F]+))?;(?: // (.+))?")

RAW_SUFFIX = ".raw.png"

C_TYPES = {
    "dl": "Gfx",
    "planes": "ColPlane",
    "tree": "ColNode",
    "anim": "unsigned int",
    "hit": "unsigned int",
    "se": "unsigned int",
    "tex": "unsigned char",
}


class Symbol(NamedTuple):
    name: str
    kind: str
    pic: str | None = None
    file: str | None = None

    @property
    def ctype(self) -> str:
        return C_TYPES[self.kind]


class WaveSymbols(NamedTuple):
    original: Mapping[int, Symbol]
    new: tuple[Symbol, ...]

    @property
    def buffers(self) -> list[Symbol]:
        return [
            symbol
            for symbol in (*(self.original[address] for address in sorted(self.original)), *self.new)
            if symbol.pic
        ]

    @property
    def new_files(self) -> list[str]:
        return list(dict.fromkeys(symbol.file for symbol in self.new if symbol.file))


class Flaw(StrEnum):
    BLACK_PATHS = "black_paths"
    STRAY_END = "stray_end"
    END_IN_FRONT = "end_in_front"


class Texture(NamedTuple):
    name: str
    start: int | None
    is_raw: bool
    raw_size: tuple[int, int] | None
    flaw: Flaw | None

    @property
    def built_file(self) -> str:
        return f"{self.name}{'.bin' if self.is_raw else '.pic'}"

    @property
    def file(self) -> str:
        return f"{self.name}{RAW_SUFFIX if self.is_raw else '.png'}"


def wave_path(wave: str) -> Path:
    return CONFIG / "wave" / f"{wave}.txt"


def textures_path(segment: str) -> Path:
    return CONFIG / "tex" / f"{segment}.txt"


@cache
def load_wave(wave: str) -> WaveSymbols:
    path = wave_path(wave)
    original: dict[int, Symbol] = {}
    new: list[Symbol] = []
    names: set[str] = set()
    for line, match in parse_lines(path, SYMBOL_RE) if path.exists() else ():
        with located(path=path, line=line):
            name, address, kind, pic, file = match.groups()
            if kind not in C_TYPES:
                raise SourceError(f"{name}: there is no type {kind!r}")
            if (kind == "tex") != bool(pic):
                raise SourceError(f"{name}: a tex needs pic:, and nothing else has it")
            if bool(file) != (address is None and kind != "tex"):
                raise SourceError(f"{name}: file: is for what has no address, which needs it")
            if name in names:
                raise SourceError(f"{name} is listed twice")
            names.add(name)
            symbol = Symbol(name, kind, pic, file)
            if address is None:
                new.append(symbol)
            elif original.setdefault(int(address, 16), symbol) is not symbol:
                raise SourceError(f"{name}: {address} has another name already")
    return WaveSymbols(MappingProxyType(original), tuple(new))


@cache
def load_textures(segment: str) -> tuple[Texture, ...]:
    path = textures_path(segment)
    textures: list[Texture] = []
    with located(path=path):
        for line, match in parse_lines(path, TEXTURE_RE):
            with located(line=line):
                texture = parse_texture(*match.groups())
                if any(texture.name == other.name for other in textures):
                    raise SourceError(f"{texture.name} is listed twice")
                textures.append(texture)
        if not textures:
            raise SourceError("there are no textures")
    return tuple(textures)


def parse_texture(name: str, start: str | None, options: str | None) -> Texture:
    is_raw = False
    raw_size = flaw = None
    for option in (options or "").split():
        key, _, value = option.partition(":")
        if key == "raw" and (size := re.fullmatch(r"(\d+)x(\d+)", value)):
            is_raw, raw_size = True, (int(size[1]), int(size[2]))
        elif option == "raw" and start is None:
            is_raw = True
        elif key == "flaw" and value in Flaw:
            flaw = Flaw(value)
        else:
            raise SourceError(
                f"{name}: {option!r} is no option; there are raw:<width>x<height> and flaw:{'|'.join(Flaw)}"
            )
    return Texture(name, int(start, 16) if start else None, is_raw, raw_size, flaw)


def parse_lines(path: Path, pattern: re.Pattern[str]) -> Iterator[tuple[int, re.Match[str]]]:
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        if not line or line.startswith("//"):
            continue
        match = pattern.fullmatch(line)
        if match is None:
            raise SourceError(f"cannot parse {line!r}", path=path, line=number)
        yield number, match
