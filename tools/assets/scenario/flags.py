import re
from functools import cache

from tools.assets.errors import AssetError
from tools.assets.paths import ROOT
from tools.assets.text import look_up

HEADER = ROOT / "include/save_flags.h"
PREFIX = "SAVE_FLAG_"


@cache
def flags() -> dict[str, int]:
    members = re.findall(rf"^\s+{PREFIX}(\w+) = (\w+)", HEADER.read_text(encoding="utf-8"), re.MULTILINE)
    return {name.lower(): int(number, 0) for name, number in members}


@cache
def names() -> dict[int, str]:
    return {number: name for name, number in flags().items()}


def flag_name(number: int) -> str:
    if number not in names():
        raise AssetError(f"flag {number} has no name in {HEADER.relative_to(ROOT)}")
    return names()[number]


def flag_c(name: str) -> str:
    look_up(name, flags(), "flag")
    return PREFIX + name.upper()
