"""
Read and write sound banks. The .tbl file contains the ADPCM frames of all samples, and the .ctl
file describes them.

The .ctl file consists of the following N64 audio library structs, which reference each other by
offset:

    file          ALBankFile      single bank
    bank          ALBank          instruments
    instrument    ALInstrument    always a single sound
    sound         ALSound         sample, envelope, and keymap
    sample        ALWaveTable     frame position, loop, and codebook
    book          ALADPCMBook     ADPCM predictor coefficients

All sounds share the same envelope and keymap, since the game does not use them.
"""

import struct
from dataclasses import dataclass
from typing import NamedTuple

from tools.shared.binary import FILE_ALIGN, pad_to

MAGIC = 0x4231

FILE = struct.Struct(">2hI")  # Magic, number of banks, bank
BANK = struct.Struct(">h2xi4x")  # Number of instruments, sample rate (instrument offsets follow)
INSTRUMENT = struct.Struct(">4B8xhhI")  # Volume, pan, priority, flags, bend range, 1, sound
SOUND = struct.Struct(">3I2B2x")  # Envelope, keymap, sample, pan, volume
SAMPLE = struct.Struct(">Ii4x2I")  # Start, size, loop, book
LOOP = struct.Struct(">3I")  # Start, end, count (the decoder state follows)
BOOK = struct.Struct(">2i")  # Order, predictors (the coefficients follow)

ENVELOPE = struct.pack(">3i2B", 0, 0, 0, 127, 127)
KEYMAP = struct.pack(">5Bb", 1, 127, 0, 127, 60, 0)
VOLUME, PAN, PRIORITY, BEND_RANGE = 127, 64, 5, 200

SAMPLE_RATE = 44100
ORDER, PREDICTORS = 2, 4
BOOK_SIZE = 8 * ORDER * PREDICTORS

STRUCT_ALIGN = 8


@dataclass(frozen=True)
class Loop:
    start: int
    end: int
    count: int


class Sample(NamedTuple):
    """An encoded sample to be added to a bank."""

    data: bytes
    book: bytes
    loop: bytes | None


def write_bank(samples: list[Sample], numbers: list[int]) -> tuple[bytes, bytes]:
    """Build the .ctl and .tbl files. The numbers are the sample indices of the instruments."""
    writer = Writer()
    envelope = writer.add(ENVELOPE)
    keymap = writer.add(KEYMAP)

    instruments = []
    sample_offsets: dict[int, int] = {}
    for number in numbers:
        # Each sound precedes the sample it references
        sound = writer.add(bytes(SOUND.size))
        if number not in sample_offsets:
            sample_offsets[number] = writer.add_sample(samples[number])
        writer.put(sound, SOUND.pack(envelope, keymap, sample_offsets[number], PAN, VOLUME))

        instrument = INSTRUMENT.pack(VOLUME, PAN, PRIORITY, 0, BEND_RANGE, 1, sound)
        instruments.append(writer.add_list(instrument))

    offsets = struct.pack(f">{len(instruments)}I", *instruments)
    bank = writer.add_list(BANK.pack(len(instruments), SAMPLE_RATE) + offsets)
    writer.put(0, FILE.pack(MAGIC, 1, bank))
    return pad_to(writer.ctl, FILE_ALIGN), pad_to(writer.tbl, FILE_ALIGN)


class Writer:
    def __init__(self) -> None:
        self.ctl = bytearray(FILE.size)
        self.tbl = bytearray()

    def add(self, data: bytes) -> int:
        """Append a struct to the .ctl data and return its offset."""
        offset = len(self.ctl)
        self.ctl += pad_to(data, STRUCT_ALIGN)
        return offset

    def add_list(self, data: bytes) -> int:
        """Append a struct that ends with an array, plus 4 padding bytes (as in the original)."""
        return self.add(data + bytes(4))

    def put(self, offset: int, data: bytes) -> None:
        self.ctl[offset : offset + len(data)] = data

    def add_sample(self, sample: Sample) -> int:
        start = len(self.tbl)
        frames = pad_to(sample.data, 2)
        self.tbl += pad_to(frames, 8)

        offset = self.add(bytes(SAMPLE.size))
        loop = self.add(sample.loop) if sample.loop else 0
        book = self.add_list(sample.book)
        self.put(offset, SAMPLE.pack(start, len(frames), loop, book))
        return offset


class Wave(NamedTuple):
    """A sample description read from a .ctl file."""

    start: int
    size: int
    loop: Loop | None
    book: tuple[int, ...]


def read_waves(ctl: bytes) -> list[Wave]:
    """Return the sample of each instrument."""
    _, _, bank = FILE.unpack_from(ctl)
    count, _ = BANK.unpack_from(ctl, bank)
    instruments = struct.unpack_from(f">{count}I", ctl, bank + BANK.size)
    return [read_wave(ctl, instrument) for instrument in instruments]


def read_wave(ctl: bytes, instrument: int) -> Wave:
    *_, sound = INSTRUMENT.unpack_from(ctl, instrument)
    _, _, sample, _, _ = SOUND.unpack_from(ctl, sound)
    start, size, loop_offset, book_offset = SAMPLE.unpack_from(ctl, sample)
    loop = Loop(*LOOP.unpack_from(ctl, loop_offset)) if loop_offset else None
    book = struct.unpack_from(f">{BOOK_SIZE}h", ctl, book_offset + BOOK.size)
    return Wave(start, size, loop, book)
