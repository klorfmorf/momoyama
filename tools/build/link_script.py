import re
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import files
from tools.assets.generated import write_if_changed
from tools.assets.rom_files import rom_files

SEGMENT_RE = re.compile(r"^    (\w+)_ROM_START = __romPos;$", re.MULTILINE)
END = "    /DISCARD/ :"


def reorder(script: str, order: list[str], left_out: set[str]) -> str:
    body, end, tail = script.partition(END)
    head, *parts = SEGMENT_RE.split(body)
    if not parts or not end:
        raise AssetError("the linker script of splat does not look as expected")
    segments = {
        name: f"    {name}_ROM_START = __romPos;{lines}" for name, lines in zip(parts[::2], parts[1::2], strict=True)
    }
    if missing := [name for name in order if name not in segments]:
        raise AssetError(f"splat has no segment for {', '.join(missing)}")
    others = [name for name in segments if name not in {*order, *left_out}]
    return "".join([head, *(segments[name] for name in (*others, *order)), end, tail])


def main() -> None:
    parser = make_parser("Write the linker script.")
    parser.add_argument("input", type=Path, help="the linker script that splat wrote")
    parser.add_argument("output", type=Path, help="file to write")
    args = parser.parse_args()
    with errors_to_exit():
        order = [file.name for file in files() if file.kind != "memory"]
        script = reorder(args.input.read_text(encoding="utf-8"), order, rom_files().keys() - set(order))
        write_if_changed(args.output, script.encode())


if __name__ == "__main__":
    main()
