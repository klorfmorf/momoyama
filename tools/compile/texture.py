"""Compile a .png file to PIC or a .raw.png file to uncompressed pixels."""

from pathlib import Path

import png

from tools.shared.command_line import compile_file
from tools.shared.errors import AssetError
from tools.shared.texture import pic, raw
from tools.shared.texture.png_file import from_png


def compile_texture(path: Path) -> bytes:
    try:
        image = from_png(path.read_bytes(), path.name)
        if path.name.endswith(raw.SUFFIX):
            return raw.encode(image)
        return pic.encode(image)
    except (AssetError, png.Error) as error:
        raise AssetError(f"{path}: error: {error}") from error


if __name__ == "__main__":
    compile_file("Compile a texture (.png) to game data.", compile_texture)
