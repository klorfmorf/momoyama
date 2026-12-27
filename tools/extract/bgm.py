"""Decompile the music to scripts. The format is described in tools/shared/bgm/script.py."""

import struct
from typing import NamedTuple

import lzkn64

from tools.extract.track import Decoder
from tools.shared.bgm.script import BANK, GROUP
from tools.shared.sound.banks import SoundList
from tools.shared.track.encode import track_line


class Entry(NamedTuple):
    """An entry in the game's BGM table."""

    played: int
    bank: int
    group: int


def extract_bgm(data: bytes, entry: Entry, sounds: SoundList) -> list[str]:
    compressed_size = int.from_bytes(data[:4], byteorder="big")
    bgm = bytes(lzkn64.decompress(data[:compressed_size]))
    return bgm_lines(bgm, entry, sounds)


def bgm_lines(bgm: bytes, entry: Entry, sounds: SoundList) -> list[str]:
    # The first track immediately follows the offset table, so its offset equals the table size
    table_size = int.from_bytes(bgm[:2], byteorder="big")
    starts = struct.unpack_from(f">{table_size // 2}H", bgm)

    lines = [f"{BANK} {sounds.bank_name(entry.bank)}"]
    if entry.group:
        lines.append(f"{GROUP} {entry.group}")

    for number, start in enumerate(starts):
        title = track_line(number, is_unused=number >= entry.played)
        track = Decoder(bgm, start, bank=entry.bank, sounds=sounds)
        lines += ["", title, *track.lines()]
    return lines
