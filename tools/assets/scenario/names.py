import re
from functools import cache
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.generated import to_bytes, write_if_changed
from tools.assets.paths import ROOT, shown
from tools.assets.scenario.flags import HEADER as FLAGS_HEADER
from tools.assets.scenario.flags import flags
from tools.assets.scenario.script import STRUCTS, Struct

MEMBER_RE = re.compile(r"/\* 0x([0-9A-F]+) \*/ (?:unsigned |signed )?(int|short|char) (\w+)(?:\[(\w+)\])?;")
SIZES = {"int": 4, "short": 2, "char": 1}


def header_path(struct: Struct) -> Path:
    return ROOT / "src" / struct.header


def headers() -> list[Path]:
    return list(dict.fromkeys([FLAGS_HEADER, *map(header_path, STRUCTS.values())]))


@cache
def struct_members(struct: Struct) -> dict[int, str]:
    path = header_path(struct)
    name = struct.ctype
    body = re.search(
        rf"^typedef struct {name} \{{\n(.*?)^\}} {name};", path.read_text(encoding="utf-8"), re.MULTILINE | re.DOTALL
    )
    if body is None:
        raise AssetError(f"{shown(path)} has no struct {name}")
    members: dict[int, str] = {}
    for offset, kind, member, length in MEMBER_RE.findall(body[1]):
        for index in range(int(length or "1", 0)):
            members.setdefault(int(offset, 16) + SIZES[kind] * index, f"{member}[{index}]" if length else member)
    return members


def lines() -> list[str]:
    return [
        *(f"flag {number} {name}" for name, number in flags().items()),
        *(
            f"{struct.ctype} 0x{offset:X} {member}"
            for struct in STRUCTS.values()
            for offset, member in struct_members(struct).items()
        ),
    ]


def main() -> None:
    parser = make_parser("List the struct members and flags that scenario scripts use.")
    parser.add_argument("out", type=Path, help="file to write")
    args = parser.parse_args()
    with errors_to_exit():
        write_if_changed(args.out, to_bytes(lines()))


if __name__ == "__main__":
    main()
