"""
Decompile stage objects to a list with one object per line. The format is described in
tools/compile/objects.py.

Each file consists of:

    definitions    type and arguments of each distinct object
    lists          placed objects (one list of permanent objects, then one list per cell)
    grid           cell size, center, and cell count, followed by the list address of each cell

config/<version>/objects.txt defines the address and size of each part.
"""

import struct
from typing import NamedTuple

from tools.extract.symbol_files import check_symbols, symbol_data, symbol_of, symbols_of
from tools.shared.binary import FILE_ADDRESS
from tools.shared.errors import AssetError
from tools.shared.objects.grid import Position
from tools.shared.objects.object_types import types_by_number

DEFINITION = struct.Struct(">H2x3I")  # Object type, arguments
SPAWN = struct.Struct(">3h3HI4x")  # Position, rotation, address of the definition
CELL_SIZE = struct.Struct(">3H")  # At the start of the grid


class Spawn(NamedTuple):
    position: Position
    rotation: Position
    definition: int  # Offset in the file
    near: bool


def extract_objects(name: str, data: bytes) -> list[str]:
    symbols = symbols_of("objects", name)
    check_symbols(symbols, data, FILE_ADDRESS)
    grid = symbol_data(symbol_of("objects", name, "grid"), data, FILE_ADDRESS)
    cell_size = CELL_SIZE.unpack_from(grid)
    lists = [
        read_list(symbol_data(symbol, data, FILE_ADDRESS), near=symbol.kind == "near_spawns")
        for symbol in symbols
        if symbol.kind in ("spawns", "near_spawns")
    ]
    objects = in_source_order(lists)

    definitions = [definition(data, spawn.definition) for spawn in objects]
    width = max(map(len, definitions), default=0)

    stage = name.rpartition("_")[2]
    lines = [f"// Stage {stage}", "", f"cell {' '.join(map(str, cell_size))}"]
    if objects:
        lines.append("")
    for text, spawn in zip(definitions, objects, strict=True):
        lines.append(f"{text:{width}} {placement(spawn)}")
    return lines


def read_list(data: bytes, *, near: bool) -> list[Spawn]:
    """Read a list, which is terminated by an empty entry."""
    spawns = []
    for x, y, z, x_angle, y_angle, z_angle, address in SPAWN.iter_unpack(data[: -SPAWN.size]):
        spawns.append(Spawn((x, y, z), (x_angle, y_angle, z_angle), address - FILE_ADDRESS, near))
    return spawns


def in_source_order(lists: list[list[Spawn]]) -> list[Spawn]:
    """
    Merge the lists into an order that compiles to an identical file.

    tools/compile/objects.py stores the definitions in order of first use. Therefore, the next
    object must use either a previously used definition or the next unused one.
    """
    # Reversed so that objects can be removed from the end
    pending = [spawns[::-1] for spawns in lists if spawns]
    objects = []
    next_definition = 0
    while pending:
        ready = (spawns for spawns in pending if spawns[-1].definition <= next_definition)
        spawns = next(ready, None)
        if spawns is None:
            raise AssetError(
                f"the definition at 0x{next_definition:X} is not used before the ones after it"
            )
        spawn = spawns.pop()
        next_definition = max(next_definition, spawn.definition + DEFINITION.size)
        objects.append(spawn)
        pending = [spawns for spawns in pending if spawns]
    return objects


def definition(data: bytes, offset: int) -> str:
    number, *arguments = DEFINITION.unpack_from(data, offset)
    object_type = types_by_number().get(number)
    if object_type is None:
        raise AssetError(f"object type {number} is not defined in include/stage_object_types.h")
    return " ".join([object_type.name, *object_type.arguments(arguments)])


def placement(spawn: Spawn) -> str:
    words = [f"pos({','.join(map(str, spawn.position))})"]
    if any(spawn.rotation):
        words.append(f"rot({','.join(map(str, spawn.rotation))})")
    if spawn.near:
        words.append("near")
    return " ".join(words)
