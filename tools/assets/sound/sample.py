import struct
import subprocess
import tempfile
from dataclasses import dataclass
from typing import NamedTuple

from tools.assets.errors import AssetError
from tools.assets.generated import to_bytes
from tools.assets.paths import ROOT

UNDO = ROOT / "build/tools/vadpcm_undo"

FRAME_BYTES = 9
ORDER, PREDICTORS = 2, 4
BOOK_LINES = ORDER * PREDICTORS

SAMPLE_RATE = 44100
FOREVER = 0xFFFFFFFF
FORWARD = 1
BASE_NOTE = 60


@dataclass(frozen=True)
class Loop:
    start: int
    end: int
    count: int


class Sample(NamedTuple):
    frames: bytes
    loop: Loop | None
    book: tuple[int, ...]


def sample_files(sample: Sample) -> tuple[bytes, bytes]:
    data, loop, values = sample
    rows = [" ".join(f"{value:5}" for value in values[i : i + 8]) for i in range(0, len(values), 8)]
    table = to_bytes([str(ORDER), str(PREDICTORS), *rows])
    frames = data[: len(data) // FRAME_BYTES * FRAME_BYTES]
    with tempfile.NamedTemporaryFile(suffix=".table") as file:
        file.write(table)
        file.flush()
        result = subprocess.run([UNDO, file.name], input=frames, capture_output=True, check=False)
    if result.returncode:
        raise AssetError(result.stderr.decode().strip())
    if loop and loop.count != FOREVER:
        raise AssetError("a loop has an end")
    return aiff(result.stdout, loop), table


def aiff(samples: bytes, loop: Loop | None) -> bytes:
    def chunk(name: bytes, content: bytes) -> bytes:
        return name + struct.pack(">I", len(content)) + content + bytes(len(content) % 2)

    chunks = [chunk(b"COMM", struct.pack(">hIh", 1, len(samples) // 2, 16) + extended(SAMPLE_RATE))]
    if loop:
        markers = struct.pack(">hI6p", 1, loop.start, b"start") + struct.pack(">hI4p", 2, loop.end, b"end")
        chunks.append(chunk(b"MARK", struct.pack(">h", 2) + markers))
        notes = struct.pack(">6bh", BASE_NOTE, 0, 0, 127, 1, 127, 0)
        chunks.append(chunk(b"INST", notes + struct.pack(">6h", FORWARD, 1, 2, 0, 0, 0)))
    chunks.append(chunk(b"SSND", bytes(8) + samples))
    return chunk(b"FORM", b"AIFF" + b"".join(chunks))


def extended(value: int) -> bytes:
    bits = value.bit_length()
    return struct.pack(">HQ", 0x3FFE + bits, value << 64 - bits)
