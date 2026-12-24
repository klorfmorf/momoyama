import io
from array import array
from itertools import batched, chain

import png

from tools.assets.errors import AssetError
from tools.assets.texture.image import (
    NO_PALETTE,
    VISIBLE_BLACK,
    Image,
    format_of,
    from_rgba,
    to_rgba,
)


def to_png(image: Image) -> bytes:
    width, height = image.width, image.height
    if image.palette:
        colors = [to_rgba(color) for color in image.palette]
        writer = png.Writer(width, height, palette=colors, bitdepth=image.bits)
        values = bytes(image.pixels.tolist())
    elif image.bits <= 8:
        writer = png.Writer(width, height, greyscale=True, bitdepth=image.bits)
        values = bytes(image.pixels.tolist())
    else:
        writer = png.Writer(width, height, greyscale=False, alpha=True)
        rgba = {color: to_rgba(color) for color in set(image.pixels)}
        values = bytes(chain.from_iterable(rgba[color] for color in image.pixels))
    file = io.BytesIO()
    writer.write_array(file, values)
    return file.getvalue()


def from_png(data: bytes, name: str) -> Image:
    expected = format_of(name)
    reader = png.Reader(bytes=data)
    if expected and expected.has_palette:
        width, height, rows, info = reader.read()
        pixels = array("H", chain.from_iterable(rows))
        colors = info.get("palette", [])
        if not 0 < len(colors) <= expected.color_count:
            raise AssetError(f"{expected.prefix} needs a PNG with a palette of up to {expected.color_count} colors")
        palette = [from_rgba(*color) for color in colors]
        palette += [0] * (expected.color_count - len(palette))
        return Image(expected.bits, 0, width, height, pixels, palette)

    width, height, rows, _ = reader.asRGBA8()
    rgba = list(batched(chain.from_iterable(rows), 4))
    if expected:
        if any(not red == green == blue for red, green, blue, _ in set(rgba)):
            raise AssetError(f"{expected.prefix} needs a PNG with only gray")
        gray = array("H", (red >> 8 - expected.bits for red, *_ in rgba))
        return Image(expected.bits, NO_PALETTE, width, height, gray, [])

    colors = {color: from_rgba(*color) for color in set(rgba)}
    used = set(colors.values())
    bits = 16 if any(color == VISIBLE_BLACK or (color and not color & 1) for color in used) else 15
    return Image(bits, 0, width, height, array("H", (colors[color] for color in rgba)), [])
