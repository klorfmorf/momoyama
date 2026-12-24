import re
from collections.abc import Callable
from functools import cache
from pathlib import Path
from typing import NamedTuple

from tools.assets.errors import SourceError, located
from tools.assets.paths import ROOT
from tools.assets.text import signed, source_lines

PATH = ROOT / "config/objects.txt"
ARGUMENT_COUNT = 3

FORMATS: dict[str, Callable[[int], str]] = {
    "int": lambda value: str(signed(value, 32)),
    "mxw": lambda value: f"mxw({signed(value >> 16, 16)},{signed(value & 0xFFFF, 16)})",
    "mxb": lambda value: f"mxb({','.join(map(str, value.to_bytes(4)))})",
    "stage_exit": lambda value: (
        f"stage_exit(0x{value >> 16:X},0x{value >> 8 & 0xF0:X},{value >> 8 & 0xF},0x{value & 0xFF:X})"
    ),
}


class ObjectType(NamedTuple):
    number: int
    name: str
    formats: tuple[str, ...]

    def arguments(self, values: tuple[int, ...]) -> list[str]:
        return [FORMATS[name](value) if value else "0" for name, value in zip(self.formats, values, strict=True)]


def parse(path: Path) -> list[ObjectType]:
    types: list[ObjectType] = []
    numbers: set[int] = set()
    names: set[str] = set()
    for line, text in source_lines(path):
        with located(path=path, line=line):
            number, *words = text.split()
            name, *formats = words or [""]
            if not number.isdigit() or not re.fullmatch(r"[A-Za-z]\w*", name):
                raise SourceError("a line has a number and a name")
            if int(number) in numbers or name in names:
                raise SourceError(f"{number} {name} is listed twice")
            if set(formats) - FORMATS.keys() or len(formats) > ARGUMENT_COUNT:
                raise SourceError(f"up to three of {', '.join(FORMATS)}")
        formats += ["int"] * (ARGUMENT_COUNT - len(formats))
        types.append(ObjectType(int(number), name, tuple(formats)))
        numbers.add(int(number))
        names.add(name)
    return types


@cache
def types_by_number() -> dict[int, ObjectType]:
    return {object_type.number: object_type for object_type in parse(PATH)}


@cache
def types_by_name() -> dict[str, ObjectType]:
    return {object_type.name: object_type for object_type in types_by_number().values()}
