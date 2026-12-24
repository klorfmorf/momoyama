import struct
from collections.abc import Callable, Iterable, Iterator
from itertools import pairwise

from tools.assets.wave import gfx
from tools.assets.wave.gfx import Macro
from tools.assets.wave.kinds import (
    BOX_NODES,
    COMMAND_SIZE,
    LIST_END,
    Kind,
    chunks,
    parse_collision_tree,
)

type PointerFormat = Callable[[int], str]


def initializer(kind: Kind, data: bytes, pointer: PointerFormat) -> list[str]:
    elements: Iterator[str]
    match kind:
        case Kind.DISPLAY_LIST:
            return display_list(data, pointer)
        case Kind.TREE:
            return tree(data)
        case Kind.BYTES:
            return byte_rows(data)
        case Kind.WORDS:
            return rows([f"0x{v:08X}" for (v,) in struct.iter_unpack(">I", data)], 8)
        case Kind.VERTICES:
            elements = map(vertex, chunks(data, kind.size))
        case Kind.LIGHTS:
            elements = map(lights, chunks(data, kind.size))
        case Kind.PLANES:
            elements = map(plane, chunks(data, kind.size))
        case _:
            raise ValueError(f"{kind} has no source")
    return [f"{element}," for element in elements]


def hex_list(values: Iterable[int], digits: int) -> str:
    return ", ".join(f"0x{value:0{digits}X}" for value in values)


def rows(values: list[str], per_row: int) -> list[str]:
    return [", ".join(values[i : i + per_row]) + "," for i in range(0, len(values), per_row)]


def byte_rows(data: bytes) -> list[str]:
    return rows([f"0x{byte:02X}" for byte in data], 16)


def vertex(chunk: bytes) -> str:
    x, y, z, flag, s, t = struct.unpack(">3hH2h", chunk[:12])
    return f"{{{{{{ {x}, {y}, {z} }}, {flag}, {{ {s}, {t} }}, {{ {hex_list(chunk[12:], 2)} }}}}}}"


def lights(chunk: bytes) -> str:
    direction = ", ".join(map(str, struct.unpack(">3b", chunk[16:19])))
    return f"gdSPDefLights1({hex_list(chunk[:3], 2)}, {hex_list(chunk[8:11], 2)}, {direction})"


def plane(chunk: bytes) -> str:
    values = map(float_literal, struct.unpack(">4f", chunk[:16]))
    return f"{{ {', '.join(values)}, {chunk[16]} }}"


def float_literal(value: float) -> str:
    candidates = (f"{value:.{digits}g}" for digits in range(1, 10))
    text = next(text for text in candidates if struct.pack(">f", float(text)) == struct.pack(">f", value))
    if "e" in text and abs(value) >= 1:
        text = f"{float(text):.0f}"
    return f"{text}f" if "." in text or "e" in text else f"{text}.0f"


def tree(data: bytes) -> list[str]:
    parsed = parse_collision_tree(data)
    nodes = list(struct.iter_unpack(">H2h", data))
    starts = sorted({0, *(parsed.boxes if parsed else ())})
    boxes = set(parsed.boxes) if parsed else set()
    lines = []
    for start, end in pairwise([*starts, len(nodes)]):
        first = start
        if start in boxes:
            following, group, extent = nodes[start]
            link = "COL_LIST_END" if following == LIST_END else following
            corners = struct.unpack_from(">6h", data, (start + 1) * Kind.TREE.size)
            lines.append(f"/* {start} */ COL_BOX({', '.join(map(str, (link, group, extent, *corners)))}),")
            first += BOX_NODES
        lines += rows([f"COL_NODE({', '.join(map(str, node))})" for node in nodes[first:end]], 4)
    return lines


def display_list(data: bytes, pointer: PointerFormat) -> list[str]:
    macros = gfx.disassemble(data, pointer)
    lines = []
    offset = 0
    while offset < len(data):
        macro = macros.get(offset) or raw_command(data, offset)
        lines.append(f"{macro.text},")
        offset += macro.size
    return lines


def raw_command(data: bytes, offset: int) -> Macro:
    words = struct.unpack_from(">2I", data, offset)
    return Macro(f"{{ {{ {hex_list(words, 8)} }} }}", COMMAND_SIZE)
