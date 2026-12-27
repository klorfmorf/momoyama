"""Extract a file's textures into data/<version>/tex/<file>/."""

from tools.extract.symbol_files import Texture, load_textures
from tools.shared.errors import AssetError
from tools.shared.texture import pic, raw
from tools.shared.texture.png_file import to_png


def extract_textures(name: str, data: bytes) -> dict[str, bytes | list[str]]:
    textures = load_textures(name)
    files: dict[str, bytes | list[str]] = {}
    for texture in textures:
        files[texture.file] = convert(texture, texture.data(data))
    files["textures.h"] = [f"TEXTURE({texture.name})" for texture in textures]
    return files


def convert(texture: Texture, data: bytes) -> bytes:
    if texture.raw_size:
        width, height = texture.raw_size
        return to_png(raw.decode(data, texture.name, width, height, texture.flaw))
    try:
        image = pic.decode(data)
    except AssetError as error:
        raise AssetError(f"{texture.name}: {error}") from error
    return to_png(image._replace(flaw=texture.flaw))
