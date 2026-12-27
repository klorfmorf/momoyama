"""Generate the .c file for a model or collision."""

from bisect import bisect_right
from collections.abc import Iterable

from tools.extract.wave.collision import plane_lines, tree_lines
from tools.extract.wave.layout import Unit, WaveLayout
from tools.extract.wave.model import display_list_lines, lights, vertex_lines
from tools.extract.wave.pieces import Kind, Piece
from tools.shared.texture.image import format_of

AMBIENT_SIZE = 8


class UnitSource:
    def __init__(self, unit: Unit, layout: WaveLayout, refs: list[WaveLayout]) -> None:
        self.unit = unit
        self.layout = layout
        self.layouts = [layout, *refs]

    def lines(self) -> list[str]:
        lines = ['#include "data/wave.h"']
        lines += [f'#include "gfx/{layout.wave}/{layout.wave}.h"' for layout in self.layouts]
        for piece in self.unit.pieces:
            lines += ["", *self.definition(piece)]
        return lines

    def definition(self, piece: Piece) -> list[str]:
        data = self.layout.data.read(piece.start, piece.end)
        rows: Iterable[str]
        match piece.kind:
            case Kind.LIGHTS:
                return [f"{piece.kind.ctype} {piece.name} = {lights(data)};"]
            case Kind.VERTICES:
                rows = vertex_lines(data)
            case Kind.DISPLAY_LIST:
                rows = display_list_lines(data, self.pointer)
            case Kind.PLANES:
                rows = plane_lines(data)
            case Kind.TREE:
                rows = tree_lines(data)
            case kind:
                raise ValueError(f"unexpected {kind} in a .c file")
        declaration = f"{piece.kind.ctype} {piece.name}[]"
        return [f"{declaration} = {{", *(f"    {row}" for row in rows), "};"]

    def pointer(self, address: int) -> str:
        """Return the C expression for an address in a display list."""
        if piece := self.layout.piece_at(address):
            return element(piece, address)
        for layout in self.layouts:
            if expression := symbol_pointer(layout, address):
                return expression
        return f"0x{address:08X}"


def element(piece: Piece, address: int) -> str:
    """Return the C expression for an address inside a piece."""
    offset = address - piece.start
    if piece.kind is Kind.LIGHTS:
        member = "l[0]" if offset == AMBIENT_SIZE else "a"
        return f"&{piece.name}.{member}"
    index = offset // piece.kind.size
    return f"&{piece.name}[{index}]" if index else piece.name


def symbol_pointer(layout: WaveLayout, address: int) -> str | None:
    """
    Return the C expression for the address of a symbol or a texture buffer's palette.

    The palette follows the pixels, so its address lies within the buffer.
    """
    index = bisect_right(layout.symbol_addresses, address) - 1
    if index < 0:
        return None
    start = layout.symbol_addresses[index]
    symbol = layout.symbols[start]
    offset = address - start
    if offset == 0:
        return symbol.name
    if symbol.pic and has_palette(symbol.pic) and offset < symbol.size:
        return f"{symbol.name} + 0x{offset:X}"
    return None


def has_palette(texture: str) -> bool:
    expected = format_of(texture)
    return expected is not None and expected.has_palette
