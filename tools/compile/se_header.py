"""Generate the C header that declares the sound effect tables and their sizes."""

from collections.abc import Mapping

from tools.shared.generated import header_lines
from tools.shared.se.script import TABLE_SIZE, SoundEffect, row_count, table_number


def sound_header(tables: Mapping[str, list[SoundEffect]]) -> list[str]:
    lines = ['#include "common.h"', '#include "sd_work.h"']
    for name, sounds in tables.items():
        count = row_count(sounds)
        end = table_number(name) * TABLE_SIZE + count
        lines += [
            "",
            f"#define {name.upper()}_END 0x{end:X}  // One past the last number",
            f"extern SdData g_{name}_sounds[{count}];",
        ]
    return header_lines("se_tbl", lines)
