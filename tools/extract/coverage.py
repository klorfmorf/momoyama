"""Verify that a file's symbols cover all of its data."""

from collections.abc import Iterable
from typing import NamedTuple

from tools.shared.errors import AssetError


class Range(NamedTuple):
    start: int
    end: int
    name: str


def check_coverage(data: bytes, start: int, ranges: Iterable[Range]) -> None:
    """Raise an error if ranges overlap or if the gaps between them contain nonzero data."""
    data_end = start + len(data)
    position = start
    for current in [*sorted(ranges), Range(data_end, data_end, "the end of the file")]:
        if current.start < position:
            raise AssetError(
                f"{current.name} is at 0x{current.start:08X}, "
                f"but the data before it ends at 0x{position:08X}"
            )
        if any(data[position - start : current.start - start]):
            raise AssetError(
                f"no symbol for the data between 0x{position:08X} and 0x{current.start:08X}"
            )
        position = current.end
