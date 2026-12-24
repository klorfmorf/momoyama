from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.generated import header, write_if_changed
from tools.assets.paths import DATA

OUTPUT = DATA / "files/sound_room.h"


def header_lines(banks: list[Path]) -> list[str]:
    size = sum(path.stat().st_size for path in banks)
    return ["// All .ctl files together, which SdSysInit loads", f"#define SD_BANKS_SIZE 0x{size:X}"]


def main() -> None:
    parser = make_parser("Write the size of the sound banks to data/files/sound_room.h.")
    parser.add_argument("banks", type=Path, nargs="+", help="the .ctl files")
    args = parser.parse_args()
    with errors_to_exit():
        write_if_changed(OUTPUT, header("sound_room", header_lines(args.banks)))


if __name__ == "__main__":
    main()
