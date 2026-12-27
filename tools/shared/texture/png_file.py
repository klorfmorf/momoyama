"""Convert textures to and from paletted, grayscale, or RGBA .png files, based on their names."""

import io
from array import array
from itertools import batched, chain

import png

from tools.shared.errors import AssetError
from tools.shared.texture.image import (
    NO_PALETTE,
    Flaw,
    Format,
    Image,
    format_of,
    from_rgba,
    to_rgba,
)

FLAW_KEY = b"mnsg flaw\0"  # Keyword of the tEXt chunk that stores a texture's flaw


def to_png(image: Image) -> bytes:
    size = (image.width, image.height)
    if image.palette:
        palette = [to_rgba(color) for color in image.palette]
        writer = png.Writer(*size, palette=palette, bitdepth=image.bits)
        values = bytes(image.pixels.tolist())
    elif image.bits <= 8:
        writer = png.Writer(*size, greyscale=True, bitdepth=image.bits)
        values = bytes(image.pixels.tolist())
    else:
        writer = png.Writer(*size, greyscale=False, alpha=True)
        rgba = {color: to_rgba(color) for color in set(image.pixels)}
        values = bytes(chain.from_iterable(rgba[color] for color in image.pixels))

    file = io.BytesIO()
    writer.write_array(file, values)
    data = file.getvalue()
    return with_flaw(data, image.flaw) if image.flaw else data


def with_flaw(data: bytes, flaw: Flaw) -> bytes:
    header, *chunks = png.Reader(bytes=data).chunks()
    file = io.BytesIO()
    png.write_chunks(file, [header, (b"tEXt", FLAW_KEY + flaw.encode()), *chunks])
    return file.getvalue()


def from_png(data: bytes, name: str) -> Image:
    expected = format_of(name)
    if expected is None:
        image = read_colors(data)
    elif expected.has_palette:
        image = read_palette(data, expected)
    else:
        image = read_gray(data, expected)
    return image._replace(flaw=read_flaw(data))


def read_palette(data: bytes, expected: Format) -> Image:
    width, height, rows, info = png.Reader(bytes=data).read()
    colors = info.get("palette", [])
    if not 0 < len(colors) <= expected.color_count:
        raise AssetError(
            f"{expected.prefix} textures must be paletted, with up to {expected.color_count} colors"
        )
    palette = [from_rgba(*color) for color in colors]
    palette += [0] * (expected.color_count - len(palette))
    return Image(expected.bits, 0, width, height, array("H", chain.from_iterable(rows)), palette)


def read_gray(data: bytes, expected: Format) -> Image:
    width, height, rows, _ = png.Reader(bytes=data).asRGBA8()
    pixels = array("H")
    for red, green, blue, _ in batched(chain.from_iterable(rows), 4):
        if not red == green == blue:
            raise AssetError(f"{expected.prefix} textures must be grayscale")
        pixels.append(red >> (8 - expected.bits))
    return Image(expected.bits, NO_PALETTE, width, height, pixels, [])


def read_colors(data: bytes) -> Image:
    width, height, rows, _ = png.Reader(bytes=data).asRGBA8()
    rgba = list(batched(chain.from_iterable(rows), 4))
    colors = {color: from_rgba(*color) for color in set(rgba)}
    # 15 bits cannot represent visible black or transparent colors other than black
    needs_16_bits = any(is_ambiguous(color) for color in colors.values())
    pixels = array("H", (colors[color] for color in rgba))
    return Image(16 if needs_16_bits else 15, 0, width, height, pixels, [])


def is_ambiguous(color: int) -> bool:
    """Return whether deriving the visible bit from the other bits changes a color."""
    is_visible = bool(color & 1)
    has_color = bool(color & ~1)
    return is_visible != has_color


def read_flaw(data: bytes) -> Flaw | None:
    for kind, content in png.Reader(bytes=data).chunks():
        if kind == b"tEXt" and content.startswith(FLAW_KEY):
            flaw = content.removeprefix(FLAW_KEY).decode("ascii", errors="replace")
            if flaw not in Flaw:
                raise AssetError(f"unknown flaw {flaw!r} (expected one of {', '.join(Flaw)})")
            return Flaw(flaw)
    return None
