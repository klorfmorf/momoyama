import struct
from pathlib import Path
from typing import NamedTuple

from tools.assets.errors import SourceError, located
from tools.assets.sound.banks import Bank, SoundList
from tools.assets.text import look_up, parse_number, source_lines
from tools.assets.track.encode import Tracks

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
            if word != BANK:
                example = next(iter(self.sounds.banks))
                raise SourceError(f"the bank that the tracks start with has to be first, like {BANK} {example}")
            self.tracks = Tracks(self.sounds, look_up(value.strip(), self.sounds.banks, "bank"), can_be_unused=True)
        elif word == GROUP and not self.tracks.encoders:
            if self.group:
                raise SourceError("there is another group")
            self.group = parse_number(value.strip(), GROUPS)
        else:
            self.tracks.add(text)

    def finish(self) -> Bgm:
        if self.tracks is None or not self.tracks.encoders:
            raise SourceError("there is no track")
        data = join_tracks(self.tracks.finish())
        if self.tracks.played not in range(1, MAX_TRACKS + 1):
            raise SourceError(f"{self.tracks.played} tracks play, but it can only be 1 to {MAX_TRACKS}")
        return Bgm(self.tracks.bank, self.group, self.tracks.played, data)


def join_tracks(tracks: list[bytes]) -> bytes:
    starts = []
    size = 2 * len(tracks)
    for track in tracks:
        starts.append(size)
        size += len(track)
    if starts[-1] > MAX_START:
        raise SourceError("the music is too long")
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
