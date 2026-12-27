"""
Read and write audio samples. The .aiff files are editable, and the SDK encoder compresses them to
.aifc files.

Both formats consist of chunks, each with a four-letter ID and a size:

    COMM    number of samples and sample rate
    SSND    sample data
    MARK    named positions (the start and end of the loop)
    INST    instrument settings (only used to define the loop between those markers)
    APPL    ADPCM codebook, or the loop and its decoder state (.aifc only)
"""

import struct
from collections.abc import Iterator
from pathlib import Path

from tools.shared.errors import AssetError
from tools.shared.sound.ctl import BOOK, LOOP, SAMPLE_RATE, Loop, Sample

BASE_NOTE = 60
FORWARD = 1

# The SDK stores its data in APPL chunks, identified by an application name (a Pascal string).
# read_chunks() returns those chunks under these names.
CODES = b"stoc\x0bVADPCMCODES"
LOOPS = b"stoc\x0bVADPCMLOOPS"

# Headers that precede the data in the chunks
CODES_HEADER = struct.Struct(">3h")  # Version, order, number of predictors
LOOPS_HEADER = struct.Struct(">2h")  # Version, number of loops
SSND_HEADER = struct.Struct(">2I")  # Offset and block size, both 0

FORM_HEADER = struct.Struct(">4sI4s")  # "FORM", size, type
CHUNK_HEADER = struct.Struct(">4sI")  # ID, size
COMM = struct.Struct(">hIh10s")  # Channels, number of samples, bits per sample, sample rate

REQUIRED_CHUNKS = {b"COMM", b"SSND", CODES}
MIN_CHUNK_SIZES = {
    b"COMM": COMM.size,
    b"SSND": SSND_HEADER.size,
    CODES: CODES_HEADER.size,
    LOOPS: LOOPS_HEADER.size + LOOP.size,
}


def extended(value: int) -> bytes:
    """Encode an integer from 1 to 2**64 - 1 as an IEEE 754 80-bit extended-precision float."""
    if value <= 0 or value.bit_length() > 64:
        raise ValueError(f"{value} is not from 1 to 2**64 - 1")
    # The significand is normalized to 64 bits with an explicit leading 1. The exponent of that
    # bit is stored with a bias of 0x3FFF.
    bits = value.bit_length()
    exponent = 0x3FFF + bits - 1
    significand = value << (64 - bits)
    return struct.pack(">HQ", exponent, significand)


def aiff(samples: bytes, loop: Loop | None) -> bytes:
    """Create a mono 16-bit .aiff file from big-endian samples."""
    format_data = COMM.pack(1, len(samples) // 2, 16, extended(SAMPLE_RATE))
    chunks = [chunk(b"COMM", format_data)]

    if loop:
        start = struct.pack(">hI6p", 1, loop.start, b"start")
        end = struct.pack(">hI4p", 2, loop.end, b"end")
        chunks.append(chunk(b"MARK", struct.pack(">h", 2) + start + end))

        # Base note, detune, note range, velocity range, gain
        notes = struct.pack(">6bh", BASE_NOTE, 0, 0, 127, 1, 127, 0)
        # Play mode, and the IDs of the start and end markers
        sustain_loop = struct.pack(">3h", FORWARD, 1, 2)
        release_loop = bytes(6)
        chunks.append(chunk(b"INST", notes + sustain_loop + release_loop))

    chunks.append(chunk(b"SSND", SSND_HEADER.pack(0, 0) + samples))
    return chunk(b"FORM", b"AIFF" + b"".join(chunks))


def chunk(name: bytes, content: bytes) -> bytes:
    """Create a chunk. The size excludes the padding byte of odd-length data."""
    padding = bytes(len(content) % 2)
    return CHUNK_HEADER.pack(name, len(content)) + content + padding


def read_aifc(path: Path) -> Sample:
    data = path.read_bytes()
    if data[:4] != b"FORM" or data[8:12] != b"AIFC":
        raise AssetError(f"{path}: not an AIFF-C file")
    chunks = dict(read_chunks(path, data))
    if missing := REQUIRED_CHUNKS - chunks.keys():
        names = ", ".join(sorted(chunk_name(name) for name in missing))
        raise AssetError(f"{path}: missing chunk: {names}")

    _, sample_count, _, rate = COMM.unpack_from(chunks[b"COMM"])
    if rate != extended(SAMPLE_RATE):
        raise AssetError(f"{path.stem}.aiff: the sample rate must be {SAMPLE_RATE} Hz")

    codes = chunks[CODES]
    _, order, predictors = CODES_HEADER.unpack_from(codes)
    book = BOOK.pack(order, predictors) + codes[CODES_HEADER.size :]

    loop = None
    if LOOPS in chunks:
        loop = chunks[LOOPS][LOOPS_HEADER.size :]
        start, end, _ = LOOP.unpack_from(loop)
        if not start < end <= sample_count:
            raise AssetError(
                f"{path.stem}.aiff: invalid loop from {start} to {end} "
                f"(the file has {sample_count} samples)"
            )

    frames = chunks[b"SSND"][SSND_HEADER.size :]
    return Sample(frames, book, loop)


def read_chunks(path: Path, data: bytes) -> Iterator[tuple[bytes, bytes]]:
    offset = FORM_HEADER.size
    while offset < len(data):
        if offset + CHUNK_HEADER.size > len(data):
            raise AssetError(f"{path}: the file is truncated")
        name, size = CHUNK_HEADER.unpack_from(data, offset)
        offset += CHUNK_HEADER.size
        content = data[offset : offset + size]
        if len(content) < size:
            raise AssetError(f"{path}: the file is truncated")
        offset += size + size % 2

        for application in (CODES, LOOPS):
            if content.startswith(application):
                name = application
                content = content.removeprefix(application)
        if len(content) < MIN_CHUNK_SIZES.get(name, 0):
            raise AssetError(f"{path}: chunk {chunk_name(name)} is too short")
        yield name, content


def chunk_name(name: bytes) -> str:
    """Format a chunk's ID, or an APPL chunk's application name, for messages."""
    return name.removeprefix(b"stoc\x0b").decode("ascii", errors="replace")
