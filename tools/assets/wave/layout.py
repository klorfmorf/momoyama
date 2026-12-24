from bisect import bisect_right
from collections.abc import Iterator, Mapping
from itertools import pairwise
from typing import NamedTuple

from tools.assets.anim.script import SUFFIX
from tools.assets.symbol_files import Symbol
from tools.assets.wave import kinds
from tools.assets.wave.kinds import Kind
from tools.assets.wave.scan import END_DL, Region, WaveData, WaveScan

UNIT_ALIGN = 16
WORD_SIZE = 4

PUBLIC_KINDS = (Kind.DISPLAY_LIST, Kind.HEADER, Kind.PLANES, Kind.TREE)
RAW_KINDS = (Kind.BYTES, Kind.WORDS)
POINTED_KINDS = (Kind.DISPLAY_LIST, Kind.JOINTS)
POINTER_FLAGS = 0xF0000000
SYMBOL_KINDS = {"planes": Kind.PLANES, "tree": Kind.TREE}


class Item(NamedTuple):
    start: int
    end: int
    kind: Kind
    name: str

    @property
    def size(self) -> int:
        return self.end - self.start

    @property
    def is_array(self) -> bool:
        return self.kind is not Kind.LIGHTS or self.size != self.kind.size

    @property
    def declaration(self) -> str:
        return f"{self.kind.ctype} {self.name}{'[]' if self.is_array else ''}"


class Unit(NamedTuple):
    name: str
    items: list[Item]

    @property
    def is_animation(self) -> bool:
        return any(item.kind is Kind.HEADER for item in self.items)

    @property
    def file(self) -> str:
        return f"{self.name}{SUFFIX if self.is_animation else '.c'}"


def align_up(value: int, align: int) -> int:
    return value + -value % align


class WaveLayout:
    def __init__(self, wave: str, start: int, data: bytes, symbols: Mapping[int, Symbol]) -> None:
        self.wave = wave
        self.data = WaveData(start, data)
        self.symbols = symbols

        scan = WaveScan(self.data, symbols)
        self.headers = scan.headers
        self.joints = scan.joints
        self.units = self.find_units(self.find_items(scan.regions))
        self.items = [item for unit in self.units for item in unit.items]

    def find_item(self, addr: int) -> Item | None:
        index = bisect_right(self.items, addr, key=lambda item: item.start) - 1
        if index >= 0 and addr < self.items[index].end:
            return self.items[index]
        return None

    def stray_pointers(self, refs: "list[WaveLayout]") -> Iterator[tuple[Item, int, Item]]:
        targets = {item.start: item for layout in (self, *refs) for item in layout.items if item.kind in POINTED_KINDS}
        for item in self.items:
            if item.kind not in RAW_KINDS:
                continue
            for addr in range(align_up(item.start, WORD_SIZE), item.end - WORD_SIZE + 1, WORD_SIZE):
                (value,) = self.data.read_words(addr, 1)
                if target := targets.get(value & ~POINTER_FLAGS):
                    yield item, addr, target

    def unnamed_symbols(self) -> dict[int, Symbol]:
        return {
            item.start: Symbol(item.name, self.symbol_kind(item))
            for item in self.items
            if item.kind in PUBLIC_KINDS and item.start not in self.symbols
        }

    def symbol_kind(self, item: Item) -> str:
        if item.kind is Kind.HEADER:
            return "anim" if self.headers[item.start].is_anim else "hit"
        return item.kind.label

    def find_items(self, regions: dict[int, Region]) -> list[Item]:
        regions = self.merge_overlaps(regions)
        self.complete_lights(regions)
        self.split_at_symbols(regions)
        self.fill_gaps(regions)
        self.join_unaligned(regions)
        self.identify_words(regions)

        items = []
        for start, (end, kind) in sorted(regions.items()):
            data = self.data.read(start, end)
            if not kinds.fits(kind, start, data):
                kind = Kind.WORDS if kinds.fits(Kind.WORDS, start, data) else Kind.BYTES
            name = self.symbols[start].name if start in self.symbols else self.default_name(start, kind)
            items.append(Item(start, end, kind, name))
        return items

    @staticmethod
    def merge_overlaps(regions: dict[int, Region]) -> dict[int, Region]:
        merged: dict[int, Region] = {}
        last = None
        for start, region in sorted(regions.items()):
            if last is not None and start < merged[last].end:
                previous = merged[last]
                is_same_array = region.kind is Kind.LIGHTS or (start - last) % region.kind.size == 0
                if region.kind is previous.kind and is_same_array:
                    merged[last] = Region(max(region.end, previous.end), region.kind)
                    continue
                merged[last] = Region(start, previous.kind)
            merged[start] = region
            last = start
        return merged

    def complete_lights(self, regions: dict[int, Region]) -> None:
        for start, next_start in pairwise([*sorted(regions), self.data.end]):
            end = start + Kind.LIGHTS.size
            if regions[start].kind is not Kind.LIGHTS or end > next_start:
                continue
            if kinds.fits(Kind.LIGHTS, start, self.data.read(start, end)):
                regions[start] = Region(end, Kind.LIGHTS)

    def split_at_symbols(self, regions: dict[int, Region]) -> None:
        for addr in sorted(self.symbols):
            if addr not in self.data or addr in regions:
                continue
            for start, (end, kind) in list(regions.items()):
                if start < addr < end:
                    regions[start] = Region(addr, kind)
                    regions[addr] = Region(end, kind)

    def fill_gaps(self, regions: dict[int, Region]) -> None:
        symbols = {addr for addr in self.symbols if addr in self.data}
        ends = {region.end for region in regions.values() if region.end < self.data.end}
        starts = sorted({self.data.start, *regions, *ends, *symbols})
        for start, end in pairwise([*starts, self.data.end]):
            if start in regions:
                continue
            kind = SYMBOL_KINDS.get(self.symbols[start].kind) if start in symbols else None
            if kind is None:
                regions[start] = Region(end, Kind.WORDS)
                continue
            array_end = end - (end - start) % kind.size
            if array_end == start or any(self.data.read(array_end, end)):
                array_end = end
            regions[start] = Region(array_end, kind)
            if end - array_end >= WORD_SIZE:
                regions[align_up(array_end, WORD_SIZE)] = Region(end, Kind.WORDS)

    @staticmethod
    def join_unaligned(regions: dict[int, Region]) -> None:
        for start in sorted(regions, reverse=True):
            if start % WORD_SIZE:
                previous = max(other for other in regions if other < start)
                regions[previous] = Region(regions.pop(start).end, Kind.BYTES)

    def identify_words(self, regions: dict[int, Region]) -> None:
        for start, (end, kind) in list(regions.items()):
            if kind is Kind.WORDS:
                regions.update(self.identify(start, end))

    def identify(self, start: int, end: int) -> Iterator[tuple[int, Region]]:
        addr = start
        while addr < end:
            unit_start = min(align_up(addr, UNIT_ALIGN), end)
            if addr < unit_start and not any(self.data.read(addr, unit_start)):
                yield addr, Region(unit_start, Kind.PADDING)
                addr = unit_start
                continue
            data = self.data.read(addr, end)
            planes_size = kinds.collision_planes_size(data)
            tree = kinds.parse_collision_tree(data[planes_size:]) if planes_size else None
            if tree is None:
                yield addr, Region(end, self.guess_kind(addr, data))
                return
            tree_start = addr + planes_size
            tree_end = tree_start + tree.size
            yield addr, Region(tree_start, Kind.PLANES)
            yield tree_start, Region(tree_end, Kind.TREE)
            addr = align_up(tree_end, WORD_SIZE)

    @staticmethod
    def guess_kind(addr: int, data: bytes) -> Kind:
        if kinds.fits(Kind.LIGHTS, addr, data):
            return Kind.LIGHTS
        if data == END_DL and addr % Kind.DISPLAY_LIST.align == 0:
            return Kind.DISPLAY_LIST
        return Kind.WORDS

    def default_name(self, addr: int, kind: Kind) -> str:
        label = kind.label
        if kind is Kind.HEADER:
            label = "anim" if self.headers[addr].is_anim else "hit"
        return f"g_{self.wave}_{label}_{addr & 0xFFFFFF:X}"

    def find_units(self, items: list[Item]) -> list[Unit]:
        groups: list[list[Item]] = []
        previous = Kind.PADDING
        for item in items:
            if self.starts_unit(previous, item):
                groups.append([])
            if item.kind is not Kind.PADDING:
                groups[-1].append(item)
            previous = item.kind

        units: dict[str, Unit] = {}
        for group in filter(None, groups):
            name = self.unit_name(group)
            if name in units:
                name += f"_{group[0].start & 0xFFFFFF:X}"
            units[name] = Unit(name, self.drop_padding(group))
        return list(units.values())

    @staticmethod
    def starts_unit(previous: Kind, item: Item) -> bool:
        if previous is Kind.PADDING:
            return True
        if item.start % UNIT_ALIGN or item.kind is previous:
            return False
        is_first = item.kind in (Kind.KEYS, Kind.VERTICES, Kind.PLANES)
        return is_first or previous in (Kind.HEADER, Kind.TREE)

    def unit_name(self, items: list[Item]) -> str:
        for item in items:
            has_symbol = item.start in self.symbols
            name = item.name.removeprefix(f"g_{self.wave}_").removeprefix("g_")
            if item.kind is Kind.HEADER or (item.kind is Kind.DISPLAY_LIST and has_symbol):
                return "model" if name == "dl" else name.removesuffix("_dl")
            if item.kind is Kind.PLANES and has_symbol:
                return f"{name.removesuffix('planes')}collision"
        prefix = "collision" if items[0].kind is Kind.PLANES else "model"
        return f"{prefix}_{items[0].start & 0xFFFFFF:X}"

    def drop_padding(self, items: list[Item]) -> list[Item]:
        aligns = [*(item.kind.align for item in items[1:]), UNIT_ALIGN]
        return [
            item
            for item, next_align in zip(items, aligns, strict=True)
            if item.start in self.symbols
            or item.size != -item.start % next_align
            or any(self.data.read(item.start, item.end))
        ]
