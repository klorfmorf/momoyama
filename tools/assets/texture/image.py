import re
from array import array
from typing import NamedTuple

FORMAT_RE = re.compile(r"([CI])([48])A?_")
NO_PALETTE = 4
VISIBLE_BLACK = 1
VISIBLE = 128


class Format(NamedTuple):
    prefix: str
    bits: int
    has_palette: bool

    @property
    def color_count(self) -> int:
        return 1 << self.bits if self.has_palette else 0


def format_of(name: str) -> Format | None:
    match = FORMAT_RE.match(name)
    return Format(match[0], int(match[2]), match[1] == "C") if match else None


class Image(NamedTuple):
    bits: int
    mode: int
    width: int
    height: int
    pixels: array[int]
    palette: list[int]

    def has_format(self, expected: Format | None) -> bool:
        if expected is None:
            return self.bits > 8
        return (self.bits, len(self.palette)) == (expected.bits, expected.color_count)


def buffer_size(name: str, width: int, height: int) -> int:
    expected = format_of(name)
    row = -(-width * (expected.bits if expected else 16) // 64) * 8
    return row * height + 2 * (expected.color_count if expected else 0)


def to_rgba(color: int) -> tuple[int, int, int, int]:
    red, green, blue = ((value << 3 | value >> 2) for value in (color >> shift & 31 for shift in (6, 11, 1)))
    return red, green, blue, 255 * (color & 1)


def from_rgba(red: int, green: int, blue: int, alpha: int = 255) -> int:
    red, green, blue = ((value * 31 + 127) // 255 for value in (red, green, blue))
    return green << 11 | red << 6 | blue << 1 | (alpha >= VISIBLE)
