"""Locate the sound banks and music in the ROM using the tables in the game code."""

import struct
from collections.abc import Iterator

from tools.extract.bgm import Entry

BANK_COUNT = 8

FIRST_BGM = 0x10
BGM_COUNT = 95
# The entries follow two tables (BGM counts of the 8 groups, and 5 rows of 4 BGM numbers)
GROUP_TABLES_SIZE = 8 + 5 * 4
ENTRY = struct.Struct(">3Bx")  # Number of played tracks, bank, group


def banks(rom: bytes, tables: int) -> Iterator[tuple[bytes, bytes]]:
    """
    Yield each bank's .ctl data, along with the ROM data from the start of its .tbl onward.

    The ROM contains three consecutive tables (.ctl start, .ctl end, and .tbl start offsets).
    """
    table = struct.Struct(f">{BANK_COUNT}I")
    ctl_starts, ctl_ends, tbl_starts = table.iter_unpack(rom[tables : tables + 3 * table.size])
    for ctl_start, ctl_end, tbl_start in zip(ctl_starts, ctl_ends, tbl_starts, strict=True):
        yield rom[ctl_start:ctl_end], rom[tbl_start:]


def music(rom: bytes, starts: int, groups: int) -> Iterator[tuple[str, Entry, bytes]]:
    """Yield each BGM's name and table entry, along with the ROM data from its start onward."""
    entries = groups + GROUP_TABLES_SIZE
    for index in range(BGM_COUNT):
        (start,) = struct.unpack_from(">I", rom, starts + 4 * index)
        entry = Entry(*ENTRY.unpack_from(rom, entries + ENTRY.size * index))
        yield f"bgm_{FIRST_BGM + index:x}", entry, rom[start:]
