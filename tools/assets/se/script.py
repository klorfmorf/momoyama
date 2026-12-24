import re
from dataclasses import dataclass, field
from pathlib import Path

from tools.assets.errors import AssetError, SourceError, located
from tools.assets.paths import DATA
from tools.assets.sound.banks import Bank, SoundList
from tools.assets.text import look_up, parse_number, source_lines
from tools.assets.track.encode import Tracks

FOLDER = DATA / "se"
FILE = re.compile(r"se_tbl_([1-3])")
TABLE_SIZE = 0x100

PRIORITIES = range(0x20)
VOICES = range(1, 0x10)
VOICE_COUNT = 16

TRACK_COUNT_SHIFT = 5
MAX_TRACKS = 8
PER_PLACE = 0x80
VOICE_SHIFT = 4

UNUSED = "unused"
SOUND = re.compile(r"\[sound ([^\]]+)\](.*)")
NUMBERS = re.compile(r"(0x[0-9A-Fa-f]{3})(?:-(0x[0-9A-Fa-f]{3}))?")


@dataclass
class Sound:
    line: int
    numbers: tuple[int, ...]
    bank: Bank
    priority: int = 0
    voice: int = 0
    is_per_place: bool = False
    tracks_of: int | None = None
    tracks: list[bytes] = field(default_factory=list)


def table_number(name: str) -> int:
    match = FILE.fullmatch(name)
    if match is None:
        raise AssetError(f"{name}: the sound effects are in se_tbl_1, se_tbl_2 and se_tbl_3")
    return int(match[1])


def has_track_lists(table: int) -> bool:
    return table == 1


def parse(path: Path, config: SoundList) -> list[Sound]:
    table = table_number(path.stem)
    sounds: list[Sound] = []
    tracks: Tracks | None = None
    line = 1
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                if match := SOUND.fullmatch(text):
                    if tracks:
                        sounds[-1].tracks = tracks.finish()
                    sound = parse_sound(line, match[1].split(), match[2].split(), table, config)
                    sounds.append(sound)
                    tracks = Tracks(config, sound.bank)
                elif tracks is None:
                    raise SourceError("a sound has to start first, like [sound 0x200] priority 10 bank effects")
                else:
                    tracks.add(text)
        with located(line=line):
            if tracks is None:
                raise SourceError("there is no sound")
            sounds[-1].tracks = tracks.finish()
        for sound in sounds:
            with located(line=sound.line):
                check_tracks(sound, table)
        check_numbers(sounds, table)
    return sounds


def parse_sound(line: int, numbers: list[str], options: list[str], table: int, config: SoundList) -> Sound:
    is_unused = numbers == [UNUSED]
    known = ("bank",) if is_unused else option_names(table)
    values: dict[str, str] = {}
    words = iter(options)
    for word in words:
        if word in values:
            raise SourceError(f"{word} is there twice")
        if word not in known:
            raise SourceError(f"{word!r} is unknown here")
        values[word] = "" if word == "per_place" else next(words, "")
    if missing := ({"bank"} if is_unused else {"priority", "bank"}) - values.keys():
        raise SourceError(f"the sound has no {' and no '.join(sorted(missing))}")

    sound = Sound(line, (), look_up(values["bank"], config.banks, "bank"))
    if is_unused:
        return sound
    sound.numbers = tuple(number for text in numbers for number in parse_numbers(text, table))
    sound.priority = parse_number(values["priority"], PRIORITIES)
    if "voice" in values:
        sound.voice = parse_number(values["voice"], VOICES)
    if "tracks_of" in values:
        sound.tracks_of = parse_numbers(values["tracks_of"], table)[0]
    sound.is_per_place = "per_place" in values
    return sound


def option_names(table: int) -> tuple[str, ...]:
    names = ("priority", "bank", "voice", "tracks_of")
    return names if has_track_lists(table) else (*names, "per_place")


def parse_numbers(text: str, table: int) -> list[int]:
    match = NUMBERS.fullmatch(text)
    if match is None:
        raise SourceError(f"{text!r} is no number of a sound, like 0x{table}00 or 0x{table}10-0x{table}1F")
    first = int(match[1], 16)
    last = int(match[2] or match[1], 16)
    if first // TABLE_SIZE != table or last // TABLE_SIZE != table or last < first:
        raise SourceError(f"{text}: the numbers of this file are 0x{table}00 to 0x{table}FF")
    return list(range(first, last + 1))


def check_tracks(sound: Sound, table: int) -> None:
    count = len(sound.tracks)
    if sound.tracks_of is not None:
        if count:
            raise SourceError("the sound cannot have tracks of its own")
    elif not has_track_lists(table):
        if count != 1:
            raise SourceError(f"the sound has {count} tracks, but the sounds of this file have one")
    elif not 2 <= count <= MAX_TRACKS:
        raise SourceError(f"the sound has {count} tracks, but the sounds of this file have 2 to {MAX_TRACKS}")
    check_voices(sound, count)


def check_voices(sound: Sound, count: int) -> None:
    if sound.voice + count > VOICE_COUNT:
        raise SourceError(f"there are only {VOICE_COUNT} voices, and the {count} tracks start at {sound.voice}")


def check_numbers(sounds: list[Sound], table: int) -> None:
    owners: dict[int, Sound] = {}
    for sound in sounds:
        with located(line=sound.line):
            for number in sound.numbers:
                if number in owners:
                    raise SourceError(f"0x{number:X} is there already, in line {owners[number].line}")
                owners[number] = sound
    for sound in sounds:
        if sound.tracks_of is None:
            continue
        with located(line=sound.line):
            owner = owners.get(sound.tracks_of)
            if owner is None or not owner.tracks:
                raise SourceError(f"0x{sound.tracks_of:X} has no tracks")
            if owner.bank is not sound.bank:
                raise SourceError(f"0x{sound.tracks_of:X} has the bank {owner.bank.name}, so this needs it too")
            check_voices(sound, len(owner.tracks))

    first = table * TABLE_SIZE
    end = first + TABLE_SIZE if table == 2 else max(owners, default=first) + 1
    if missing := [number for number in range(first, end) if number not in owners]:
        raise SourceError(
            f"there is no sound 0x{missing[0]:X}. Every number up to 0x{end - 1:X} needs one: "
            "add it to the numbers of another sound if nothing plays it"
        )


def row_count(sounds: list[Sound]) -> int:
    return sum(len(sound.numbers) for sound in sounds)
