import struct
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import files
from tools.assets.generated import header, write_if_changed
from tools.assets.paths import DATA, shown
from tools.assets.symbol_files import load_textures
from tools.assets.texture.extract import FOLDER
from tools.assets.texture.image import buffer_size

OUTPUT = DATA / "files/texture_sizes.h"

PNG_START = b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR"


def size_macro(texture: str) -> str:
    return f"{texture.upper()}_SIZE"


def png_size(path: Path) -> tuple[int, int]:
    with path.open("rb") as file:
        start = file.read(len(PNG_START) + 8)
    if len(start) != len(PNG_START) + 8 or not start.startswith(PNG_START):
        raise AssetError(f"{shown(path)}: error: this is no PNG")
    width, height = struct.unpack_from(">2I", start, len(PNG_START))
    return width, height


def texture_pngs() -> dict[str, Path]:
    return {
        texture.name: FOLDER / file.name / texture.file
        for file in files()
        if file.kind == "pic"
        for texture in load_textures(file.name)
    }


def main() -> None:
    make_parser("Write the texture buffer sizes to data/files/texture_sizes.h.").parse_args()
    with errors_to_exit():
        lines = ["// The sizes of the buffers for the textures, from the .png files"]
        for name, path in texture_pngs().items():
            width, height = png_size(path)
            lines.append(f"#define {size_macro(name)} 0x{buffer_size(name, width, height):X}  // {width}x{height}")
        write_if_changed(OUTPUT, header("texture_sizes", lines))


if __name__ == "__main__":
    main()
