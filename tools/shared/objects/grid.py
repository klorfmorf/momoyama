"""
Divide a stage into a grid of cells. A "near" object appears only when the player is close to its
cell.

The grid starts at the minimum position of all objects. A position on the border between two cells
belongs to the lower cell.
"""

from collections.abc import Iterator
from dataclasses import dataclass, replace
from typing import NamedTuple, Self

# Objects of this type do not extend the grid unless they are "near" objects
CAMERA = "def_camera_vset"

type Position = tuple[int, int, int]


class GridItem(NamedTuple):
    type_name: str
    position: Position
    near: bool


@dataclass(frozen=True)
class Grid:
    cell_size: Position
    start: Position
    count: Position

    @classmethod
    def around(cls, cell_size: Position, items: list[GridItem]) -> Self:
        """Create the smallest grid that contains the items."""
        if not items:
            return cls(cell_size, (0, 0, 0), (1, 1, 1))
        x, y, z = zip(*(item.position for item in items), strict=True)
        grid = cls(cell_size, (min(x), min(y), min(z)), (1, 1, 1))

        cells = [
            grid.cell(item.position) for item in items if item.near or item.type_name != CAMERA
        ]
        if not cells:
            return grid
        x, y, z = zip(*cells, strict=True)
        return replace(grid, count=(max(x) + 1, max(y) + 1, max(z) + 1))

    @property
    def center(self) -> Iterator[float]:
        for start, size, count in zip(self.start, self.cell_size, self.count, strict=True):
            yield start + size * count / 2

    def cell(self, position: Position) -> Position:
        def along(axis: int) -> int:
            distance = position[axis] - self.start[axis]
            return max(distance - 1, 0) // self.cell_size[axis]

        return along(0), along(1), along(2)

    def index(self, position: Position) -> int:
        """Return the cell array index, where z varies fastest."""
        x, y, z = self.cell(position)
        _, height, depth = self.count
        return (x * height + y) * depth + z
