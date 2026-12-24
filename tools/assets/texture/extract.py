from collections.abc import Iterator
from concurrent.futures import ProcessPoolExecutor
from functools import cache
from pathlib import Path

from tools.assets.errors import AssetError
from tools.assets.file_list import files
from tools.assets.generated import header, write_files
from tools.assets.paths import DATA
from tools.assets.symbol_files import Texture, load_textures
from tools.assets.texture import pic, raw
from tools.assets.texture.image import format_of
from tools.assets.texture.png_file import to_png

FOLDER = DATA / "tex"


def texture_paths(segment: str) -> list[Path]:
    return [FOLDER / segment / texture.file for texture in load_textures(segment)]


def write_textures(segment: str, data: bytes) -> None:
    textures = [texture for texture in load_textures(segment) if texture.start is not None]
    with ProcessPoolExecutor() as pool:
        images = pool.map(convert, textures, contents(textures, data), chunksize=4)
        pngs = {texture.file: image for texture, image in zip(textures, images, strict=True)}
    write_header()
    write_files(FOLDER / segment, f"tex/{segment}", pngs)


def convert(texture: Texture, data: bytes) -> bytes:
    if data.startswith(pic.MAGIC) == texture.is_raw:
        raise AssetError(
            f"{texture.name}: this is {'a PIC, which has no' if texture.is_raw else 'no PIC, so it needs'} raw:"
        )
    if texture.raw_size:
        return to_png(raw.decode(data, texture.name, *texture.raw_size, texture.flaw))
    image = pic.decode(data)
    if not image.has_format(format_of(texture.name)):
        raise AssetError(f"{texture.name}: the name is not that of a PIC with {image.bits} bits")
    return to_png(image)


def contents(textures: list[Texture], data: bytes) -> Iterator[bytes]:
    starts = sorted({texture.start for texture in textures if texture.start is not None})
    ends = dict(zip(starts, [*starts[1:], len(data)], strict=True))
    for texture in textures:
        assert texture.start is not None
        yield data[texture.start : ends[texture.start]]


@cache
def write_header() -> None:
    lines = [
        "// The textures in the order they are linked; the TextureId enum has their numbers. Their segment is at",
        "// address 0, so the address of a texture is its offset in the file.",
    ]
    for file in files():
        if file.kind == "pic":
            textures = load_textures(file.name)
            lines += ["", f"// {file.name}", *(f"extern unsigned char {texture.name}[];" for texture in textures)]
    write_files(FOLDER, "tex/textures", {"textures.h": header("textures", lines)})
