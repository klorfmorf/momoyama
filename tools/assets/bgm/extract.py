import struct
from typing import NamedTuple

import lzkn64

from tools.assets.bgm.script import BANK, GROUP
from tools.assets.sound.original import Names, original_names
from tools.assets.track.decode import decode_track
from tools.assets.track.encode import track_line


class Entry(NamedTuple):
    played: int
    bank: int
    group: int


def extract_bgm(data: bytes, entry: Entry, names: Names | None = None) -> list[str]:
    size = int.from_bytes(data[:4], "big")
    return bgm_lines(bytes(lzkn64.decompress(data[:size])), entry, names or original_names())


def bgm_lines(bgm: bytes, entry: Entry, names: Names) -> list[str]:
    count = int.from_bytes(bgm[:2], "big") // 2
    starts = struct.unpack_from(f">{count}H", bgm)
    lines = [f"{BANK} {names.bank(entry.bank)}"]
    if entry.group:
        lines.append(f"{GROUP} {entry.group}")
    for number, (start, end) in enumerate(zip(starts, [*starts[1:], len(bgm)], strict=True)):
        title = track_line(number, is_unused=number >= entry.played)
        lines += ["", title, *decode_track(bgm[start:end], entry.bank, names)]
    return lines
