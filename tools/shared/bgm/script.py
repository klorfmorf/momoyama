"""
Parse a music script, data/<version>/bgm/bgm_<number>.txt:

    bank effects          initial instrument bank of all tracks
        group 2               only for BGMs loaded as a group (see tools/compile/bgm_tables.py)

        [track 0]             track contents are described in tools/shared/track/script.py
    C4 24 90% 100
    end

    [track 1 unused]      trailing tracks may be unused
    end

The compiled data consists of a table of track offsets, followed by the tracks.
"""

import struct
from pathlib import Path
from typing import NamedTuple

from tools.shared.errors import SourceError, located
from tools.shared.sound.banks import Bank, SoundList
from tools.shared.text import look_up, parse_number, source_lines
from tools.shared.track.encode import Tracks

BANK, GROUP = "bank", "group"
NO_GROUP = 0
GROUPS = range(1, 9)
MAX_TRACKS = 16
MAX_START = 0xFFFF


class Bgm(NamedTuple):
    bank: Bank
    group: int
    played: int
    data: bytes


class Parser:
    def __init__(self, sounds: SoundList) -> None:
        self.sounds = sounds
        self.group = NO_GROUP
        self.tracks: Tracks | None = None

    def add(self, text: str) -> None:
        word, _, value = text.partition(" ")
        if self.tracks is None:
            self.start(word, value.strip())
        elif word == GROUP and not self.tracks.encoders:
            if self.group != NO_GROUP:
                raise SourceError("the group is already set")
            self.group = parse_number(value.strip(), GROUPS)
        else:
            self.tracks.add(text)

    def start(self, word: str, bank: str) -> None:
        if word != BANK:
            example = next(iter(self.sounds.banks))
            raise SourceError(
                f"the script must start with the initial bank, such as {BANK} {example}"
            )
        initial_bank = look_up(bank, self.sounds.banks, "bank")
        self.tracks = Tracks(self.sounds, initial_bank, can_be_unused=True)

    def finish(self) -> Bgm:
        if self.tracks is None or not self.tracks.encoders:
            raise SourceError("the script contains no tracks")
        data = join_tracks(self.tracks.finish())
        played = self.tracks.played
        if played not in range(1, MAX_TRACKS + 1):
            raise SourceError(
                f"the BGM plays {played} tracks (the driver supports 1 to {MAX_TRACKS})"
            )
        return Bgm(self.tracks.bank, self.group, played, data)


def join_tracks(tracks: list[bytes]) -> bytes:
    starts = []
    size = 2 * len(tracks)
    for track in tracks:
        starts.append(size)
        size += len(track)
    if starts[-1] > MAX_START:
        raise SourceError("the BGM is too long (track offsets are limited to 16 bits)")
    return struct.pack(f">{len(tracks)}H", *starts) + b"".join(tracks)


def parse(path: Path, sounds: SoundList) -> Bgm:
    parser = Parser(sounds)
    line = 1
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                parser.add(text)
        with located(line=line):
            return parser.finish()
