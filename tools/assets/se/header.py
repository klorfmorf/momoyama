from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.generated import header, write_if_changed
from tools.assets.paths import DATA
from tools.assets.se.script import TABLE_SIZE, parse, row_count, table_number
from tools.assets.sound.banks import SoundList, sound_list

OUTPUT = DATA / "files/se_tbl.h"


def header_lines(scripts: list[Path], config: SoundList) -> list[str]:
    lines = ["// The sound effects, from data/se/", "", '#include "common.h"', '#include "sd_work.h"']
    for path in scripts:
        name = path.stem
        count = row_count(parse(path, config))
        lines += [
            "",
            f"#define {name.upper()}_END 0x{table_number(name) * TABLE_SIZE + count:X}  // Behind the last number",
            f"extern SdData g_{name}_sounds[{count}];",
        ]
    return lines


def main() -> None:
    parser = make_parser("Write the sound effect header, data/files/se_tbl.h.")
    parser.add_argument("scripts", type=Path, nargs="+", help="data/se/*.txt")
    args = parser.parse_args()
    with errors_to_exit():
        write_if_changed(OUTPUT, header("se_tbl", header_lines(sorted(args.scripts), sound_list())))


if __name__ == "__main__":
    main()
