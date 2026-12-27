"""
Store the tracks of an animation file. A track is a single animated value, such as a joint's x
position. The game references each track by a 16-bit number:

    0xA001-0xBFFF   constant (the value is the number - 0xB000)
    0x8000 + n      constant outside that range (stored at offset n in the keys)
    n               animated (the compressed values start at offset n in the keys)
    + 0x4000        billboard that faces the camera (rotations only)
"""

from tools.shared.anim.keys import compress, decompress
from tools.shared.anim.script import WORD_MASK, Track
from tools.shared.errors import SourceError
from tools.shared.text import signed

BILLBOARD = 0x4000
FIXED = 0x8000
CONSTANT_ZERO = 0xB000
CONSTANTS = range(-0xFFF, 0x1000)

OFFSETS = range(0x4000)
FIXED_OFFSETS = range(0x2001)  # A larger offset would be interpreted as an inline constant


class Keys:
    """The compressed tracks of a file. Identical data is stored once."""

    def __init__(self) -> None:
        self.data = bytearray()
        self.offsets: dict[bytes, int] = {}

    def add(self, track: Track) -> int:
        """Store a track if necessary and return its number."""
        is_fixed = len(track) == 1
        if is_fixed:
            value = signed(track[0], 16)
            if value in CONSTANTS:
                return CONSTANT_ZERO + value

        keys = compress(track)
        if keys not in self.offsets:
            self.offsets[keys] = len(self.data)
            self.data += keys

        offset = self.offsets[keys]
        if offset not in (FIXED_OFFSETS if is_fixed else OFFSETS):
            raise SourceError(
                "too much key data for one file (split the file or animate fewer tracks)"
            )
        return FIXED + offset if is_fixed else offset


def read_track(number: int, keys: bytes, frames: int) -> Track:
    number &= ~BILLBOARD
    constant = number - CONSTANT_ZERO
    if constant in CONSTANTS:
        return (constant & WORD_MASK,)
    if number & FIXED:
        return tuple(decompress(keys, number - FIXED, frames=1))
    return tuple(decompress(keys, number, frames))
