"""
Generate the BGM tables included by the C code from the music scripts.

The game loads music into a single buffer. All BGMs in a group are loaded together, each into its
own slot of the buffer.
"""

import re
from collections.abc import Mapping
from pathlib import Path

from tools.shared.bgm.script import GROUPS, NO_GROUP, Bgm
from tools.shared.binary import align_up
from tools.shared.errors import AssetError
from tools.shared.generated import header_lines

HEADER = "bgm.h"
ENTRIES = "bgm_tbl_entries.inc"
GROUP_ROWS = "bgm_tbl_groups.inc"
COUNTS = "bgm_tbl_group_counts.inc"

# Sizes used by the original game, exceeded only if the music requires it
SLOTS = 4
SLOT_SIZE = 0x1800
BUFFER_SIZE = SLOTS * SLOT_SIZE
BUFFER_ALIGN = 16

FILE = re.compile(r"bgm_([0-9A-Fa-f]+)")

type Music = Mapping[int, Bgm]


def number_of(path: Path) -> int:
    """Return the BGM number from a file name (0x1F for bgm_1f.txt)."""
    match = FILE.fullmatch(path.stem)
    if match is None:
        raise AssetError(f"{path}: not a BGM number (expected a name such as bgm_1f{path.suffix})")
    return int(match[1], 16)


def find_groups(music: Music) -> dict[int, list[int]]:
    """Return the BGM numbers in each group. A BGM's index is its slot."""
    groups: dict[int, list[int]] = {}
    for number, bgm in sorted(music.items()):
        if bgm.group != NO_GROUP:
            groups.setdefault(bgm.group, []).append(number)

    for group, numbers in groups.items():
        if len(numbers) > SLOTS:
            raise AssetError(
                f"data/<version>/bgm: group {group} has {len(numbers)} BGMs (max {SLOTS})"
            )
    return groups


def buffer_space(size: int) -> int:
    return align_up(size, BUFFER_ALIGN)


def sizes(music: Music, groups: Mapping[int, list[int]]) -> tuple[int, int]:
    """Return the slot and buffer sizes. The last BGM of a group may extend past its slot."""
    slot_size = SLOT_SIZE
    for numbers in groups.values():
        for number in numbers[:-1]:
            slot_size = max(slot_size, buffer_space(len(music[number].data)))

    buffer_size = BUFFER_SIZE
    for bgm in music.values():
        buffer_size = max(buffer_size, buffer_space(len(bgm.data)))

    for numbers in groups.values():
        last_slot = (len(numbers) - 1) * slot_size
        last_bgm = music[numbers[-1]]
        buffer_size = max(buffer_size, buffer_space(last_slot + len(last_bgm.data)))
    return slot_size, buffer_size


def tables(music: Music) -> dict[str, list[str]]:
    groups = find_groups(music)
    return {
        HEADER: size_header(*sizes(music, groups)),
        ENTRIES: entry_table(music, groups),
        GROUP_ROWS: group_table(groups),
        COUNTS: [f"    {len(groups.get(group, []))},  // Group {group}" for group in GROUPS],
    }


def size_header(slot_size: int, buffer_size: int) -> list[str]:
    lines = [
        "// Sizes of the music buffer and of its slot for each BGM in a group. "
        "These increase if the music requires it.",
        f"#define BGM_BUFFER_SIZE 0x{buffer_size:X}",
        f"#define BGM_SLOT_SIZE 0x{slot_size:X}",
    ]
    return header_lines("bgm", lines)


def entry_table(music: Music, groups: Mapping[int, list[int]]) -> list[str]:
    lines = []
    for number, bgm in sorted(music.items()):
        slot = 0
        if bgm.group != NO_GROUP:
            slot = groups[bgm.group].index(number)
        values = f"{bgm.played}, {bgm.bank.number}, {bgm.group}, {slot}"
        lines.append(f"    {{ {values} }},  // 0x{number:02X}: {bgm.bank.name}")
    return lines


def group_table(groups: Mapping[int, list[int]]) -> list[str]:
    lines = []
    for group in range(1, max(groups, default=1) + 1):
        numbers = groups.get(group, [])
        slots = [*numbers, *[0] * (SLOTS - len(numbers))]
        values = ", ".join(f"0x{number:02X}" for number in slots)
        lines.append(f"    {{ {values} }},  // Group {group}")
    return lines
