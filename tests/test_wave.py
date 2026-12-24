import struct

import pytest

from tools.assets.symbol_files import Symbol
from tools.assets.wave.kinds import Kind
from tools.assets.wave.scan import WaveData, WaveScan

START = 0x08000000
KEYS = bytes(4)
FRAMES = 10


def scan(data: bytes, symbols: dict[int, Symbol] | None = None) -> WaveScan:
    return WaveScan(WaveData(START, data), symbols or {})


def with_header(items: bytes, count: int) -> bytes:
    return KEYS + items + struct.pack(">3I", count << 8 | FRAMES, START, START + len(KEYS))


@pytest.mark.parametrize(("count", "halves"), [(2, 2), (1, 2), (1, 4), (3, 12)])
def test_hit_header(count: int, halves: int) -> None:
    data = with_header(bytes(2 * halves), count)
    assert list(scan(data).headers) == [START + len(data) - 12]


@pytest.mark.parametrize(
    ("items", "count"),
    [(bytes(8), 6911), (bytes(12), 2), (bytes.fromhex("B0000001"), 1)],
    ids=["too many", "neither one nor four tracks each", "padding that is not zero"],
)
def test_no_hit_header(items: bytes, count: int) -> None:
    assert not scan(with_header(items, count)).headers


def test_display_list_without_a_name() -> None:
    vertices = bytes(Kind.VERTICES.size)
    display_list = struct.pack(">4I", 0x0400040F, START, 0xB8000000, 0)
    anim = START + len(vertices + display_list)
    symbols = {anim: Symbol("g_test_anim", "anim")}
    regions = scan(vertices + display_list + struct.pack(">3I", 0x80000000, 0, 0), symbols).regions
    assert regions[START].kind is Kind.VERTICES
    assert regions[START + len(vertices)].kind is Kind.DISPLAY_LIST
