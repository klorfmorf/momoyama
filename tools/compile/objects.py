"""
Compile stage objects to C. The source contains one object per line:

    cell 5000 5000 5000                             cell size (see tools/shared/objects/grid.py)
    tree 0 0 0 pos(100,0,-50)                       type from include/stage_object_types.h, 3 arguments
    tree 0 0 0 pos(150,0,0) rot(0,256,0) near       appears only when the player is nearby
"""

import math
import re
from itertools import batched
from pathlib import Path
from typing import NamedTuple

from tools.shared.command_line import compile_file
from tools.shared.errors import SourceError, located
from tools.shared.generated import to_text
from tools.shared.objects.grid import Grid, GridItem, Position
from tools.shared.objects.object_types import ARGUMENT_COUNT, ObjectType, types_by_name
from tools.shared.text import (
    INTEGER,
    SIGNED_SHORT,
    is_number,
    line_directive,
    look_up,
    source_lines,
)

VECTOR = re.compile(rf"(pos|rot)\(({INTEGER}),({INTEGER}),({INTEGER})\)", re.ASCII)
ANGLES = range(0x10000)
NEAR = "near"
CELL_SIZES = range(1, 0x10000)
CELL_EXAMPLE = "cell 200 200 200"
CELLS_PER_LINE = 8


class Object(NamedTuple):
    line: int
    type: ObjectType
    arguments: list[str]
    position: Position
    rotation: Position
    near: bool

    @property
    def definition(self) -> str:
        """Return the C initializer of the EneDef."""
        return f"{{ OBJECT_{self.type.name}, {{ {', '.join(self.arguments)} }} }}"


def parse(path: Path) -> tuple[Position, list[Object]]:
    cell_size = None
    objects = []
    for line_number, line in source_lines(path):
        with located(path=path, line=line_number):
            words = split_words(line)
            if words[0] != "cell":
                objects.append(parse_object(line_number, words))
            elif cell_size is None:
                cell_size = parse_cell_size(words)
            else:
                raise SourceError("duplicate cell size")
    if cell_size is None:
        raise SourceError(f"missing cell size, such as {CELL_EXAMPLE}", path=path)
    return cell_size, objects


def split_words(line: str) -> list[str]:
    """Split at whitespace, treating parenthesized values such as pos(1, 2, 3) as one word."""
    words = [""]
    depth = 0
    for character in line:
        if character == "(":
            depth += 1
        elif character == ")":
            depth -= 1
        if depth < 0:
            break
        if not character.isspace():
            words[-1] += character
        elif depth == 0 and words[-1]:
            words.append("")
    if depth:
        raise SourceError("unbalanced parentheses")
    return [word for word in words if word]


def parse_cell_size(words: list[str]) -> Position:
    sizes = [int(word) for word in words[1:] if is_number(word)]
    if len(words) != 4 or len(sizes) != 3 or not all(size in CELL_SIZES for size in sizes):
        raise SourceError(
            f"the cell size must be three numbers from {CELL_SIZES[0]} to {CELL_SIZES[-1]}, "
            f"such as {CELL_EXAMPLE}"
        )
    x, y, z = sizes
    return x, y, z


def parse_object(line: int, words: list[str]) -> Object:
    name, *rest = words
    arguments = rest[:ARGUMENT_COUNT]
    options = rest[ARGUMENT_COUNT:]

    object_type = look_up(name, types_by_name(), "object type")
    if len(arguments) < ARGUMENT_COUNT or any(map(is_option, arguments)):
        raise SourceError(f"{name} requires {ARGUMENT_COUNT} arguments before pos(x,y,z)")

    position = None
    rotation = None
    near = False
    for word in options:
        vector = VECTOR.fullmatch(word)
        kind = vector[1] if vector else word
        if kind == NEAR and not near:
            near = True
        elif vector and kind == "pos" and position is None:
            position = parse_vector(vector, SIGNED_SHORT)
        elif vector and kind == "rot" and rotation is None:
            rotation = parse_vector(vector, ANGLES)
        else:
            raise SourceError(
                f"unexpected {word!r} (the arguments are followed by pos(x,y,z), "
                f"and optionally rot(x,y,z) and {NEAR})"
            )
    if position is None:
        raise SourceError(f"{name} requires pos(x,y,z)")
    return Object(line, object_type, arguments, position, rotation or (0, 0, 0), near)


def is_option(word: str) -> bool:
    return word == NEAR or VECTOR.fullmatch(word) is not None


def parse_vector(vector: re.Match[str], limits: range) -> Position:
    _, *components = vector.groups()
    x, y, z = map(int, components)
    if any(component not in limits for component in (x, y, z)):
        raise SourceError(f"{vector[0]}: components must be from {limits[0]} to {limits[-1]}")
    return x, y, z


def compile_objects(path: Path) -> str:
    """The layout of the compiled file is described in tools/extract/objects.py."""
    cell_size, objects = parse(path)
    grid_items = [GridItem(item.type.name, item.position, item.near) for item in objects]
    grid = Grid.around(cell_size, grid_items)
    prefix = f"g_{path.stem}"

    cells: dict[int, list[Object]] = {}
    for item in objects:
        if item.near:
            cells.setdefault(grid.index(item.position), []).append(item)
    lists = {
        index: f"{prefix}_spawns_{number}" for number, index in enumerate(sorted(cells), start=1)
    }

    definitions = name_definitions(prefix, objects)
    lines = ['#include "data/objects.h"', '#include "stage_object_types.h"', ""]
    lines += definition_lines(path, objects, definitions)
    always = [item for item in objects if not item.near]
    lines += list_lines(f"{prefix}_spawns", always, definitions)
    for index, name in lists.items():
        lines += list_lines(name, cells[index], definitions)
    lines += grid_lines(prefix, grid)
    lines += cell_lines(prefix, grid, lists)
    return to_text(lines)


def name_definitions(prefix: str, objects: list[Object]) -> dict[str, str]:
    """Objects with the same type and arguments share a definition."""
    distinct = dict.fromkeys(item.definition for item in objects)
    return {definition: f"{prefix}_def_{number}" for number, definition in enumerate(distinct)}


def definition_lines(path: Path, objects: list[Object], names: dict[str, str]) -> list[str]:
    first_lines: dict[str, int] = {}
    for item in objects:
        first_lines.setdefault(item.definition, item.line)

    lines = []
    for definition, name in names.items():
        directive = line_directive(first_lines[definition], path)
        lines += [directive, f"EneDef {name} = {definition};"]
    return lines


def list_lines(name: str, objects: list[Object], definitions: dict[str, str]) -> list[str]:
    lines = ["", f"EneSpawn {name}[] = {{"]
    for item in objects:
        vectors = ", ".join(map(str, (*item.position, *item.rotation)))
        lines.append(f"    {{ {vectors}, &{definitions[item.definition]} }},")
    return [*lines, "    { 0 },", "};"]


def grid_lines(prefix: str, grid: Grid) -> list[str]:
    return [
        "",
        f"EneGrid {prefix}_grid = {{",
        f"    {', '.join(map(str, grid.cell_size))},",
        f"    {', '.join(f'{value}f' for value in grid.center)},",
        f"    {', '.join(map(str, grid.count))},",
        "};",
    ]


def cell_lines(prefix: str, grid: Grid, lists: dict[int, str]) -> list[str]:
    count = math.prod(grid.count)
    pointers = [lists.get(index, "NULL") for index in range(count)]
    lines = ["", f"EneSpawn *{prefix}_cells[{count}] = {{"]
    lines += [f"    {', '.join(row)}," for row in batched(pointers, CELLS_PER_LINE)]
    return [*lines, "};"]


if __name__ == "__main__":
    compile_file("Compile stage objects (data/<version>/objects/*.txt) to C.", compile_objects)
