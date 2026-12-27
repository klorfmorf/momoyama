"""
Compile a sound effect table to C:

    static unsigned char se_101_track_0[5] = { ... };                   tracks of each sound
    static unsigned char *se_101_tracks[2] = { se_101_track_0, ... };   track lists (se_tbl_1 only)
    SdData g_se_tbl_1_sounds[76] = { ... };                             one row per sound number
"""

from pathlib import Path

from tools.shared.command_line import compile_file
from tools.shared.generated import to_text
from tools.shared.se.script import (
    PER_PLACE,
    TRACK_COUNT_SHIFT,
    VOICE_SHIFT,
    SoundEffect,
    has_track_lists,
    parse,
    row_count,
    table_number,
)
from tools.shared.sound.banks import SoundList, sound_list

BYTES_PER_LINE = 16


def compile_sounds(path: Path, config: SoundList) -> str:
    has_lists = has_track_lists(table_number(path.stem))
    sounds = parse(path, config)

    lines = ['#include "files/se_tbl.h"', ""]
    pointers: dict[int, str] = {}  # C expression for the tracks of each sound number
    owners: dict[int, SoundEffect] = {}
    for index, sound in enumerate(sounds):
        name = f"se_{sound.numbers[0]:03x}" if sound.numbers else f"unused_{index}"
        tracks = [f"{name}_track_{number}" for number in range(len(sound.tracks))]

        for track, data in zip(tracks, sound.tracks, strict=True):
            lines += [*track_lines(track, data), ""]
        if tracks and has_lists:
            track_list = f"static unsigned char *{name}_tracks[{len(tracks)}]"
            lines += [f"{track_list} = {{ {', '.join(tracks)} }};", ""]

        for number in sound.numbers:
            owners[number] = sound
            if tracks:
                pointers[number] = f"(unsigned char *)&{name}_tracks" if has_lists else tracks[0]

    lines.append(f"SdData g_{path.stem}_sounds[{row_count(sounds)}] = {{")
    for number, sound in sorted(owners.items()):
        source = number if sound.tracks_of is None else sound.tracks_of
        lines.append(row(sound, len(owners[source].tracks), pointers[source]))
    lines.append("};")
    return to_text(lines)


def track_lines(name: str, data: bytes) -> list[str]:
    lines = [f"static unsigned char {name}[{len(data)}] = {{"]
    for start in range(0, len(data), BYTES_PER_LINE):
        values = ", ".join(f"0x{byte:02X}" for byte in data[start : start + BYTES_PER_LINE])
        lines.append(f"    {values},")
    return [*lines, "};"]


def row(sound: SoundEffect, track_count: int, pointer: str) -> str:
    flags = ((track_count - 1) << TRACK_COUNT_SHIFT) | sound.priority
    if sound.is_per_place:
        flags |= PER_PLACE
    voice_bank = (sound.voice << VOICE_SHIFT) | sound.bank.number
    return f"    {{ 0x{flags:02X}, 0x{voice_bank:02X}, {{ 0, 0 }}, {pointer} }},"


if __name__ == "__main__":
    compile_file(
        "Compile a sound effect table (data/<version>/se/*.txt) to C.",
        lambda path: compile_sounds(path, sound_list()),
    )
