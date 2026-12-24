import struct
from collections import defaultdict
from functools import cache

from splat.util import symbols

from tools.assets.errors import AssetError
from tools.assets.scenario.names import struct_members
from tools.assets.scenario.script import PAK_HEADER, STRUCTS, VARIABLES
from tools.assets.scenario.script import WAVE_TABLE as WAVES

MESSAGES = "scripts"
MESSAGE_WAVES = "script_file_ids"

CODE_SEGMENTS = ("main", "enemy_obj")


class CodeSymbols:
    def __init__(self, rom_bytes: bytes) -> None:
        self.rom_bytes = rom_bytes
        self.tables = {
            symbol.name: symbol.vram_start
            for symbol in symbols.all_symbols
            if symbol.name in (MESSAGES, MESSAGE_WAVES, WAVES)
        }
        self.segments = {
            symbol.segment.name: symbol.segment
            for symbol in symbols.all_symbols
            if symbol.segment and symbol.segment.name in CODE_SEGMENTS
        }
        for name in CODE_SEGMENTS:
            if name not in self.segments:
                raise AssetError(f"there is no segment {name}")

        self.waves = self.read_table(WAVES, self.table_length(WAVES, MESSAGES), "I")
        count = self.table_length(MESSAGES, MESSAGE_WAVES)
        addresses = self.read_table(MESSAGES, count, "I")
        message_waves = self.read_table(MESSAGE_WAVES, count, "H")
        self.messages: defaultdict[tuple[int, int], list[int]] = defaultdict(list)
        for number, (addr, wave) in enumerate(zip(addresses, message_waves, strict=True)):
            if addr:
                self.messages[wave, addr].append(number)

    def table_length(self, name: str, next_name: str) -> int:
        return (self.tables[next_name] - self.tables[name]) // 4

    def read_table(self, name: str, count: int, element: str) -> tuple[int, ...]:
        rom = self.segments["main"].ram_to_rom(self.tables[name])
        assert rom is not None
        return struct.unpack_from(f">{count}{element}", self.rom_bytes, rom)

    def message_numbers(self, wave: int, addr: int) -> list[int]:
        return self.messages.get((wave, addr), [])

    @cache  # noqa: B019
    def name(self, addr: int) -> str:
        for segment in self.segments.values():
            if not segment.contains_vram(addr):
                continue
            candidates = (
                symbol
                for group in segment.seg_symbols.values()
                for symbol in group
                if symbol.vram_start == addr or (symbol.vram_start < addr and symbol.user_declared)
            )
            symbol = max(candidates, key=lambda symbol: (symbol.vram_start, symbol.user_declared), default=None)
            if symbol is None:
                continue
            offset = addr - symbol.vram_start
            if offset == 0:
                return symbol.name
            if symbol.type != "func":
                return f"{symbol.name} + 0x{offset:X}"
        raise AssetError(f"there is no symbol for 0x{addr:08X}")

    @cache  # noqa: B019
    def variable(self, addr: int) -> str:
        symbol, _, offset = self.name(addr).partition(" + ")
        for name, variable in VARIABLES.items():
            if variable == symbol and not offset:
                return name
        number = int(offset or "0", 16)
        if symbol == PAK_HEADER[1]:
            return f"{PAK_HEADER[0]}[{number}]"
        for prefix, owner in STRUCTS.items():
            if owner.variable == symbol and (member := struct_members(owner).get(number)):
                return prefix + member
        raise AssetError(f"there is no name for {self.name(addr)}")

    def wave_at(self, addr: int) -> int:
        index, rest = divmod(addr - self.tables[WAVES], 4)
        if rest or not 0 <= index < len(self.waves):
            raise AssetError(f"0x{addr:08X} is not an entry of {WAVES}")
        return self.waves[index]


@cache
def load_code_symbols(rom_bytes: bytes) -> CodeSymbols:
    return CodeSymbols(rom_bytes)
