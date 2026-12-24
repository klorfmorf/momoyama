import re
from collections.abc import Callable
from pathlib import Path

import pytest

from tools.assets.anim.compile import compile_animation
from tools.assets.anim.keys import compress, decompress
from tools.assets.anim.script import MATRICES, content_lines, parse
from tools.assets.errors import SourceError

ANIMATION = """\
animation g_test_walk frames 4
joint 2 none
    joint 0 g_body_dl
        scale 256 300 256
        rotate y 0 10 1020 1000
        move x -5 -6 -7 -8
        billboard x y
        joint 3 copy g_hat_dl
            move 5000 0 0
    joint 1 marker 2

animation g_test_flag frames 4 flat
joint 4 lookat g_flag_dl
    rotate y 0 10 1020 1000"""

HIT = """\
hit g_test_hit frames 3
sphere
    radius 256 300 400
    move 0 10 -32
sphere
    radius 512"""

SOUND = """\
sound g_test_se frames 3 no_keys
track 0
track 2049"""


type Source = Callable[[str], Path]


@pytest.fixture
def source(tmp_path: Path) -> Source:
    def write(text: str) -> Path:
        path = tmp_path / "test.anim"
        path.write_text(text, encoding="utf-8")
        return path

    return write


def definition(name: str, code: str) -> str:
    match = re.search(rf"\b{name}\[\] = {{\n(.*?)\n}};", code, re.S)
    assert match
    return match[1]


def joints(code: str) -> list[str]:
    return [line.strip(" {},") for line in definition("joints", code).splitlines()]


@pytest.mark.parametrize("text", [ANIMATION, HIT, SOUND], ids=["animation", "hit", "sound"])
def test_round_trip(source: Source, text: str) -> None:
    assert "\n".join(content_lines(parse(source(text)))) == text


def test_animation(source: Source) -> None:
    code = compile_animation(source(ANIMATION))
    body, marker, root, hat, flag = joints(code)
    assert body.startswith("(unsigned int)g_body_dl, 3, 1, 0xB100, 0xB12C, 0xB100, 0xF000, 0x4000, 0xB000, 0x0007,")
    assert marker.startswith("ANIME_NO_MODEL | 0x20, 0, 0,")
    assert root.startswith("0, -2, 0,")
    assert hat.startswith("(unsigned int)g_hat_dl + ANIME_GLIST_COPY, 0, 0,")
    assert flag.startswith("(unsigned int)g_flag_dl + ANIME_GLIST_LOOKAT, 0, 0,")
    assert ", 0x0000, " in flag
    assert re.search(r", 0x80\w\w, 0xB000, 0xB000$", hat)
    assert "&joints[2]," in definition("g_test_walk", code)
    assert "FLAT_ANIM_HEADER(1, 4)" in definition("g_test_flag", code)


def test_joint_without_a_number_is_last(source: Source) -> None:
    text = ANIMATION.replace("joint 0 g_body_dl", "joint g_body_dl")
    assert joints(compile_animation(source(text)))[-1].startswith("(unsigned int)g_body_dl, -2, -4,")


def test_removed_joint(source: Source) -> None:
    code = compile_animation(source(ANIMATION.replace("    joint 1 marker 2\n", "")))
    assert len(joints(code)) == 4
    assert joints(code)[0].startswith("(unsigned int)g_body_dl, 2, 0,")


def test_hit_and_sound(source: Source) -> None:
    hit = compile_animation(source(HIT))
    assert definition("items", hit).split() == [
        *("0x0000,", "0xB000,", "0xB00A,", "0xAFE0,"),
        *("0xB200,", "0xB000,", "0xB000,", "0xB000,"),
    ]
    assert "HIT_HEADER(2, 3)" in hit
    sound = compile_animation(source(SOUND))
    assert "_keys" not in sound
    assert "0xB000, 0xB801," in sound


@pytest.mark.parametrize(
    ("text", "error"),
    [
        ("joint none", "test.anim:1: error: the file starts with"),
        ("animation g_a frames 3\njoint none\n    move x 1 2", "test.anim:3: error: there are 2 values for 3 frames"),
        ("animation g_a frames 3\njoint none\n    rotat 1 2 3", "test.anim:3: error: .*rotate"),
        ("animation g_a frames 3\njoint none\n   move 1 2 3", "test.anim:3: error: a line starts with"),
        ("animation g_a frames 3\njoint none\nmove 1 2 3", "test.anim:3: error: 'move' is unknown here"),
        ("animation g_a frames 3\njoint none\n        joint none", "test.anim:3: error: the joint is too far"),
        ("animation g_a frames 3\njoint 1 none\njoint 1 none", "test.anim:3: error: there is a joint 1 already"),
        ("animation g_a frames 3\njoint none\n    move x 1\n    move x 2", "test.anim:4: error: move x is there twice"),
        ("animation g_a frames 2 no_keys\njoint none\n    move x 1 2", "no_keys is only for"),
        ("hit g_a frames 2", "g_a has nothing in it"),
        ("", "there is no animation"),
    ],
)
def test_errors(source: Source, text: str, error: str) -> None:
    with pytest.raises(SourceError) as raised:
        compile_animation(source(text))
    assert re.search(error, str(raised.value))


def nested(joints: int, options: str = "") -> str:
    return "\n".join([f"animation g_a frames 1{options}", *(f"{'    ' * depth}joint none" for depth in range(joints))])


def test_depth(source: Source) -> None:
    compile_animation(source(nested(MATRICES)))
    compile_animation(source(nested(MATRICES + 1, " flat")))
    for text in (nested(MATRICES + 1), nested(MATRICES) + "\n" + "    " * MATRICES + "billboard x"):
        with pytest.raises(SourceError, match="too many joints"):
            compile_animation(source(text))


@pytest.mark.parametrize(
    ("values", "keys"),
    [
        ([5, 6, 7], "00 05 06 07"),
        ([5] * 3 + [0x105] * 2, "79 05 40 05 05"),
        ([5] * 3, "00 05 05 05"),
        ([7, 0, 0], "00 07 00 00"),
        ([7, 0, 0, 0], "01 07 78 00"),
        ([7, 6, 0], "00 07 06 00"),
        ([0x200, 0x500, 0x900], "F0 02 00 05 00 09 00"),
        ([0xFFFF, 0, 0xFFFF], "21 FF 41 00 20 FF"),
        ([0x1388], "60 13 88"),
        ([1, 2] * 16, "00" + " 01 02" * 16),
        ([1, 2] * 16 + [3] * 4, "1F" + " 01 02" * 15 + " 01 01 02 78 03"),
    ],
)
def test_compress(values: list[int], keys: str) -> None:
    data = compress(values)
    assert data == bytes.fromhex(keys)
    assert decompress(data, 0, len(values)) == (values, len(data))
