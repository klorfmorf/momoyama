import math
import re
from pathlib import Path
from typing import NamedTuple

from tools.assets.command_line import compile_file
from tools.assets.enemy.grid import Grid, GridItem
from tools.assets.enemy.object_types import ARGUMENT_COUNT, ObjectType, types_by_name
from tools.assets.errors import SourceError, located
from tools.assets.generated import to_text
from tools.assets.text import SIGNED_SHORT, line_directive, look_up, source_lines

TRIPLE = re.compile(r"(pos|rot)\((-?\d+),(-?\d+),(-?\d+)\)")
ANGLES = range(0x10000)
NEAR = "near"
CELL_EXAMPLE = "cell 200 200 200"
CELLS_PER_LINE = 8


class Object(NamedTuple):
    line: int
    type: ObjectType
    arguments: tuple[str, ...]
    position: tuple[int, ...]
    rotation: tuple[int, ...]
    near: bool

    @property
    def definition(self) -> str:
        return f"{{ {self.type.number}, {{ {', '.join(self.arguments)} }} }}"


def split_words(line: str) -> list[str]:
    words = [""]
    depth = 0
    for character in line:
        depth += (character == "(") - (character == ")")
        if depth < 0:
            break
        if not character.isspace():
            words[-1] += character
        elif not depth and words[-1]:
            words.append("")
    if depth:
        raise SourceError("the parentheses do not match")
    return [word for word in words if word]


def parse_object(line_number: int, words: list[str]) -> Object:
    name, *words = words
    object_type = look_up(name, types_by_name(), "object in config/objects.txt called")
    arguments, words = words[:ARGUMENT_COUNT], words[ARGUMENT_COUNT:]
    if len(arguments) < ARGUMENT_COUNT or any(word == NEAR or TRIPLE.fullmatch(word) for word in arguments):
        raise SourceError(f"{name} needs {ARGUMENT_COUNT} arguments in front of pos(x,y,z)")
    values: dict[str, tuple[int, ...]] = {}
    near = False
    for word in words:
        if word == NEAR and not near:
            near = True
        elif (match := TRIPLE.fullmatch(word)) and match[1] not in values:
            key, *numbers = match.groups()
            values[key] = tuple(map(int, numbers))
            limits = SIGNED_SHORT if key == "pos" else ANGLES
            if any(number not in limits for number in values[key]):
                raise SourceError(f"{word}: the numbers have to be from {limits[0]} to {limits[-1]}")
        else:
            raise SourceError(f"{word!r} is unknown here; behind the arguments are pos(x,y,z), rot(x,y,z) and {NEAR}")
    if "pos" not in values:
        raise SourceError(f"{name} has no pos(x,y,z)")
    return Object(line_number, object_type, tuple(arguments), values["pos"], values.get("rot", (0, 0, 0)), near)


def parse_cell_size(words: list[str]) -> tuple[int, ...]:
    if len(words) != 4 or not all(word.isdigit() and 0 < int(word) < 0x10000 for word in words[1:]):
        raise SourceError(f"the size of the cells is three numbers, like: {CELL_EXAMPLE}")
    return tuple(map(int, words[1:]))


def parse(path: Path) -> tuple[tuple[int, ...], list[Object]]:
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
                raise SourceError("there is another line for the size of the cells")
    if cell_size is None:
        raise SourceError(f"there is no line for the size of the cells, like: {CELL_EXAMPLE}", path=path)
    return cell_size, objects


def compile_objects(path: Path) -> str:
    name = path.stem
    cell_size, objects = parse(path)
    grid = Grid.around(cell_size, [GridItem(item.type.number, item.position, item.near) for item in objects])

    definitions: dict[str, str] = {}
    lines = ['#include "data/enemy/enemy.h"', ""]
    for item in objects:
        if item.definition not in definitions:
            definitions[item.definition] = f"g_{name}_def_{len(definitions)}"
            lines += [line_directive(item.line, path), f"EneDef {definitions[item.definition]} = {item.definition};"]

    cells: dict[int, list[Object]] = {}
    for item in objects:
        if item.near:
            cells.setdefault(grid.index(item.position), []).append(item)
    lists = {f"g_{name}_spawns": [item for item in objects if not item.near]}
    cell_names = {}
    for number, index in enumerate(sorted(cells), start=1):
        cell_names[index] = f"g_{name}_spawns_{number}"
        lists[cell_names[index]] = cells[index]
    for list_name, items in lists.items():
        lines += ["", f"EneSpawn {list_name}[] = {{"]
        for item in items:
            place = ", ".join(map(str, (*item.position, *item.rotation)))
            lines.append(f"    {{ {place}, &{definitions[item.definition]} }},")
        lines += ["    { 0 },", "};"]

    count = math.prod(grid.count)
    lines += [
        "",
        f"EneGrid g_{name}_grid = {{",
        f"    {', '.join(map(str, grid.cell_size))},",
        f"    {', '.join(f'{value}f' for value in grid.center)},",
        f"    {', '.join(map(str, grid.count))},",
        "};",
        "",
        f"EneSpawn *g_{name}_cells[{count}] = {{",
    ]
    pointers = [cell_names.get(index, "NULL") for index in range(count)]
    for index in range(0, count, CELLS_PER_LINE):
        lines.append(f"    {', '.join(pointers[index : index + CELLS_PER_LINE])},")
    return to_text([*lines, "};"])


if __name__ == "__main__":
    compile_file("Compile the objects of a stage (data/enemy/*.txt) to C.", compile_objects)
