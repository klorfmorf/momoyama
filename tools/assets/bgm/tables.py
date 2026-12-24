from collections.abc import Mapping
from pathlib import Path

from tools.assets.bgm.script import GROUPS, NO_GROUP, Bgm, parse
from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.generated import header, to_bytes, write_if_changed
from tools.assets.paths import DATA
from tools.assets.sound.banks import sound_list

FOLDER = DATA / "files"
HEADER, ENTRIES, GROUP_ROWS, COUNTS = (
    "bgm.h",
    "bgm_tbl_entries.inc",
    "bgm_tbl_groups.inc",
    "bgm_tbl_group_counts.inc",
)
OUTPUTS = [FOLDER / name for name in (HEADER, ENTRIES, GROUP_ROWS, COUNTS)]

SLOTS = 4
SLOT_SIZE = 0x1800
BUFFER_SIZE = SLOTS * SLOT_SIZE
ALIGN = 16

type Music = Mapping[int, Bgm]


def number_of(path: Path) -> int:
    return int(path.stem.removeprefix("bgm_"), 16)


def find_groups(music: Music) -> dict[int, list[int]]:
    groups: dict[int, list[int]] = {}
    for number, bgm in sorted(music.items()):
        if bgm.group != NO_GROUP:
            groups.setdefault(bgm.group, []).append(number)
    for group, numbers in groups.items():
        if len(numbers) > SLOTS:
            raise AssetError(f"data/bgm: group {group} has {len(numbers)} BGMs, but there can only be {SLOTS}")
    return groups


def align_up(size: int) -> int:
    return size + -size % ALIGN


def sizes(music: Music, groups: Mapping[int, list[int]]) -> tuple[int, int]:
    slot_size = max([SLOT_SIZE, *(len(music[n].data) for numbers in groups.values() for n in numbers[:-1])])
    slot_size = align_up(slot_size)
    ends = [len(bgm.data) for bgm in music.values()]
    ends += [(len(numbers) - 1) * slot_size + len(music[numbers[-1]].data) for numbers in groups.values()]
    return slot_size, align_up(max([BUFFER_SIZE, *ends]))


def tables(music: Music) -> dict[str, bytes]:
    groups = find_groups(music)
    slot_size, buffer_size = sizes(music, groups)
    entries = []
    for number, bgm in sorted(music.items()):
        slot = groups[bgm.group].index(number) if bgm.group else 0
        values = f"{bgm.played}, {bgm.bank.number}, {bgm.group}, {slot}"
        entries.append(f"    {{ {values} }},  // 0x{number:02X}: {bgm.bank.name}")
    rows = []
    for group in range(1, max(groups, default=1) + 1):
        numbers = groups.get(group, [])
        cells = ", ".join(f"0x{number:02X}" for number in [*numbers, *[0] * (SLOTS - len(numbers))])
        rows.append(f"    {{ {cells} }},  // Group {group}")
    counts = [f"    {len(groups.get(group, []))},  // Group {group}" for group in GROUPS]
    size_lines = [
        "// The buffer for the music, and the part of it for each of a group. Longer music makes them larger.",
        f"#define BGM_BUFFER_SIZE 0x{buffer_size:X}",
        f"#define BGM_SLOT_SIZE 0x{slot_size:X}",
    ]
    return {
        HEADER: header("bgm", size_lines),
        ENTRIES: to_bytes(entries),
        GROUP_ROWS: to_bytes(rows),
        COUNTS: to_bytes(counts),
    }


def main() -> None:
    parser = make_parser("Write the music tables to data/files/.")
    parser.add_argument("scripts", type=Path, nargs="+", help="data/bgm/*.txt")
    args = parser.parse_args()
    with errors_to_exit():
        music = {number_of(path): parse(path, sound_list()) for path in args.scripts}
        for name, data in tables(music).items():
            write_if_changed(FOLDER / name, data)


if __name__ == "__main__":
    main()
