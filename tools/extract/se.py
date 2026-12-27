"""
Decompile a sound effect table to a script. The format is described in tools/shared/se/script.py.

The game data contains the tracks, followed by one row per sound number. Each row of se_tbl_1
points to a track list, which follows its tracks. Rows of the other tables point directly to a
single track.
config/<version>/sound_effects.txt lists the rows and the unused tracks.
"""

import struct
from typing import NamedTuple

from tools.extract.symbol_files import symbol_data, symbol_of, symbols_of
from tools.extract.track import Decoder
from tools.shared.se.script import (
    PER_PLACE,
    PRIORITY_MASK,
    TABLE_SIZE,
    TRACK_COUNT_SHIFT,
    UNUSED,
    VOICE_SHIFT,
    has_track_lists,
    table_number,
)
from tools.shared.sound.banks import SoundList
from tools.shared.track.encode import track_line

ROW = struct.Struct(">BBHI")
POINTER_SIZE = 4
UNUSED_BANK = 1  # Placeholder, since only rows store the bank and unused tracks have no row

# Track offsets of each sound, by the address stored in its row
type TrackLists = dict[int, list[int]]


class Row(NamedTuple):
    flags: int
    voice_bank: int
    padding: int
    address: int

    @property
    def bank(self) -> int:
        return self.voice_bank & 0xF

    @property
    def track_count(self) -> int:
        """The number of tracks in the track list (se_tbl_1 only)."""
        return (self.flags >> TRACK_COUNT_SHIFT) + 1


def extract_sounds(name: str, data: bytes, address: int, sounds: SoundList) -> list[str]:
    table = table_number(name)
    table_symbol = symbol_of("sound_effects", name, "table")
    row_data = symbol_data(table_symbol, data, address)
    rows = [Row(*values) for values in ROW.iter_unpack(row_data)]
    track_counts = {row.address: row.track_count for row in rows}
    for symbol in symbols_of("sound_effects", name):
        if symbol.kind == UNUSED:
            track_counts[symbol.address] = symbol.size // POINTER_SIZE

    track_lists: TrackLists = {}
    for target, track_count in sorted(track_counts.items()):
        if has_track_lists(table):
            pointers = struct.unpack_from(f">{track_count}I", data, target - address)
            track_lists[target] = [pointer - address for pointer in pointers]
        else:
            track_lists[target] = [target - address]

    # Multiple sound numbers can share the same tracks, even if their rows have different options
    users: dict[int, dict[Row, list[int]]] = {target: {} for target in track_lists}
    for number, row in enumerate(rows, start=table * TABLE_SIZE):
        users[row.address].setdefault(row, []).append(number)

    lines = []
    for target, starts in track_lists.items():
        numbers_by_row = users[target]
        titles = [
            f"[sound {numbers_text(numbers)}] {options(row, table, sounds)}"
            for row, numbers in numbers_by_row.items()
        ]
        if titles:
            bank = next(iter(numbers_by_row)).bank
        else:
            bank = UNUSED_BANK
            titles = [f"[sound {UNUSED}] bank {sounds.bank_name(bank)}"]

        # The first row contains the tracks, and the other rows refer to its first number
        title, *other_titles = titles
        lines += ["", title]
        for index, start in enumerate(starts):
            track = Decoder(data, start, bank=bank, sounds=sounds)
            lines += [track_line(index), *track.lines()]
        for other_title in other_titles:
            owner = next(iter(numbers_by_row.values()))[0]
            lines += ["", f"{other_title} tracks_of 0x{owner:X}"]
    return lines[1:]


def options(row: Row, table: int, sounds: SoundList) -> str:
    words = [f"priority {row.flags & PRIORITY_MASK} bank {sounds.bank_name(row.bank)}"]
    if voice := row.voice_bank >> VOICE_SHIFT:
        words.append(f"voice {voice}")
    if not has_track_lists(table) and row.flags & PER_PLACE:
        words.append("per_place")
    return " ".join(words)


def numbers_text(numbers: list[int]) -> str:
    """Format sorted numbers, combining runs into ranges (0x201 0x203-0x2FF)."""
    runs: list[list[int]] = []
    for number in numbers:
        if runs and number == runs[-1][-1] + 1:
            runs[-1].append(number)
        else:
            runs.append([number])

    words = []
    for run in runs:
        if len(run) > 2:
            words.append(f"0x{run[0]:X}-0x{run[-1]:X}")
        else:
            words += [f"0x{number:X}" for number in run]
    return " ".join(words)
