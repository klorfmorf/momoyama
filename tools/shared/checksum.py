import argparse
import struct
import sys
from pathlib import Path

import ipl3checksum

CHECKSUM_OFFSET = 0x10  # In the header
MIN_SIZE = 0x101000  # End of the data covered by the checksum


def fix_checksum(rom: bytearray) -> None:
    """Update the two header checksum words verified by the ROM's boot code (CIC)."""
    # ipl3checksum panics if the ROM is too short, so verify the size first
    if len(rom) < MIN_SIZE:
        sys.exit(f"checksum: the ROM is too short (minimum 0x{MIN_SIZE:X} bytes)")
    try:
        checksum = ipl3checksum.calculateChecksumAutodetect(bytes(rom))
    except (
        RuntimeError
    ) as error:  # Base class of the library's errors, such as an unknown boot code
        sys.exit(f"checksum: {error}")
    if checksum is None:
        sys.exit("checksum: unknown boot code")
    struct.pack_into(">2I", rom, CHECKSUM_OFFSET, *checksum)


def main() -> None:
    parser = argparse.ArgumentParser(description="Copy a ROM and update its header checksum.")
    parser.add_argument("input", type=Path, help="input ROM")
    parser.add_argument("output", type=Path, help="output ROM")
    args = parser.parse_args()
    try:
        rom = bytearray(args.input.read_bytes())
        fix_checksum(rom)
        args.output.write_bytes(rom)
    except OSError as error:
        sys.exit(f"checksum: {error}")


if __name__ == "__main__":
    main()
