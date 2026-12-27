"""
Define the intermediate representation used to convert textures between the game formats and .png.

Colors use the 16-bit PIC layout (5 bits each for green, red, and blue, followed by a visible bit).
"""

import re
from array import array
from enum import StrEnum
from typing import NamedTuple

from tools.shared.binary import align_up

FORMAT_RE = re.compile(r"([CI])([48])A?_")
NO_PALETTE = 4  # Mode of a grayscale image
VISIBLE_BLACK = 1


class Format(NamedTuple):
    """The format specified by a name prefix, C (paletted) or I (grayscale) plus bits per pixel."""

    prefix: str
    bits: int
    has_palette: bool

    @property
    def color_count(self) -> int:
        return 1 << self.bits if self.has_palette else 0


def format_of(name: str) -> Format | None:
    """Return the format specified by a texture's name, or None for 16-bit color."""
    match = FORMAT_RE.match(name)
    if match is None:
        return None
    return Format(match[0], bits=int(match[2]), has_palette=match[1] == "C")


class Flaw(StrEnum):
    """A defect in the original data, stored in the .png file to reproduce it in that image only."""

    BLACK_PATHS = "black_paths"  # PIC paths for transparent pixels
    STRAY_END = "stray_end"  # A display list end before the palette
    END_IN_FRONT = "end_in_front"  # A display list end before the pixels


class Image(NamedTuple):
    bits: int  # 4, 8, 15 (black is the only transparent color) or 16
    mode: int
    width: int
    height: int
    pixels: array[int]
    palette: list[int]
    flaw: Flaw | None = None


def buffer_size(name: str, width: int, height: int) -> int:
    """Return the RAM size of a decoded texture, whose rows are padded to 8 bytes."""
    expected = format_of(name)
    bits = expected.bits if expected else 16
    row = align_up(width * bits, 64) // 8
    palette = 2 * expected.color_count if expected else 0
    return row * height + palette


def to_rgba(color: int) -> tuple[int, int, int, int]:
    green = widen((color >> 11) & 0x1F)
    red = widen((color >> 6) & 0x1F)
    blue = widen((color >> 1) & 0x1F)
    alpha = 255 if color & 1 else 0
    return red, green, blue, alpha


def widen(value: int) -> int:
    """Scale from 5 bits to 8, mapping 0x1F to 0xFF."""
    return (value << 3) | (value >> 2)


def narrow(value: int) -> int:
    """Scale from 8 bits to 5, rounded to the nearest."""
    return (value * 31 + 127) // 255


def from_rgba(red: int, green: int, blue: int, alpha: int = 255) -> int:
    is_visible = alpha >= 128
    return (narrow(green) << 11) | (narrow(red) << 6) | (narrow(blue) << 1) | is_visible
