"""
Define the pieces of a wave, which is a file containing models, collision, and animations. Each
piece is extracted as a C array:

    model          VERTICES and LIGHTS, followed by the DISPLAY_LIST that uses them
    collision      PLANES, followed by the TREE for locating the planes at a position
    animation      KEYS (compressed tracks) and JOINTS, followed by the HEADER that points to both
    hit, sound     KEYS and ITEMS, followed by the HEADER
"""

import struct
from collections.abc import Iterator
from enum import Enum
from typing import NamedTuple


class Kind(Enum):
    """The C type and size of the array elements."""

    VERTICES = ("Vtx", 16)
    LIGHTS = ("Lights1", 24)
    DISPLAY_LIST = ("Gfx", 8)
    PLANES = ("ColPlane", 20)
    TREE = ("ColNode", 6)
    KEYS = ("unsigned char", 1)
    JOINTS = ("AnimeJoint", 24)
    ITEMS = ("unsigned short", 2)
    HEADER = ("unsigned int", 4)

    def __init__(self, ctype: str, size: int) -> None:
        self.ctype = ctype
        self.size = size


# Kinds that the code and other waves can reference. The other kinds are only used internally
PUBLIC_KINDS = (Kind.DISPLAY_LIST, Kind.PLANES, Kind.TREE, Kind.HEADER)


class Piece(NamedTuple):
    start: int
    end: int
    kind: Kind
    name: str
    source: str


class WaveData:
    """The data of a wave, accessed by RAM address."""

    def __init__(self, start: int, data: bytes) -> None:
        self.start = start
        self.end = start + len(data)
        self.data = data

    def read(self, start: int, end: int) -> bytes:
        return self.data[start - self.start : end - self.start]

    def words(self, address: int, count: int) -> tuple[int, ...]:
        return struct.unpack_from(f">{count}I", self.data, address - self.start)


def split(data: bytes, size: int) -> Iterator[bytes]:
    for start in range(0, len(data), size):
        yield data[start : start + size]
