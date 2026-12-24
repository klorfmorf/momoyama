import math
import struct
from dataclasses import dataclass
from functools import cache
from typing import ClassVar, NamedTuple

from tools.assets.enemy.grid import Grid, GridItem
from tools.assets.enemy.object_types import types_by_number
from tools.assets.errors import AssetError
from tools.assets.file_list import files
from tools.assets.generated import header, write_files
from tools.assets.paths import DATA

FILE_ALIGN = 16
ADDRESS_MASK = 0xFFFFFF
DEF_SIZE = 16
SPAWN = struct.Struct(">3h3HIB3x")
POINTER_SIZE = 4


@dataclass(frozen=True)
class GridData:
    cell_size: tuple[int, int, int]
    center: tuple[float, float, float]
    size: tuple[int, int, int]
    offset: int

    FORMAT: ClassVar = struct.Struct(">3H2x3f3H2x")

    @property
    def count(self) -> int:
        return math.prod(self.size)

    @property
    def cells(self) -> int:
        return self.offset + self.FORMAT.size

    @property
    def end(self) -> int:
        return self.cells + self.count * POINTER_SIZE


def find_grid(data: bytes) -> GridData | None:
    for offset in range(SPAWN.size, len(data) - GridData.FORMAT.size, 4):
        values = GridData.FORMAT.unpack_from(data, offset)
        grid = GridData(values[:3], values[3:6], values[6:], offset)
        if not all(grid.cell_size) or not all(grid.size):
            continue
        if grid.end <= len(data) < grid.end + FILE_ALIGN and not any(data[grid.end :]):
            return grid
    return None


class Place(NamedTuple):
    position: tuple[int, ...]
    rotation: tuple[int, ...]
    definition: int
    cell: int | None = None


def extract_objects(name: str, data: bytes) -> list[str]:
    grid = find_grid(data)
    if grid is None:
        raise AssetError("no grid")
    pointers = [address & ADDRESS_MASK for address in struct.unpack_from(f">{grid.count}I", data, grid.cells)]
    cells = {offset: index for index, offset in enumerate(pointers) if offset}
    starts = sorted(cells)
    ends = [*starts, grid.offset]
    first = find_places(data, ends[0], grid.offset)
    lists = [read_places(data, start, end, cells.get(start)) for start, end in zip([first, *starts], ends, strict=True)]
    places = source_order(lists, first // DEF_SIZE)

    types = [definition(data, index) for index in range(first // DEF_SIZE)]
    check_grid(grid, [(types[place.definition][0], place) for place in places])
    lines = [f"// Stage {name.rpartition('_')[2]}", "", f"cell {' '.join(map(str, grid.cell_size))}", ""]
    names = [" ".join(types[place.definition][1]) for place in places]
    width = max(map(len, names), default=0)
    lines += [f"{name:{width}} {where(place)}" for name, place in zip(names, places, strict=True)]
    return lines if places else lines[:-1]


def where(place: Place) -> str:
    words = [triple("pos", place.position)]
    if any(place.rotation):
        words.append(triple("rot", place.rotation))
    if place.cell is not None:
        words.append("near")
    return " ".join(words)


def find_places(data: bytes, first_end: int, end: int) -> int:
    for first in range(first_end - SPAWN.size, -1, -SPAWN.size):
        objects = {SPAWN.unpack_from(data, place)[6] for place in range(first, end, SPAWN.size)} - {0}
        if len(objects) * DEF_SIZE == first and all(
            address & ADDRESS_MASK in range(0, first, DEF_SIZE) for address in objects
        ):
            return first
    raise AssetError("no places")


def read_places(data: bytes, start: int, end: int, cell: int | None) -> list[Place]:
    last = end - SPAWN.size
    if any(data[last:end]):
        raise AssetError(f"the list at 0x{start:X} has no end")
    places = []
    for offset in range(start, last, SPAWN.size):
        *values, address, spawned = SPAWN.unpack_from(data, offset)
        if not address or spawned:
            raise AssetError(f"unknown place at 0x{offset:X}")
        places.append(Place(tuple(values[:3]), tuple(values[3:]), (address & ADDRESS_MASK) // DEF_SIZE, cell))
    return places


def source_order(lists: list[list[Place]], count: int) -> list[Place]:
    rest = [iter(places) for places in lists]
    heads = [next(places, None) for places in rest]
    merged = []
    seen = 0
    while any(heads):
        for index, place in enumerate(heads):
            if place is not None and place.definition <= seen:
                seen = max(seen, place.definition + 1)
                merged.append(place)
                heads[index] = next(rest[index], None)
                break
        else:
            raise AssetError("the objects are in no order")
    if seen != count:
        raise AssetError("an object has no place")
    return merged


def definition(data: bytes, index: int) -> tuple[int, list[str]]:
    kind, *values = struct.unpack_from(">H2x3I", data, index * DEF_SIZE)
    object_type = types_by_number().get(kind)
    if object_type is None:
        raise AssetError(f"config/objects.txt has no object {kind}")
    return kind, [object_type.name, *object_type.arguments(tuple(values))]


def check_grid(data: GridData, places: list[tuple[int, Place]]) -> None:
    grid = Grid.around(
        data.cell_size, [GridItem(kind, place.position, place.cell is not None) for kind, place in places]
    )
    if (grid.center, grid.count) != (data.center, data.size) or any(
        place.cell not in (None, grid.index(place.position)) for _, place in places
    ):
        raise AssetError("the grid is not around the objects")


def triple(name: str, values: tuple[int, ...]) -> str:
    return f"{name}({','.join(map(str, values))})"


@cache
def write_header() -> None:
    lines = ['#include "common.h"', '#include "task.h"', '#include "enemy/ene_main.h"', '#include "enemy/ene_spawn.h"']
    for file in files():
        if file.kind == "enemy":
            lines += [
                "",
                f"extern EneSpawn  g_{file.name}_spawns[];",
                f"extern EneGrid   g_{file.name}_grid;",
                f"extern EneSpawn *g_{file.name}_cells[];",
            ]
    write_files(DATA / "enemy", "enemy/header", {"enemy.h": header("enemy_data", lines)})
