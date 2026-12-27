"""
Format wave collision, which consists of planes and a tree for locating the planes at a position.

The tree is an array of nodes, each containing three 16-bit numbers. It is divided into one or more
boxes:

    nodes 0 to 2    box (index of the next box, group and extent, maximum and minimum corner)
    nodes 3 to ...  binary tree (plane, child node in front of the plane, child node behind it)
"""

import struct
from collections.abc import Iterator
from itertools import batched, pairwise

from tools.extract.wave.pieces import Kind, split

NODE = struct.Struct(">H2h")
BOX = struct.Struct(">H2h 6h")
BOX_NODES = 3
LIST_END = 0xFFFF
NODES_PER_LINE = 4


def read_node(data: bytes, node: int) -> tuple[int, int, int]:
    plane, front, behind = NODE.unpack_from(data, node * NODE.size)
    return plane, front, behind


def find_boxes(data: bytes) -> list[int]:
    """Return the index of the first node of each box."""
    boxes = []
    box = 0
    while box != LIST_END:
        boxes.append(box)
        box, _, _ = read_node(data, box)
    return boxes


def tree_lines(data: bytes) -> list[str]:
    lines = []
    node_count = len(data) // NODE.size
    for box, box_end in pairwise([*find_boxes(data), node_count]):
        lines.append(box_line(data, box))
        nodes = [read_node(data, node) for node in range(box + BOX_NODES, box_end)]
        for row in batched(nodes, NODES_PER_LINE):
            macros = [f"COL_NODE({plane}, {front}, {behind})" for plane, front, behind in row]
            lines.append(f"{', '.join(macros)},")
    return lines


def box_line(data: bytes, box: int) -> str:
    next_box, *values = BOX.unpack_from(data, box * NODE.size)
    link = "COL_LIST_END" if next_box == LIST_END else next_box
    return f"/* {box} */ COL_BOX({link}, {', '.join(map(str, values))}),"


def plane_lines(data: bytes) -> Iterator[str]:
    for plane in split(data, Kind.PLANES.size):
        *normal_and_distance, group = struct.unpack(">4fB3x", plane)
        coefficients = ", ".join(map(float_text, normal_and_distance))
        yield f"{{ {coefficients}, {group} }},"


def float_text(value: float) -> str:
    """Return the shortest C literal that exactly represents a 32-bit float."""
    exact = struct.pack(">f", value)
    digits = 1
    text = f"{value:.{digits}g}"
    while struct.pack(">f", float(text)) != exact:
        digits += 1
        text = f"{value:.{digits}g}"

    if "e" in text and abs(value) >= 1:
        text = f"{float(text):.0f}"
    if "." not in text and "e" not in text:
        text += ".0"
    return f"{text}f"
