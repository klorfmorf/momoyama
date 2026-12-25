import re
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.generated import header, write_if_changed
from tools.assets.ocs.extract import C_TYPES
from tools.assets.paths import DATA

OUTPUT = DATA / "files/ocs.h"

DEFINITION_RE = re.compile(rf"^({'|'.join(C_TYPES.values())})\s+(\w+)\s*\[[^\]]*\]\s*=", re.MULTILINE)


def declarations(path: Path) -> list[str]:
    found = DEFINITION_RE.findall(path.read_text(encoding="utf-8"))
    if not found:
        raise AssetError(f"{path}: error: there is no array of {', '.join(C_TYPES.values())} that is not static")
    return [f"extern {ctype} {name}[];" for ctype, name in found]


def header_lines(sources: list[Path]) -> list[str]:
    lines = ["// The programs, steps and buttons, from data/ocs/", ""]
    lines += ['#include "common.h"', '#include "enemy/ene_ctrl.h"', '#include "enemy/ocs_player.h"']
    for path in sources:
        lines += ["", f"// {path.stem}", *declarations(path)]
    return lines


def main() -> None:
    parser = make_parser("Write the header of the programs of objects, data/files/ocs.h.")
    parser.add_argument("sources", type=Path, nargs="+", help="data/ocs/*.c")
    args = parser.parse_args()
    with errors_to_exit():
        write_if_changed(OUTPUT, header("ocs", header_lines(args.sources)))


if __name__ == "__main__":
    main()
