"""Helpers for the line-based text formats."""

import re
from collections.abc import Iterator, Mapping, Sequence
from difflib import get_close_matches
from pathlib import Path

from tools.shared.errors import SourceError

# Building blocks for regular expressions, which require re.ASCII. Otherwise, \w and \d also match
# non-ASCII characters, such as the full-width digits in Japanese text
IDENTIFIER = r"[A-Za-z]\w*"
INTEGER = r"-?\d+"

INTEGER_RE = re.compile(INTEGER, re.ASCII)

SIGNED_BYTE = range(-0x80, 0x80)
SIGNED_SHORT = range(-0x8000, 0x8000)


def source_lines(path: Path) -> Iterator[tuple[int, str]]:
    """Yield the number and text of each nonempty line, excluding // comments."""
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        if text := line.partition("//")[0].strip():
            yield number, text


def is_number(text: str) -> bool:
    """Return whether the text consists of ASCII digits. isdigit() also accepts others (²)."""
    return text.isascii() and text.isdigit()


def parse_number(text: str, limits: range) -> int:
    if not INTEGER_RE.fullmatch(text) or int(text) not in limits:
        raise SourceError(f"{text!r} is not an integer from {limits[0]} to {limits[-1]}")
    return int(text)


def look_up[T](name: str, table: Mapping[str, T], what: str) -> T:
    """Return table[name], or raise an error that suggests the closest match."""
    if name in table:
        return table[name]
    message = f"unknown {what}: {name!r}"
    if guesses := get_close_matches(name, table, n=1):
        message += f" (did you mean {guesses[0]!r}?)"
    raise SourceError(message)


def check_arguments(name: str, expected: Sequence[str], arguments: Sequence[str]) -> None:
    if len(arguments) == len(expected):
        return
    message = f"{name} takes {plural(len(expected), 'argument')}, not {len(arguments)}"
    if expected:
        message += f": {', '.join(expected)}"
    raise SourceError(message)


def plural(count: int, noun: str) -> str:
    return f"{count} {noun}" if count == 1 else f"{count} {noun}s"


def signed(value: int, bits: int) -> int:
    """Interpret an unsigned integer as two's complement."""
    is_negative = value >> (bits - 1)
    return value - (1 << bits) if is_negative else value


def line_directive(line: int, path: Path) -> str:
    return f'#line {line} "{path}"'
