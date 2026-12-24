import struct
from collections.abc import Mapping
from typing import NamedTuple

from tools.assets.errors import AssetError
from tools.assets.symbol_files import Symbol
from tools.assets.wave import gfx
from tools.assets.wave.kinds import COMMAND_SIZE, Kind, joint_tracks, track_offset

G_MOVEMEM = 0x03
G_VTX = 0x04
PIPE_SYNC = bytes.fromhex("E7000000 00000000")
END_DL = bytes.fromhex("B8000000 00000000")

EMPTY_ANIM = 0x80000000
LOCAL = 0x80000000
NO_MODEL = 0x0FFFFF00
DISPLAY_LIST_ALIGN = 8
HEADER_ALIGN = 4

SOUND_TRACKS = 1
HIT_TRACKS = 4

HEADER_SYMBOLS = {"anim", "hit", "se"}


class WaveData:
    def __init__(self, start: int, data: bytes) -> None:
        self.start = start
        self.end = start + len(data)
        self.data = data

    def __contains__(self, addr: int) -> bool:
        return self.start <= addr < self.end

    def read(self, start: int, end: int) -> bytes:
        return self.data[start - self.start : end - self.start]

    def read_words(self, addr: int, count: int) -> tuple[int, ...]:
        return struct.unpack_from(f">{count}I", self.data, addr - self.start)


class Region(NamedTuple):
    end: int
    kind: Kind


class Header(NamedTuple):
    is_anim: bool
    is_local: bool
    keys: int
    items: int
    roots: tuple[int, ...]


class WaveScan:
    def __init__(self, data: WaveData, symbols: Mapping[int, Symbol]) -> None:
        self.data = data
        self.symbols = symbols
        self.regions: dict[int, Region] = {}
        self.headers: dict[int, Header] = {}
        self.joints: dict[int, int] = {}

        self.find_display_lists()
        self.find_display_list_data()
        self.find_headers()
        self.check_symbols()

    def add_region(self, start: int, end: int, kind: Kind) -> None:
        if start in self.regions:
            end = max(end, self.regions[start].end)
        self.regions[start] = Region(end, kind)

    def find_display_lists(self) -> None:
        valid = gfx.valid_commands(self.data.data)
        start = self.data.start
        for addr in range(self.data.start, self.data.end - COMMAND_SIZE + 1, COMMAND_SIZE):
            next_addr = addr + COMMAND_SIZE
            if addr - self.data.start not in valid:
                start = next_addr
            elif self.is_end(addr):
                while start < addr and not self.can_start_display_list(start):
                    start += COMMAND_SIZE
                if start < addr or self.has_symbol(addr, "dl"):
                    self.add_region(start, next_addr, Kind.DISPLAY_LIST)
                start = next_addr

    def is_end(self, addr: int) -> bool:
        return self.data.read(addr, addr + COMMAND_SIZE) == END_DL

    def has_symbol(self, addr: int, kind: str) -> bool:
        return addr in self.symbols and self.symbols[addr].kind == kind

    def can_start_display_list(self, addr: int) -> bool:
        w0, w1 = self.data.read_words(addr, 2)
        is_vtx = w0 >> 24 == G_VTX and w1 in self.data and w1 % Kind.VERTICES.align == 0
        return is_vtx or self.data.read(addr, addr + COMMAND_SIZE) == PIPE_SYNC

    def find_display_list_data(self) -> None:
        for start, region in list(self.regions.items()):
            for addr in range(start, region.end, COMMAND_SIZE):
                w0, w1 = self.data.read_words(addr, 2)
                if w1 not in self.data:
                    continue
                op = w0 >> 24
                if op == G_VTX:
                    count = w0 >> 10 & 0x3F
                    self.add_region(w1, w1 + count * Kind.VERTICES.size, Kind.VERTICES)
                elif op == G_MOVEMEM:
                    self.add_region(w1, w1 + (w0 & 0xFFFF), Kind.LIGHTS)

    def find_headers(self) -> None:
        known = [(start, region.end) for start, region in self.regions.items()]
        for addr in range(self.data.start, self.data.end, 4):
            header = self.read_header(addr)
            if header is None or any(start <= addr < end for start, end in known):
                continue
            self.headers[addr] = header
            if header.keys:
                self.add_region(header.keys, header.items, Kind.KEYS)
            if header.is_anim:
                self.add_animation(addr, header)
            else:
                self.add_region(addr, addr + 12, Kind.HEADER)
                self.add_region(header.items, addr, Kind.HALVES)

    def read_header(self, addr: int) -> Header | None:
        if addr + 12 > self.data.end:
            return None
        word, keys, items = self.data.read_words(addr, 3)
        if word == EMPTY_ANIM and self.has_symbol(addr, "anim"):
            return Header(True, True, keys, addr, ())
        count = word >> 8 & 0x7FFF
        frames = word & 0xFF
        if word & 0x7F000000 or not count or not frames:
            return None
        if not self.data.start <= (keys or self.data.start) <= items < addr or items % 2 or keys == items:
            return None
        is_local = bool(word & LOCAL)
        is_anim = is_local or self.has_joints(addr, keys, count)
        if is_anim and addr + 8 + 4 * count > self.data.end:
            return None
        if not is_anim and not self.has_items(items, addr, count):
            return None
        roots = self.data.read_words(addr + 8, count) if is_anim else ()
        return Header(is_anim, is_local, keys, items, roots)

    def has_items(self, start: int, end: int, count: int) -> bool:
        size = Kind.HALVES.size
        return any(
            end - start == (used := count * tracks * size) + -used % HEADER_ALIGN
            and not any(self.data.read(start + used, end))
            for tracks in (SOUND_TRACKS, HIT_TRACKS)
        )

    def has_joints(self, addr: int, keys: int, count: int) -> bool:
        if (addr in self.symbols and self.symbols[addr].kind != "anim") or addr + 8 + 4 * count > self.data.end:
            return False
        keys_size = self.data.read_words(addr + 8, 1)[0] - keys if keys else 0
        roots = [root for root in self.data.read_words(addr + 8, count) if root]
        return bool(roots) and all(self.is_joint_tree(root, keys_size) for root in roots)

    def is_joint_tree(self, root: int, keys_size: int) -> bool:
        pending, seen, models = [root], set(), 0
        while pending:
            joint = pending.pop()
            if joint in seen:
                continue
            if joint not in self.data or joint + Kind.JOINTS.size > self.data.end or (joint - root) % Kind.JOINTS.size:
                return False
            seen.add(joint)
            model, *links = struct.unpack(">I2b", self.data.read(joint, joint + 6))
            if model in self.data and model % DISPLAY_LIST_ALIGN == 0:
                models += 1
            elif model not in (0, NO_MODEL):
                return False
            tracks = joint_tracks(self.data.read(joint, joint + Kind.JOINTS.size))
            if any(offset is not None and offset >= keys_size for offset in map(track_offset, tracks)):
                return False
            pending += [joint + link * Kind.JOINTS.size for link in links if link]
        return models > 0

    def add_animation(self, addr: int, header: Header) -> None:
        self.add_region(addr, addr + 8 + 4 * len(header.roots), Kind.HEADER)
        if not header.roots:
            return
        ranges = [self.joints_range(root) for root in header.roots]
        for start, end in ranges:
            self.add_region(start, end, Kind.JOINTS)
        first = min(start for start, _ in ranges)
        self.joints[addr] = first
        if (addr - first) % Kind.JOINTS.size == 0:
            self.add_region(first, addr, Kind.JOINTS)

    def joints_range(self, root: int) -> tuple[int, int]:
        pending, seen = [root], set()
        while pending:
            addr = pending.pop()
            if addr in seen:
                continue
            seen.add(addr)
            links = struct.unpack(">2b", self.data.read(addr + 4, addr + 6))
            pending += [addr + link * Kind.JOINTS.size for link in links if link]
        return min(seen), max(seen) + Kind.JOINTS.size

    def check_symbols(self) -> None:
        for addr, symbol in self.symbols.items():
            name, kind = symbol.name, symbol.kind
            region = self.regions.get(addr)
            if kind == "dl" and (region is None or region.kind is not Kind.DISPLAY_LIST):
                raise AssetError(f"{name}: no display list at 0x{addr:08X}")
            if kind in HEADER_SYMBOLS and addr in self.data and self.read_header(addr) is None:
                raise AssetError(f"{name}: no header at 0x{addr:08X}")
