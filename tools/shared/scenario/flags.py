"""Save flags from include/save_flags.h. Scripts use #flag.kyushu_gone for SAVE_FLAG_KYUSHU_GONE."""

import re
from functools import cache

from tools.shared.errors import AssetError
from tools.shared.paths import INCLUDE, shown
from tools.shared.text import look_up

HEADER = INCLUDE / "save_flags.h"
PREFIX = "SAVE_FLAG_"
MEMBER_RE = re.compile(rf"^\s+{PREFIX}(\w+) = (\w+)", re.MULTILINE | re.ASCII)


@cache
def flags() -> dict[str, int]:
    members = MEMBER_RE.findall(HEADER.read_text(encoding="utf-8"))
    try:
        return {name.lower(): int(number, 0) for name, number in members}
    except ValueError as error:
        raise AssetError(f"{shown(HEADER)}: the save flags must be numbers: {error}") from error


@cache
def names() -> dict[int, str]:
    return {number: name for name, number in flags().items()}


def flag_name(number: int) -> str:
    name = names().get(number)
    if name is None:
        raise AssetError(f"{shown(HEADER)}: save flag {number} is not defined")
    return name


def flag_c(name: str) -> str:
    look_up(name, flags(), "save flag")
    return PREFIX + name.upper()
