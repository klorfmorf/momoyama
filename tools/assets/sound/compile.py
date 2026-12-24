import struct
from pathlib import Path
from typing import NamedTuple

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.sound.banks import PATH, sound_list
from tools.assets.sound.sample import SAMPLE_RATE, extended
from tools.assets.text import look_up

MAGIC = 0x4231
FILE_ALIGN = 16

ENVELOPE = struct.pack(">3i2B", 0, 0, 0, 127, 127)
KEYMAP = struct.pack(">5Bb", 1, 127, 0, 127, 60, 0)
VOLUME, PAN, PRIORITY, BEND_RANGE = 127, 64, 5, 200

CODES = b"stoc\x0bVADPCMCODES"
LOOPS = b"stoc\x0bVADPCMLOOPS"
LOOP = struct.Struct(">3I")


class Sample(NamedTuple):
    data: bytes
    book: bytes
    loop: bytes | None


def read_aifc(path: Path) -> Sample:
    data = path.read_bytes()
    if data[:4] != b"FORM" or data[8:12] != b"AIFC":
        raise AssetError(f"{path} is no .aifc")
    chunks: dict[bytes, bytes] = {}
    position = 12
    while position < len(data):
        name = data[position : position + 4]
        size = int.from_bytes(data[position + 4 : position + 8], "big")
        content = data[position + 8 : position + 8 + size]
        position += 8 + size + size % 2
        chunks[next((code for code in (CODES, LOOPS) if content.startswith(code)), name)] = content
    if missing := {b"COMM", b"SSND", CODES} - chunks.keys():
        raise AssetError(f"{path} has no {b', '.join(sorted(missing)).decode()}")

    if chunks[b"COMM"][8:18] != extended(SAMPLE_RATE):
        raise AssetError(f"{path.stem}.aiff: the game plays samples with {SAMPLE_RATE} Hz, and this has another rate")
    _, order, predictors = struct.unpack_from(">3h", chunks[CODES], len(CODES))
    book = struct.pack(">2i", order, predictors) + chunks[CODES][len(CODES) + 6 :]
    loop = chunks[LOOPS][len(LOOPS) + 4 :] if LOOPS in chunks else None
    if loop:
        (count,) = struct.unpack_from(">I", chunks[b"COMM"], 2)
        start, end, _ = LOOP.unpack_from(loop)
        if not start < end <= count:
            raise AssetError(f"{path.stem}.aiff: the loop is from {start} to {end}, but there are {count} samples")
    return Sample(chunks[b"SSND"][8:], book, loop)


class Writer:
    def __init__(self) -> None:
        self.ctl = bytearray(8)
        self.tbl = bytearray()

    def add(self, data: bytes) -> int:
        place = len(self.ctl)
        self.ctl += data + bytes(-len(data) % 8)
        return place

    def add_list(self, data: bytes) -> int:
        return self.add(data + bytes(4))

    def add_sample(self, sample: Sample) -> int:
        base = len(self.tbl)
        self.tbl += sample.data + bytes(len(sample.data) % 2)
        size = len(self.tbl) - base
        self.tbl += bytes(-len(self.tbl) % 8)
        place = self.add(bytes(20))
        loop = self.add(sample.loop) if sample.loop else 0
        book = self.add_list(sample.book)
        self.ctl[place : place + 20] = struct.pack(">Ii4x2I", base, size, loop, book)
        return place

    def finish(self, bank: int) -> tuple[bytes, bytes]:
        self.ctl[:8] = struct.pack(">2hI", MAGIC, 1, bank)
        return padded(self.ctl), padded(self.tbl)


def write_bank(samples: list[Sample], numbers: list[int]) -> tuple[bytes, bytes]:
    writer = Writer()
    envelope = writer.add(ENVELOPE)
    keymap = writer.add(KEYMAP)
    places: dict[int, int] = {}
    instruments = []
    for number in numbers:
        sound = writer.add(bytes(16))
        if number not in places:
            places[number] = writer.add_sample(samples[number])
        writer.ctl[sound : sound + 16] = struct.pack(">3I3Bx", envelope, keymap, places[number], PAN, VOLUME, 0)
        instruments.append(
            writer.add_list(struct.pack(">12B2hI", VOLUME, PAN, PRIORITY, *bytes(9), BEND_RANGE, 1, sound))
        )
    count = len(instruments)
    bank = writer.add_list(struct.pack(f">h2xi{1 + count}I", count, SAMPLE_RATE, 0, *instruments))
    return writer.finish(bank)


def padded(data: bytearray) -> bytes:
    return bytes(data) + bytes(-len(data) % FILE_ALIGN)


def compile_bank(name: str, folder: Path) -> tuple[bytes, bytes]:
    bank = look_up(name, sound_list().banks, "bank")
    owners = {instrument.name: number for number, instrument in enumerate(bank.samples)}
    samples = [read_aifc(folder / f"{owner}.aifc") for owner in owners]
    return write_bank(samples, [owners[instrument.sample] for instrument in bank.instruments])


def main() -> None:
    parser = make_parser("Compile a sound bank to .ctl and .tbl files.")
    parser.add_argument("bank", help=f"its name in {PATH.name}")
    parser.add_argument("folder", type=Path, help="where the .aifc of its samples are")
    parser.add_argument("ctl", type=Path)
    parser.add_argument("tbl", type=Path)
    args = parser.parse_args()
    with errors_to_exit():
        ctl, tbl = compile_bank(args.bank, args.folder)
        args.ctl.write_bytes(ctl)
        args.tbl.write_bytes(tbl)


if __name__ == "__main__":
    main()
