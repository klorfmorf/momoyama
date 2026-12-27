"""Format a model's vertices, lights, and display lists as C."""

import struct
from collections.abc import Callable, Iterator

from tools.extract.wave import gfx
from tools.extract.wave.pieces import Kind, split

VERTEX = struct.Struct(">3hH2h4s")  # Position, flag, texture coordinates, color or normal
LIGHTS = struct.Struct(">3s5x3s5x3b5x")  # Ambient color, light color, light direction


def hex_bytes(data: bytes) -> str:
    return ", ".join(f"0x{byte:02X}" for byte in data)


def vertex_lines(data: bytes) -> Iterator[str]:
    for vertex in split(data, Kind.VERTICES.size):
        x, y, z, flag, s, t, color = VERTEX.unpack(vertex)
        yield f"{{{{{{ {x}, {y}, {z} }}, {flag}, {{ {s}, {t} }}, {{ {hex_bytes(color)} }}}}}},"


def lights(data: bytes) -> str:
    ambient, color, x, y, z = LIGHTS.unpack(data)
    return f"gdSPDefLights1({hex_bytes(ambient)}, {hex_bytes(color)}, {x}, {y}, {z})"


def display_list_lines(data: bytes, pointer: Callable[[int], str]) -> list[str]:
    return [f"{macro}," for macro in gfx.disassemble(data, pointer)]
