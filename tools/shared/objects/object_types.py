"""
Read the object types from include/stage_object_types.h. Comments specify the argument formats:

    OBJECT_Kirikae_point = 140,  // mxw mxw stage_exit
"""

import re
from collections.abc import Callable
from functools import cache
from typing import NamedTuple

from tools.shared.errors import AssetError
from tools.shared.paths import INCLUDE, shown
from tools.shared.text import signed

HEADER = INCLUDE / "stage_object_types.h"
MEMBER_RE = re.compile(r"^\s+OBJECT_(\w+) = (\d+),?(?:\s*// (.+))?$", re.MULTILINE | re.ASCII)
ARGUMENT_COUNT = 3


# These reverse the macros used to write object arguments


def int_text(value: int) -> str:
    return str(signed(value, 32))


def mxw_text(value: int) -> str:
    return f"mxw({signed(value >> 16, 16)},{signed(value & 0xFFFF, 16)})"


def mxb_text(value: int) -> str:
    return f"mxb({','.join(map(str, value.to_bytes(4, byteorder='big')))})"


def stage_exit_text(value: int) -> str:
    stage = value >> 16
    upper = (value >> 8) & 0xF0
    lower = (value >> 8) & 0x0F
    last = value & 0xFF
    return f"stage_exit(0x{stage:X},0x{upper:X},{lower},0x{last:X})"


FORMATS: dict[str, Callable[[int], str]] = {
    "int": int_text,
    "mxw": mxw_text,
    "mxb": mxb_text,
    "stage_exit": stage_exit_text,
}


class ObjectType(NamedTuple):
    number: int
    name: str
    formats: list[str]

    def arguments(self, values: list[int]) -> list[str]:
        """Format the arguments. Arguments without a format are plain integers."""
        texts = []
        for index, value in enumerate(values):
            format_name = self.formats[index] if index < len(self.formats) else "int"
            texts.append(FORMATS[format_name](value) if value else "0")
        return texts


@cache
def types_by_name() -> dict[str, ObjectType]:
    types = {}
    for name, number, comment in MEMBER_RE.findall(HEADER.read_text(encoding="utf-8")):
        formats = comment.split()
        if unknown := set(formats) - FORMATS.keys():
            raise AssetError(
                f"{shown(HEADER)}: unknown argument format {', '.join(sorted(unknown))} "
                f"of OBJECT_{name} (expected {', '.join(FORMATS)})"
            )
        types[name] = ObjectType(int(number), name, formats)
    return types


@cache
def types_by_number() -> dict[int, ObjectType]:
    return {item.number: item for item in types_by_name().values()}
