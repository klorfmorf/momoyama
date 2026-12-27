"""
Parse a sound effect script (data/<version>/se/se_tbl_<1-3>.txt), containing a table's sounds in any
order:

    [sound 0x101] priority 10 bank effects              sound number used by the code, and options
    [track 0]                                           described in tools/shared/track/script.py
    C4 24 90% 100
    end

    [sound 0x102 0x110-0x113] priority 5 bank effects tracks_of 0x101     reuses the tracks of 0x101
    [sound unused] bank effects                                           tracks without a number

Sounds in se_tbl_1 have multiple tracks, while sounds in the other tables have exactly one.
"""

import re
from dataclasses import dataclass, field
from pathlib import Path

from tools.shared.errors import AssetError, SourceError, located
from tools.shared.paths import DATA
from tools.shared.sound.banks import Bank, SoundList
from tools.shared.text import look_up, parse_number, plural, source_lines
from tools.shared.track.encode import Tracks

FOLDER = DATA / "se"
FILE = re.compile(r"se_tbl_([1-3])")
TABLE_SIZE = 0x100

PRIORITIES = range(32)
VOICES = range(1, 16)
VOICE_COUNT = 16
MAX_TRACKS = 8

# First byte of a table row. The low bits contain the priority, and the high bits contain either the
# track count minus one (se_tbl_1) or a flag (other tables)
PRIORITY_MASK = 0x1F
TRACK_COUNT_SHIFT = 5
PER_PLACE = 0x80
# Second byte. The low bits contain the bank, and the high bits contain the voice
VOICE_SHIFT = 4

UNUSED = "unused"
SOUND = re.compile(r"\[sound ([^\]]+)\](.*)")
NUMBERS = re.compile(r"(0x[0-9A-Fa-f]{3})(?:-(0x[0-9A-Fa-f]{3}))?")


@dataclass
class SoundEffect:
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
        raise AssetError(
            f"{name}: not a sound effect table (expected se_tbl_1, se_tbl_2 or se_tbl_3)"
        )
    return int(match[1])


def has_track_lists(table: int) -> bool:
    return table == 1


def parse(path: Path, config: SoundList) -> list[SoundEffect]:
    table = table_number(path.stem)
    sounds: list[SoundEffect] = []
    tracks: Tracks | None = None
    line = 1
    with located(path=path):
        for line, text in source_lines(path):
            with located(line=line):
                if match := SOUND.fullmatch(text):
                    if tracks:
                        sounds[-1].tracks = tracks.finish()
                    numbers, options = match.groups()
                    sound = parse_sound(line, numbers.split(), options.split(), table, config)
                    sounds.append(sound)
                    tracks = Tracks(config, sound.bank)
                elif tracks is None:
                    raise SourceError(
                        "expected the start of a sound, "
                        "such as [sound 0x200] priority 10 bank effects"
                    )
                else:
                    tracks.add(text)

        with located(line=line):
            if tracks is None:
                raise SourceError("the file contains no sounds")
            sounds[-1].tracks = tracks.finish()

        for sound in sounds:
            with located(line=sound.line):
                check_tracks(sound, table)
        check_numbers(sounds, table)
    return sounds


def parse_sound(
    line: int, numbers: list[str], options: list[str], table: int, config: SoundList
) -> SoundEffect:
    if numbers == [UNUSED]:
        values = parse_options(options, known=("bank",), needed=("bank",))
        return SoundEffect(line, (), look_up(values["bank"], config.banks, "bank"))

    values = parse_options(options, known=option_names(table), needed=("bank", "priority"))
    sound = SoundEffect(line, (), look_up(values["bank"], config.banks, "bank"))
    sound.numbers = tuple(number for text in numbers for number in parse_numbers(text, table))
    sound.priority = parse_number(values["priority"], PRIORITIES)
    if "voice" in values:
        sound.voice = parse_number(values["voice"], VOICES)
    if "tracks_of" in values:
        sound.tracks_of = parse_numbers(values["tracks_of"], table)[0]
    sound.is_per_place = "per_place" in values
    return sound


def parse_options(
    options: list[str], *, known: tuple[str, ...], needed: tuple[str, ...]
) -> dict[str, str]:
    """Parse name and value pairs. Only per_place has no value."""
    values: dict[str, str] = {}
    words = iter(options)
    for word in words:
        if word in values:
            raise SourceError(f"duplicate option {word}")
        if word not in known:
            raise SourceError(f"unknown option {word!r}")
        values[word] = "" if word == "per_place" else next(words, "")

    if missing := [name for name in needed if name not in values]:
        raise SourceError(f"missing option: {', '.join(missing)}")
    return values


def option_names(table: int) -> tuple[str, ...]:
    names = ("priority", "bank", "voice", "tracks_of")
    return names if has_track_lists(table) else (*names, "per_place")


def parse_numbers(text: str, table: int) -> list[int]:
    match = NUMBERS.fullmatch(text)
    if match is None:
        examples = f"0x{table}00 or 0x{table}10-0x{table}1F"
        raise SourceError(f"invalid sound number {text!r} (expected a format such as {examples})")
    first = int(match[1], 16)
    last = int(match[2] or match[1], 16)
    if first // TABLE_SIZE != table or last // TABLE_SIZE != table or last < first:
        raise SourceError(
            f"{text}: sound numbers in this file must be from 0x{table}00 to 0x{table}FF"
        )
    return list(range(first, last + 1))


def check_tracks(sound: SoundEffect, table: int) -> None:
    count = len(sound.tracks)
    if sound.tracks_of is not None:
        if count:
            raise SourceError("a sound with tracks_of cannot have its own tracks")
    elif not has_track_lists(table):
        if count != 1:
            raise SourceError(
                f"the sound has {plural(count, 'track')} (this file requires exactly 1)"
            )
    elif not 2 <= count <= MAX_TRACKS:
        raise SourceError(
            f"the sound has {plural(count, 'track')} (this file requires 2 to {MAX_TRACKS})"
        )
    check_voices(sound, count)


def check_voices(sound: SoundEffect, count: int) -> None:
    if sound.voice + count > VOICE_COUNT:
        raise SourceError(
            f"{plural(count, 'track')} starting at voice {sound.voice} "
            f"exceed the {VOICE_COUNT} voices of the driver"
        )


def check_numbers(sounds: list[SoundEffect], table: int) -> None:
    owners: dict[int, SoundEffect] = {}
    for sound in sounds:
        with located(line=sound.line):
            for number in sound.numbers:
                if number in owners:
                    raise SourceError(f"0x{number:X} is already used in line {owners[number].line}")
                owners[number] = sound

    for sound in sounds:
        if sound.tracks_of is not None:
            with located(line=sound.line):
                check_owner(sound, owners.get(sound.tracks_of))

    first = table * TABLE_SIZE
    end = max(owners, default=first) + 1
    if table == 2:
        # SeSet (src/sys/sd_main.c) only validates numbers against the end of table 3, so every
        # number from 0x200 to 0x2FF requires a row
        end = first + TABLE_SIZE
    if missing := [number for number in range(first, end) if number not in owners]:
        raise SourceError(
            f"sound 0x{missing[0]:X} is not defined, but every number up to 0x{end - 1:X} must be. "
            "If it is unused, add its number to another sound"
        )


def check_owner(sound: SoundEffect, owner: SoundEffect | None) -> None:
    if owner is None or not owner.tracks:
        raise SourceError(f"0x{sound.tracks_of:X} has no tracks of its own")
    if owner.bank is not sound.bank:
        raise SourceError(
            f"0x{sound.tracks_of:X} uses bank {owner.bank.name} (the banks must match)"
        )
    check_voices(sound, len(owner.tracks))


def row_count(sounds: list[SoundEffect]) -> int:
    return sum(len(sound.numbers) for sound in sounds)
