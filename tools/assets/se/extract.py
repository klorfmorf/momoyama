import struct
from dataclasses import dataclass

from tools.assets.errors import AssetError
from tools.assets.se.script import (
    PER_PLACE,
    TABLE_SIZE,
    TRACK_COUNT_SHIFT,
    UNUSED,
    VOICE_SHIFT,
    has_track_lists,
    table_number,
)
from tools.assets.sound.original import Names, original_names
from tools.assets.track.decode import Decoder

ROW = struct.Struct(">BBHI")
PADDING = struct.Struct(">I")
ALIGN = 4
UNUSED_BANK = 1


@dataclass(frozen=True)
class Row:
    first: int
    voice_bank: int
    address: int

    @property
    def bank(self) -> int:
        return self.voice_bank & 0xF

    def options(self, table: int, names: Names) -> str:
        words = [f"priority {self.first & 0x1F} bank {names.bank(self.bank)}"]
        if voice := self.voice_bank >> VOICE_SHIFT:
            words.append(f"voice {voice}")
        if not has_track_lists(table) and self.first & PER_PLACE:
            words.append("per_place")
        return " ".join(words)


def extract_sounds(name: str, data: bytes, address: int, names: Names | None = None) -> list[str]:
    names = names or original_names()
    table = table_number(name)
    start, rows = read_table(data, address)
    blocks = find_tracks(data[:start], address, has_lists=has_track_lists(table))

    numbers: dict[int, dict[Row, list[int]]] = {}
    for number, row in enumerate(rows, start=table * TABLE_SIZE):
        numbers.setdefault(row.address, {}).setdefault(row, []).append(number)
    if unknown := numbers.keys() - blocks.keys():
        raise AssetError(f"{name}: no tracks at 0x{min(unknown):08X}")

    lines = []
    for block, starts in blocks.items():
        users = list(numbers.get(block, {}).items())
        bank = UNUSED_BANK
        if users:
            bank = users[0][0].bank
            row, own = users[0]
            counts = {(user.first >> TRACK_COUNT_SHIFT) + 1 for user, _ in users}
            if has_track_lists(table) and counts != {len(starts)}:
                raise AssetError(f"{name}: 0x{own[0]:X} has another number of tracks in the table")
            lines += ["", f"[sound {numbers_text(own)}] {row.options(table, names)}"]
        else:
            lines += ["", f"[sound {UNUSED}] bank {names.bank(bank)}"]
        for index, track in enumerate(starts):
            lines += [f"[track {index}]", *Decoder(data, track, bank=bank, names=names).lines()]
        for row, others in users[1:]:
            lines += ["", f"[sound {numbers_text(others)}] {row.options(table, names)} tracks_of 0x{users[0][1][0]:X}"]
    return lines[1:]


def read_table(data: bytes, address: int) -> tuple[int, list[Row]]:
    end = address + len(data)
    start = len(data)
    while start >= PADDING.size and PADDING.unpack_from(data, start - PADDING.size) == (0,):
        start -= PADDING.size
    rows = []
    while start >= ROW.size:
        first, voice_bank, padding, target = ROW.unpack_from(data, start - ROW.size)
        if padding or not address <= target < end:
            break
        rows.append(Row(first, voice_bank, target))
        start -= ROW.size
    return start, rows[::-1]


def find_tracks(data: bytes, address: int, *, has_lists: bool) -> dict[int, list[int]]:
    blocks: dict[int, list[int]] = {}
    waiting: dict[int, int] = {}
    position = 0
    while position < len(data):
        addresses = struct.pack(f">{len(waiting)}I", *waiting)
        if waiting and data.startswith(addresses, position):
            blocks[address + position] = list(waiting.values())
            waiting = {}
            position += len(addresses)
            continue
        if has_lists:
            waiting[address + position] = position
        else:
            blocks[address + position] = [position]
        decoder = Decoder(data, position, bank=UNUSED_BANK)
        for _ in decoder.lines():
            pass
        position = decoder.position + -decoder.position % ALIGN
    if waiting:
        raise AssetError("the last tracks are in no list")
    return blocks


def numbers_text(numbers: list[int]) -> str:
    runs: list[list[int]] = []
    for number in numbers:
        if runs and number == runs[-1][-1] + 1:
            runs[-1].append(number)
        else:
            runs.append([number])
    return " ".join(
        f"0x{run[0]:X}-0x{run[-1]:X}" if len(run) > 2 else " ".join(f"0x{number:X}" for number in run) for run in runs
    )
