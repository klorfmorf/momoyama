import argparse
import struct
import zlib
from pathlib import Path

BOOT_CODE = slice(0x40, 0x1000)
BOOT_CODE_CRC32 = 0x90BB6CB5
CHECKSUM_OFFSET = 0x10
CHECKSUM_START = 0x1000
CHECKSUM_WORDS = 0x100000 // 4
SEED = 0xF8CA4DDC
MASK = 0xFFFFFFFF


def compute_checksum(rom: bytes | bytearray) -> tuple[int, int]:
    total = high = carries = xor = rotated = mixed = SEED
    for word in struct.unpack_from(f">{CHECKSUM_WORDS}I", rom, CHECKSUM_START):
        new_total = (total + word) & MASK
        if new_total < total:
            carries = (carries + 1) & MASK
        total = new_total
        xor ^= word
        shift = word & 31
        rotation = ((word << shift) | (word >> (32 - shift))) & MASK
        rotated = (rotated + rotation) & MASK
        high ^= rotation if high > word else total ^ word
        mixed = (mixed + (rotated ^ word)) & MASK
    return total ^ carries ^ xor, rotated ^ high ^ mixed


def fix_checksum(rom: bytearray) -> None:
    if zlib.crc32(rom[BOOT_CODE]) != BOOT_CODE_CRC32:
        raise SystemExit("checksum: the ROM does not have the CIC-6102 boot code")
    struct.pack_into(">2I", rom, CHECKSUM_OFFSET, *compute_checksum(rom))


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Copy a ROM and fix its header checksum.", formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("input", type=Path, help="ROM to read")
    parser.add_argument("output", type=Path, help="ROM to write")
    args = parser.parse_args()
    rom = bytearray(args.input.read_bytes())
    fix_checksum(rom)
    args.output.write_bytes(rom)


if __name__ == "__main__":
    main()
