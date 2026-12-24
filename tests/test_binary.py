from array import array
from pathlib import Path

import pytest

from tools.assets.errors import AssetError
from tools.assets.symbol_files import Flaw
from tools.assets.texture import pic, raw
from tools.assets.texture.compile import compile_texture
from tools.assets.texture.image import NO_PALETTE, Image, buffer_size, format_of
from tools.assets.texture.png_file import from_png, to_png
from tools.assets.texture.sizes import png_size

WIDTH, HEIGHT = 16, 12


def pattern(colors: list[int]) -> "array[int]":
    return array("H", (colors[(x + y // 2) // 5 % len(colors)] for y in range(HEIGHT) for x in range(WIDTH)))


IMAGES = {
    "C8_test": Image(8, 0, WIDTH, HEIGHT, pattern([0, 1, 2]), [0, 0xF801, 0x07C1] + [0] * 253),
    "C4_test": Image(4, 0, WIDTH, HEIGHT, pattern([0, 1, 2]), [0, 0xF801, 0x07C1] + [0] * 13),
    "I8_test": Image(8, NO_PALETTE, WIDTH, HEIGHT, pattern([0, 7, 255]), []),
    "I4_test": Image(4, NO_PALETTE, WIDTH, HEIGHT, pattern([0, 7, 15]), []),
    "test_15": Image(15, 0, WIDTH, HEIGHT, pattern([0, 0xF801, 0x07C1]), []),
    "test_16": Image(16, 0, WIDTH, HEIGHT, pattern([0, 1, 0xF801, 0x07C1]), []),
}


@pytest.mark.parametrize("name", IMAGES)
def test_pic_round_trip(name: str) -> None:
    image = IMAGES[name]
    assert pic.decode(pic.encode(image)) == image


@pytest.mark.parametrize("name", IMAGES)
def test_png_round_trip(name: str) -> None:
    image = IMAGES[name]
    assert from_png(to_png(image), f"{name}.png") == image


@pytest.mark.parametrize("name", ["C8_test", "C4_test", "I8_test", "I4_test"])
def test_raw_round_trip(name: str) -> None:
    image = IMAGES[name]
    assert raw.decode(raw.encode(image), name, WIDTH, HEIGHT) == image


def test_texture_of_the_wrong_format(tmp_path: Path) -> None:
    path = tmp_path / "C8_test.png"
    path.write_bytes(to_png(IMAGES["test_15"]))
    with pytest.raises(AssetError, match=r"C8_test\.png: error: C8_ needs a PNG with a palette"):
        compile_texture(path)


@pytest.mark.parametrize(
    ("name", "flaw", "place"), [("C4_test", Flaw.STRAY_END, 96), ("I4_test", Flaw.END_IN_FRONT, 0)]
)
def test_raw_flaws(name: str, flaw: Flaw, place: int) -> None:
    image = IMAGES[name]
    right = raw.encode(image)
    data = raw.encode(image, flaw)
    assert data == right[:place] + raw.DISPLAY_LIST_END + right[place:]
    assert raw.decode(data, name, WIDTH, HEIGHT, flaw) == image
    with pytest.raises(AssetError, match="there is no flaw"):
        raw.decode(right, name, WIDTH, HEIGHT, flaw)


def test_black_paths_only_change_transparent_pixels_on_a_path() -> None:
    image = IMAGES["test_16"]
    assert pic.encode(image, black_paths=True) != pic.encode(image)
    assert pic.encode(IMAGES["test_15"], black_paths=True) == pic.encode(IMAGES["test_15"])


def test_flaw_of_the_wrong_kind(tmp_path: Path) -> None:
    path = tmp_path / "test.png"
    path.write_bytes(to_png(IMAGES["test_15"]))
    with pytest.raises(AssetError, match="stray_end is no flaw of a PIC"):
        compile_texture(path, Flaw.STRAY_END)


@pytest.mark.parametrize("name", IMAGES)
def test_format_in_the_name(name: str) -> None:
    fits = [
        other for other in ("C8_a", "C4_a", "C4A_a", "I8_a", "I4_a", "a") if IMAGES[name].has_format(format_of(other))
    ]
    assert fits == {"C4_test": ["C4_a", "C4A_a"]}.get(name, ["a" if name.startswith("test") else f"{name[:3]}a"])


@pytest.mark.parametrize(
    ("name", "width", "size"),
    [
        ("C8_test", 16, 16 * 12 + 512),
        ("C4_test", 16, 8 * 12 + 32),
        ("I4_test", 16, 8 * 12),
        ("test", 16, 32 * 12),
        ("C4_test", 137, 72 * 12 + 32),
        ("test", 221, 448 * 12),
    ],
)
def test_buffer_size(name: str, width: int, size: int) -> None:
    assert buffer_size(name, width, 12) == size


@pytest.mark.parametrize("name", IMAGES)
def test_textures_end_by_themselves(name: str) -> None:
    image = IMAGES[name]
    assert pic.decode(pic.encode(image) + b"PIC and more") == image
    if name.startswith(("C", "I")):
        assert raw.decode(raw.encode(image) + b"more", name, WIDTH, HEIGHT) == image


def test_png_size(tmp_path: Path) -> None:
    path = tmp_path / "test.png"
    path.write_bytes(to_png(IMAGES["test_15"]))
    assert png_size(path) == (WIDTH, HEIGHT)
    path.write_bytes(b"GIF89a")
    with pytest.raises(AssetError, match="this is no PNG"):
        png_size(path)


def test_cut_off_pic() -> None:
    with pytest.raises(AssetError, match="the file ends too early"):
        pic.decode(pic.encode(IMAGES["C8_test"])[:-8])
