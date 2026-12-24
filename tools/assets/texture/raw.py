import struct
from array import array
from itertools import batched, chain

from tools.assets.errors import AssetError
from tools.assets.symbol_files import Flaw
from tools.assets.texture.image import NO_PALETTE, Image, format_of

DISPLAY_LIST_END = bytes.fromhex("B800000000000000")


def decode(data: bytes, name: str, width: int, height: int, flaw: Flaw | None = None) -> Image:
    expected = format_of(name)
    bits = expected.bits if expected else 16
    colors = expected.color_count if expected else 0
    size = width * height * bits // 8
    start = size + 7 & ~7
    if flaw:
        stray = start if flaw == Flaw.STRAY_END else 0
        if data[stray : stray + 8] != DISPLAY_LIST_END:
            raise AssetError(f"{name}: there is no flaw {flaw}")
        data = data[:stray] + data[stray + 8 :]
    if len(data) < (start + 2 * colors if colors else size):
        raise AssetError(f"{name}: there are no {width}x{height} pixels")
    if bits == 4:
        pixels = array("H", chain.from_iterable((byte >> 4, byte & 15) for byte in data[:size]))
    elif bits == 8:
        pixels = array("H", list(data[:size]))
    else:
        pixels = array("H", map(swap, struct.unpack_from(f">{size // 2}H", data)))
    palette = [swap(color) for color in struct.unpack_from(f">{colors}H", data, start)] if colors else []
    return Image(bits, 0 if colors or bits == 16 else NO_PALETTE, width, height, pixels, palette)


def encode(image: Image, flaw: Flaw | None = None) -> bytes:
    front = DISPLAY_LIST_END if flaw == Flaw.END_IN_FRONT else b""
    pixels = image.pixels
    if image.bits > 8:
        return front + struct.pack(f">{len(pixels)}H", *map(swap, pixels))
    if image.bits == 8:
        data = bytes(pixels.tolist())
    elif image.width % 2:
        raise AssetError("a raw texture of 4 bits needs an even width")
    else:
        data = bytes(left << 4 | right for left, right in batched(pixels, 2))
    if image.palette:
        data = data.ljust(len(data) + 7 & ~7, b"\0") + DISPLAY_LIST_END * (flaw == Flaw.STRAY_END)
        data += struct.pack(f">{len(image.palette)}H", *map(swap, image.palette))
    return front + data


def swap(color: int) -> int:
    return color >> 5 & 0x7C0 | (color & 0x7C0) << 5 | color & 0x3F
