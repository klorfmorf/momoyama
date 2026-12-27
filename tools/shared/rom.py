import argparse
import struct
from collections.abc import Collection
from itertools import pairwise
from pathlib import Path

import lzkn64

from tools.shared.binary import pad_to
from tools.shared.checksum import fix_checksum
from tools.shared.command_line import errors_to_exit
from tools.shared.errors import AssetError

SIGNATURE = b"Nisitenma-Ichigo"
COMPRESSED = 0x80000000  # Flag in a table entry
SIZE = struct.Struct(
    ">I"
)  # Compressed size (including this field) at the start of a compressed file


class FileTable:
    """
    The file table, which follows SIGNATURE and is terminated by 0.

    Each entry is a file offset. The last entry is the end of the last file.
    """

    def __init__(self, rom: bytes) -> None:
        signature = rom.find(SIGNATURE)
        if signature < 0:
            raise AssetError("rom: file table not found")
        self.position = signature + len(SIGNATURE)

        # iter_unpack() requires a multiple of the word size
        words_end = self.position + ((len(rom) - self.position) // 4 * 4)
        self.entries: list[int] = []
        for (entry,) in struct.iter_unpack(">I", rom[self.position : words_end]):
            if entry == 0:
                break
            self.entries.append(entry)

        self.offsets = [entry & ~COMPRESSED for entry in self.entries]
        is_sorted = self.offsets == sorted(self.offsets)
        if len(self.offsets) < 2 or not is_sorted or self.offsets[-1] > len(rom):
            raise AssetError("rom: the file table is invalid")
        # rebuild() overwrites the table in place
        if self.offsets[0] < self.position + (4 * len(self.entries)):
            raise AssetError("rom: the file table overlaps the first file")


def rebuild(
    rom: bytes, table: FileTable, contents: list[bytes], compressed: list[bool]
) -> bytearray:
    """Replace a ROM's files and update the file table."""
    out = bytearray(rom[: table.offsets[0]])
    entries = []
    for data, is_compressed in zip(contents, compressed, strict=True):
        flag = COMPRESSED if is_compressed else 0
        entries.append(len(out) | flag)
        out += data
    entries.append(len(out))
    struct.pack_into(f">{len(entries)}I", out, table.position, *entries)

    # Cartridge ROM sizes are powers of two, so pad to the next power of two
    size = 1 << (len(out) - 1).bit_length()
    return out.ljust(size, b"\0")


def decompress_file(data: bytes, number: int) -> bytes:
    if len(data) < SIZE.size:
        raise AssetError(f"rom: compressed file {number} is too short")
    (size,) = SIZE.unpack_from(data)
    if not SIZE.size <= size <= len(data):
        raise AssetError(f"rom: compressed file {number} has an invalid size, 0x{size:X}")
    try:
        return bytes(lzkn64.decompress(data[:size]))
    except ValueError as error:
        raise AssetError(f"rom: file {number}: {error}") from error


def decompress(rom: bytes) -> bytearray:
    table = FileTable(rom)
    contents = []
    # The last entry only marks the end of the last file
    files = zip(table.entries[:-1], pairwise(table.offsets), strict=True)
    for number, (entry, (start, end)) in enumerate(files, start=1):
        data = rom[start:end]
        if entry & COMPRESSED:
            data = decompress_file(data, number)
        contents.append(data)
    return rebuild(rom, table, contents, [False] * len(contents))


def compress(rom: bytes, raw: Collection[int] = ()) -> bytearray:
    """Compress all files except empty files and those whose number (starting at 1) is in raw."""
    table = FileTable(rom)
    contents = []
    compressed = []
    for number, (start, end) in enumerate(pairwise(table.offsets), start=1):
        data = rom[start:end]
        is_compressed = start < end and number not in raw
        if is_compressed:
            data = pad_to(lzkn64.compress(data), 2)
        contents.append(data)
        compressed.append(is_compressed)
    return rebuild(rom, table, contents, compressed)


def main() -> None:
    parser = argparse.ArgumentParser(description="Compress or decompress a ROM's files.")
    parser.add_argument("action", choices=("decompress", "compress"))
    parser.add_argument("input", type=Path, help="input ROM")
    parser.add_argument("output", type=Path, help="output ROM")
    parser.add_argument(
        "--raw",
        type=int,
        nargs="*",
        default=[],
        help="numbers of the files to store uncompressed",
    )
    args = parser.parse_args()
    with errors_to_exit():
        rom = args.input.read_bytes()
        out = decompress(rom) if args.action == "decompress" else compress(rom, args.raw)
        fix_checksum(out)
        args.output.write_bytes(out)


if __name__ == "__main__":
    main()
