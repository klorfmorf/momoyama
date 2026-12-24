import argparse
import struct
from itertools import pairwise
from pathlib import Path

import lzkn64

from tools.assets.file_list import files
from tools.build.checksum import fix_checksum

SIGNATURE = b"Nisitenma-Ichigo"
COMPRESSED = 0x80000000


class FileTable:
    def __init__(self, rom: bytes) -> None:
        signature = rom.find(SIGNATURE)
        if signature < 0:
            raise SystemExit("rom: the ROM has no table of the files")
        self.position = signature + len(SIGNATURE)
        self.entries: list[int] = []
        for (entry,) in struct.iter_unpack(">I", rom[self.position : len(rom) & ~3]):
            if entry == 0:
                break
            self.entries.append(entry)
        self.offsets = [entry & ~COMPRESSED for entry in self.entries]
        if len(self.offsets) < 2 or self.offsets != sorted(self.offsets) or self.offsets[-1] > len(rom):
            raise SystemExit("rom: the table of the files is damaged")


def rebuild(rom: bytes, table: FileTable, contents: list[bytes], compressed: list[bool]) -> bytearray:
    out = bytearray(rom[: table.offsets[0]])
    entries = []
    for data, is_compressed in zip(contents, compressed, strict=True):
        entries.append(len(out) | (COMPRESSED if is_compressed else 0))
        out += data
    entries.append(len(out))
    struct.pack_into(f">{len(entries)}I", out, table.position, *entries)
    return out.ljust(1 << (len(out) - 1).bit_length(), b"\0")


def decompress(rom: bytes) -> bytearray:
    table = FileTable(rom)
    contents = []
    for entry, (start, end) in zip(table.entries, pairwise(table.offsets), strict=False):
        data = rom[start:end]
        if entry & COMPRESSED:
            (size,) = struct.unpack_from(">I", data)
            data = lzkn64.decompress(data[:size])
        contents.append(data)
    return rebuild(rom, table, contents, [False] * len(contents))


def compress(rom: bytes) -> bytearray:
    table = FileTable(rom)
    flags = [file.is_compressed for file in files()]
    if len(flags) != len(table.offsets) - 1:
        raise SystemExit(f"rom: the ROM has {len(table.offsets) - 1} files, but config/files.txt has {len(flags)}")
    contents = []
    for is_compressed, (start, end) in zip(flags, pairwise(table.offsets), strict=True):
        data = rom[start:end]
        if is_compressed:
            data = lzkn64.compress(data)
            data += b"\0" * (len(data) % 2)
        contents.append(data)
    out = rebuild(rom, table, contents, flags)
    fix_checksum(out)
    return out


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Compress or decompress the files in a ROM.", formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("action", choices=("decompress", "compress"))
    parser.add_argument("input", type=Path, help="ROM to read")
    parser.add_argument("output", type=Path, help="ROM to write")
    args = parser.parse_args()
    action = decompress if args.action == "decompress" else compress
    args.output.write_bytes(action(args.input.read_bytes()))


if __name__ == "__main__":
    main()
