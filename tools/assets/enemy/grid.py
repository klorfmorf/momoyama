from dataclasses import dataclass, replace
from typing import NamedTuple, Self

CAMERA = 142


class GridItem(NamedTuple):
    type_number: int
    position: tuple[int, ...]
    near: bool


@dataclass(frozen=True)
class Grid:
    cell_size: tuple[int, ...]
    start: tuple[int, ...]
    count: tuple[int, ...]

    @classmethod
    def around(cls, cell_size: tuple[int, ...], places: list[GridItem]) -> Self:
        if not places:
            return cls(cell_size, (0,) * 3, (1,) * 3)
        start = tuple(min(place.position[axis] for place in places) for axis in range(3))
        grid = cls(cell_size, start, (0,) * 3)
        cells = [grid.cell(place.position) for place in places if place.near or place.type_number != CAMERA]
        cells = cells or [(0,) * 3]
        return replace(grid, count=tuple(max(cell[axis] for cell in cells) + 1 for axis in range(3)))

    @property
    def center(self) -> tuple[float, ...]:
        return tuple(
            start + size * count / 2 for start, size, count in zip(self.start, self.cell_size, self.count, strict=True)
        )

    def cell(self, position: tuple[int, ...]) -> tuple[int, ...]:
        return tuple(
            max(-((start - value) // size) - 1, 0)
            for value, start, size in zip(position, self.start, self.cell_size, strict=True)
        )

    def index(self, position: tuple[int, ...]) -> int:
        x, y, z = self.cell(position)
        return (x * self.count[1] + y) * self.count[2] + z
