from pathlib import Path

from tools.assets.command_line import compile_file
from tools.assets.generated import to_text
from tools.assets.se.script import (
    PER_PLACE,
    TRACK_COUNT_SHIFT,
    VOICE_SHIFT,
    Sound,
    has_track_lists,
    parse,
    row_count,
    table_number,
)
from tools.assets.sound.banks import SoundList, sound_list

BYTES_PER_LINE = 16


def track_lines(name: str, track: bytes) -> list[str]:
    lines = [track[start : start + BYTES_PER_LINE] for start in range(0, len(track), BYTES_PER_LINE)]
    return [
        f"static unsigned char {name}[{len(track)}] = {{",
        *(f"    {', '.join(f'0x{byte:02X}' for byte in line)}," for line in lines),
        "};",
    ]


def row(sound: Sound, track_count: int, address: str) -> str:
    first = sound.priority | (PER_PLACE if sound.is_per_place else 0) | (track_count - 1) << TRACK_COUNT_SHIFT
    return f"    {{ 0x{first:02X}, 0x{sound.voice << VOICE_SHIFT | sound.bank.number:02X}, {{ 0, 0 }}, {address} }},"


def compile_sounds(path: Path, config: SoundList) -> str:
    table = table_number(path.stem)
    sounds = parse(path, config)
    lines = ['#include "data/files/se_tbl.h"', ""]
    addresses: dict[int, str] = {}
    counts: dict[int, int] = {}
    for index, sound in enumerate(sounds):
        name = f"se_{sound.numbers[0]:03x}" if sound.numbers else f"unused_{index}"
        names = [f"{name}_track_{number}" for number in range(len(sound.tracks))]
        for track_name, track in zip(names, sound.tracks, strict=True):
            lines += [*track_lines(track_name, track), ""]
        if not names:
            continue
        if has_track_lists(table):
            lines += [f"static unsigned char *{name}_tracks[{len(names)}] = {{ {', '.join(names)} }};", ""]
        for number in sound.numbers:
            addresses[number] = f"(unsigned char *)&{name}_tracks" if has_track_lists(table) else names[0]
            counts[number] = len(names)

    rows = {}
    for sound in sounds:
        for number in sound.numbers:
            owner = number if sound.tracks_of is None else sound.tracks_of
            rows[number] = row(sound, counts[owner], addresses[owner])
    lines.append(f"SdData g_{path.stem}_sounds[{row_count(sounds)}] = {{")
    return to_text([*lines, *(rows[number] for number in sorted(rows)), "};"])


if __name__ == "__main__":
    compile_file("Compile a sound effect table (data/se/*.txt) to C.", lambda path: compile_sounds(path, sound_list()))
