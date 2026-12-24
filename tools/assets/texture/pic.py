from array import array
from collections.abc import Iterator
from typing import NamedTuple

from tools.assets.errors import AssetError
from tools.assets.texture.image import NO_PALETTE, VISIBLE_BLACK, Image

MAGIC = b"PIC"
MAX_HEIGHT = 512
BLACK = b"0000"
STEPS = ((-1, 0b01, 2), (0, 0b10, 2), (1, 0b11, 2), (2, 0b0011, 4))


class Colors:
    def __init__(self) -> None:
        self.colors = [0] * 128
        self.older = [(i + 1) % 128 for i in range(128)]
        self.newer = [(i - 1) % 128 for i in range(128)]
        self.newest = 0

    def add(self, color: int) -> int:
        self.newest = self.older[self.newest]
        self.colors[self.newest] = color
        return self.newest

    def use(self, place: int) -> int:
        older, newer, newest = self.older, self.newer, self.newest
        if place != newest:
            newer[older[place]] = newer[place]
            older[newer[place]] = older[place]
            newer[older[newest]] = place
            older[place] = older[newest]
            older[newest] = place
            newer[place] = newest
            self.newest = place
        return self.colors[place]


class Reader:
    def __init__(self, data: bytes, start: int) -> None:
        self.data = data
        self.position = start * 8

    def bits(self, count: int) -> int:
        start = self.position
        self.position = end = start + count
        first, last = start >> 3, (end + 7) >> 3
        if last > len(self.data):
            raise AssetError("the file ends too early")
        return int.from_bytes(self.data[first:last], "big") >> (last * 8 - end) & (1 << count) - 1

    def distance(self) -> int:
        count = 1
        while self.bits(1):
            count += 1
        return self.bits(count) + (1 << count) - 1

    def steps(self) -> Iterator[int]:
        while True:
            if code := self.bits(2):
                yield code - 2
            elif self.bits(1):
                yield 2 if self.bits(1) else -2
            else:
                return


class Writer:
    def __init__(self) -> None:
        self.text: list[str] = []

    def bits(self, value: int, count: int) -> None:
        self.text.append(f"{value:0{count}b}")

    def distance(self, value: int) -> None:
        count = (value + 1).bit_length() - 1
        self.text.append("1" * (count - 1) + "0")
        self.bits(value + 1 - (1 << count), count)

    def data(self) -> bytes:
        text = "".join(self.text)
        size = (len(text) + 7) // 8
        return int(text.ljust(size * 8, "0"), 2).to_bytes(size, "big")


class Header(NamedTuple):
    size: int
    hidden: int | None
    mode: int
    bits: int
    width: int
    height: int

    @property
    def color_count(self) -> int:
        return 1 << self.bits if self.bits <= 8 and self.mode != NO_PALETTE else 0


def read_header(data: bytes) -> Header:
    if not data.startswith(MAGIC):
        raise AssetError("not a PIC")
    end = data.index(0x1A)
    if data[3:end] not in (b"", BLACK):
        raise AssetError(f"the transparent color is {data[3:end]!r}, not {BLACK!r}")
    hidden = 0 if end > 3 else None
    start = data.index(0, end) + 2
    mode = data[start] >> 4
    bits, width, height = (int.from_bytes(data[start + i : start + i + 2], "big") for i in (1, 3, 5))
    if bits not in (4, 8, 15, 16) or height > MAX_HEIGHT:
        raise AssetError(f"{width}x{height} pixels with {bits} bits")
    return Header(start + 7, hidden, mode, bits, width, height)


def decode(data: bytes) -> Image:
    header = read_header(data)
    _, hidden, mode, bits, width, height = header
    reader = Reader(data, header.size)

    def visible(color: int) -> int:
        return color if color == hidden else color | 1

    palette = [visible(reader.bits(16)) for _ in range(header.color_count)]

    size = width * height
    pixels = array("H", bytes(2 * size))
    painted = bytearray(size)
    colors = Colors()
    at = -1
    while (at := at + reader.distance()) < size:
        if bits <= 8:
            color = reader.bits(bits)
        elif reader.bits(1):
            color = colors.use(reader.bits(7))
        else:
            color = reader.bits(bits) << (bits == 15)
            colors.add(color)
        pixels[at] = color
        painted[at] = True
        if reader.bits(1):
            x, below = at % width, at - at % width
            for step in reader.steps():
                x += step
                below += width
                if 0 <= x < width and below < size:
                    pixels[below + x] = color
                    painted[below + x] = True
    color = 0
    for at in range(size):
        if painted[at]:
            color = pixels[at]
        else:
            pixels[at] = color
    if bits == 15:
        pixels = array("H", map(visible, pixels))
    return Image(bits, mode, width, height, pixels, palette)


def encode(image: Image, *, black_paths: bool = False) -> bytes:
    bits, mode, width, height, pixels, palette = image
    if not 0 < height <= MAX_HEIGHT or not 0 < width < 0x10000:
        raise AssetError(f"{width}x{height} pixels; the height can be up to {MAX_HEIGHT}")

    comment = BLACK
    writer = Writer()
    if palette:
        if VISIBLE_BLACK in palette and all(color & 1 for color in palette):
            comment = b""
        for color in palette:
            if color != VISIBLE_BLACK or not comment:
                color = color & ~1 if color & 1 else 0
            writer.bits(color, 16)
    elif bits == 15:
        pixels = array("H", (color & ~1 if color & 1 else 0 for color in pixels))
    header = MAGIC + comment + bytes([0x1A, 0, 0, mode << 4])
    header += b"".join(i.to_bytes(2, "big") for i in (bits, width, height))

    size = width * height
    needed = bytearray(size)
    before = 0
    for at, color in enumerate(pixels):
        needed[at] = color != before
        before = color

    colors = Colors()
    places = {0: 0} if bits == 15 else {}
    last = -1
    at = needed.find(1)
    while at >= 0:
        color = pixels[at]
        writer.distance(at - last)
        last = at
        if bits <= 8:
            writer.bits(color, bits)
        elif (place := places.get(color)) is not None:
            writer.bits(0x80 | place, 8)
            colors.use(place)
        else:
            writer.bits(color >> (bits == 15), bits + 1)
            place = colors.older[colors.newest]
            if places.get(colors.colors[place]) == place:
                del places[colors.colors[place]]
            places[color] = colors.add(color)

        x, row = at % width, at - at % width
        path = False
        if bits == 16 and color == 0 and not black_paths:
            row = size
        while (row := row + width) < size:
            for step, code, count in STEPS:  # noqa: B007
                below = row + x + step
                if 0 <= x + step < width and needed[below] and pixels[below] == color:
                    break
            else:
                break
            if not path:
                writer.bits(1, 1)
                path = True
            writer.bits(code, count)
            needed[below] = False
            x += step
        writer.bits(0, 3 if path else 1)
        at = needed.find(1, at + 1)
    writer.distance(size - last)
    return header + writer.data()
