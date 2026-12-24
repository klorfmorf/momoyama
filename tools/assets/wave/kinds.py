import math
import struct
from collections.abc import Iterator
from enum import Enum
from typing import NamedTuple

COMMAND_SIZE = 8


class Kind(Enum):
    DISPLAY_LIST = ("dl", "Gfx", COMMAND_SIZE, 8)
    VERTICES = ("vtx", "Vtx", 16, 8)
    LIGHTS = ("lights", "Lights1", 24, 8)
    JOINTS = ("joints", "AnimeJoint", 24, 4)
    PLANES = ("planes", "ColPlane", 20, 4)
    TREE = ("tree", "ColNode", 6, 4)
    HALVES = ("items", "unsigned short", 2, 4)
    WORDS = ("data", "unsigned int", 4, 4)
    HEADER = ("header", "unsigned int", 4, 4)
    KEYS = ("keys", "unsigned char", 1, 4)
    BYTES = ("data", "unsigned char", 1, 4)
    PADDING = ("pad", "unsigned int", 4, 4)

    def __init__(self, label: str, ctype: str, size: int, align: int):
        self.label = label
        self.ctype = ctype
        self.size = size
        self.align = align


AMBIENT_SIZE = 8

TRACK_BILLBOARD = 0x4000
TRACK_FIXED = 0x8000
TRACK_CONST_MIN = 0xA000
TRACK_CONST_BIAS = 0xB000

LIST_END = 0xFFFF
BOX_NODES = 3

NORMAL_TOLERANCE = 0.02
MIN_NORMAL_FLOAT = 1.2e-38


class CollisionTree(NamedTuple):
    boxes: list[int]
    node_count: int

    @property
    def size(self) -> int:
        return self.node_count * Kind.TREE.size


def chunks(data: bytes, size: int) -> Iterator[bytes]:
    return (data[i : i + size] for i in range(0, len(data), size))


def fits(kind: Kind, start: int, data: bytes) -> bool:
    if start % kind.align or len(data) % kind.size or not data:
        return False
    match kind:
        case Kind.LIGHTS:
            return all(map(is_lights, chunks(data, kind.size)))
        case Kind.PLANES:
            return all(map(is_plane, chunks(data, kind.size)))
    return True


def is_lights(chunk: bytes) -> bool:
    ambient, color, direction = chunk[:8], chunk[8:16], chunk[16:]
    return all(c[:4] == c[4:] and c[3] == 0 for c in (ambient, color)) and not any(direction[3:])


def is_plane(chunk: bytes) -> bool:
    return not any(chunk[17:]) and all(map(is_plain_float, struct.unpack(">4f", chunk[:16])))


def has_unit_normal(chunk: bytes) -> bool:
    x, y, z = struct.unpack(">3f", chunk[:12])
    return bool(abs(x * x + y * y + z * z - 1) < NORMAL_TOLERANCE)


def is_plain_float(value: float) -> bool:
    return value == 0 or (math.isfinite(value) and abs(value) > MIN_NORMAL_FLOAT)


def collision_planes_size(data: bytes) -> int:
    size = Kind.PLANES.size
    end = 0
    while fits(Kind.PLANES, 0, chunk := data[end : end + size]) and has_unit_normal(chunk):
        end += size
    return end


def parse_collision_tree(data: bytes) -> CollisionTree | None:
    size = Kind.TREE.size
    nodes = list(struct.iter_unpack(">H2h", data[: len(data) // size * size]))
    boxes = []
    index = count = 0
    while True:
        first = index + BOX_NODES
        if first >= len(nodes):
            return None
        highs, lows = (struct.unpack_from(">3h", data, (index + i) * size) for i in (1, 2))
        if any(high < low for high, low in zip(highs, lows, strict=True)):
            return None
        boxes.append(index)
        pending, seen = [first], set()
        while pending:
            node = pending.pop()
            if node in seen:
                continue
            if not first <= node < len(nodes):
                return None
            seen.add(node)
            pending += [child for child in nodes[node][1:] if child]
        count = max(count, max(seen) + 1)
        next_box = nodes[index][0]
        if next_box == LIST_END:
            return CollisionTree(boxes, count)
        if next_box <= index:
            return None
        index = next_box


def joint_tracks(chunk: bytes) -> tuple[int, ...]:
    return struct.unpack(">9H", chunk[6:])


def track_offset(track: int) -> int | None:
    track &= ~TRACK_BILLBOARD
    return None if track > TRACK_CONST_MIN else track & ~TRACK_FIXED
