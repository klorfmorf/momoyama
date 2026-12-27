"""Divide a wave into pieces and source files, as defined in config/<version>/wave/."""

from bisect import bisect_right
from collections.abc import Mapping
from itertools import groupby
from typing import NamedTuple

from tools.extract.coverage import Range, check_coverage
from tools.extract.symbol_files import Symbol
from tools.extract.wave.pieces import Kind, Piece, WaveData
from tools.shared.anim.script import SUFFIX
from tools.shared.errors import AssetError

KINDS = {
    "vtx": Kind.VERTICES,
    "lights": Kind.LIGHTS,
    "dl": Kind.DISPLAY_LIST,
    "planes": Kind.PLANES,
    "tree": Kind.TREE,
    "keys": Kind.KEYS,
    "joints": Kind.JOINTS,
    "items": Kind.ITEMS,
    "anim": Kind.HEADER,
    "hit": Kind.HEADER,
    "se": Kind.HEADER,
}


class Unit(NamedTuple):
    """A source file of a wave."""

    file: str
    pieces: list[Piece]

    @property
    def name(self) -> str:
        return self.file.rpartition(".")[0]

    @property
    def is_animation(self) -> bool:
        return self.file.endswith(SUFFIX)


class WaveLayout:
    def __init__(self, wave: str, start: int, data: bytes, symbols: Mapping[int, Symbol]) -> None:
        self.wave = wave
        self.data = WaveData(start, data)
        self.symbols = symbols
        self.symbol_addresses = sorted(symbols)
        self.pieces = [
            piece(address, symbols[address])
            for address in self.symbol_addresses
            if symbols[address].source
        ]
        ranges = [Range(piece.start, piece.end, piece.name) for piece in self.pieces]
        check_coverage(data, start, ranges)
        self.units = divide(self.pieces)

    def piece_at(self, address: int) -> Piece | None:
        index = bisect_right(self.pieces, address, key=lambda piece: piece.start) - 1
        if index >= 0 and address < self.pieces[index].end:
            return self.pieces[index]
        return None


def piece(address: int, symbol: Symbol) -> Piece:
    kind = KINDS[symbol.kind]
    if symbol.size % kind.size:
        raise AssetError(f"the size of {symbol.name} is not a multiple of {kind.size}")
    return Piece(address, address + symbol.size, kind, symbol.name, symbol.source or "")


def divide(pieces: list[Piece]) -> list[Unit]:
    units = [
        Unit(source, list(group)) for source, group in groupby(pieces, lambda piece: piece.source)
    ]
    files = [unit.file for unit in units]
    for file in files:
        if files.count(file) > 1:
            raise AssetError(f"the symbols of {file} are not consecutive")
    return units
