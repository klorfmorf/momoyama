import re
from collections.abc import Iterator, Mapping, Sequence
from difflib import get_close_matches
from pathlib import Path

from tools.assets.errors import SourceError

NUMBER = re.compile(r"-?\d+")

SIGNED_BYTE = range(-0x80, 0x80)
SIGNED_SHORT = range(-0x8000, 0x8000)


def source_lines(path: Path) -> Iterator[tuple[int, str]]:
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        if text := line.partition("//")[0].strip():
            yield number, text


def parse_number(text: str, limits: range) -> int:
    if not NUMBER.fullmatch(text) or int(text) not in limits:
        raise SourceError(f"{text!r} is no number from {limits[0]} to {limits[-1]}")
    return int(text)


def look_up[T](name: str, table: Mapping[str, T], what: str) -> T:
    if name in table:
        return table[name]
    guess = get_close_matches(name, table, n=1)
    raise SourceError(f"there is no {what} {name!r}{f'; is it {guess[0]}?' if guess else ''}")


def check_arguments(name: str, expected: Sequence[str], arguments: Sequence[str]) -> None:
    if len(arguments) != len(expected):
        names = f": {', '.join(expected)}" if expected else ""
        raise SourceError(f"{name} takes {len(expected)} arguments, not {len(arguments)}{names}")


def signed(value: int, bits: int) -> int:
    return value - (1 << bits) if value >> (bits - 1) else value


def line_directive(line: int, path: Path) -> str:
    return f'#line {line} "{path}"'
