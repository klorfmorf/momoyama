"""Generate macros with the RAM size of each texture for data/texture_buffers.S."""

import struct
from pathlib import Path

from tools.shared.command_line import errors_to_exit, make_parser
from tools.shared.errors import AssetError
from tools.shared.generated import header_lines, write_if_changed
from tools.shared.paths import shown
from tools.shared.texture.image import buffer_size

# Signature, then the length and type of the first chunk, which begins with the width and height
PNG_START = b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR"
SIZE = struct.Struct(">2I")


def png_size(path: Path) -> tuple[int, int]:
    with path.open("rb") as file:
        start = file.read(len(PNG_START) + SIZE.size)
    if len(start) != len(PNG_START) + SIZE.size or not start.startswith(PNG_START):
        raise AssetError(f"{shown(path)}: error: not a PNG file")
    width, height = SIZE.unpack_from(start, len(PNG_START))
    return width, height


def main() -> None:
    parser = make_parser(__doc__)
    parser.add_argument("folder", type=Path, help="data/<version>/tex")
    parser.add_argument("out", type=Path, help="output header")
    args = parser.parse_args()
    with errors_to_exit():
        lines = []
        for path in sorted(args.folder.glob("*/*.png")):
            name = path.name.partition(".")[0]
            width, height = png_size(path)
            lines.append(f"#define {name}_SIZE 0x{buffer_size(name, width, height):X}")
        write_if_changed(args.out, header_lines("texture_sizes", lines))


if __name__ == "__main__":
    main()
