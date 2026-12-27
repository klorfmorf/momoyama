"""
Prepare the IDO-compiled libultra for linking with GNU ld. This resolves two issues:

    symbol tables    Some objects list local symbols after global symbols, which GNU ld rejects.
                     objcopy rewrites each object's symbol table in the correct order.
    ELF flags        The objects do not specify an ABI, so GNU ld treats MIPS III objects as 64-bit
                     code and refuses to link them with the game. Their flags are set to O32.
"""

import argparse
import struct
import subprocess
import sys
from collections.abc import Iterator
from pathlib import Path

AR_MAGIC = b"!<arch>\n"
# Name, date, user, group, mode, size, end marker
MEMBER_HEADER = struct.Struct("16s12s6s6s8s10s2s")
MEMBER_END = b"`\n"
LONG_NAMES = b"//"
INDEX_MEMBERS = (
    b"/",
    LONG_NAMES,
    b"/SYM64/",
)  # Symbol index and long name table, which are not objects

ELF_MAGIC = b"\x7fELF\x01\x02"  # 32-bit, big-endian
ELF_HEADER_SIZE = 52
ELF_FLAGS = struct.Struct(">I")
ELF_FLAGS_OFFSET = 0x24  # e_flags
ABI_MASK = 0x0000F000  # EF_MIPS_ABI
ABI_O32 = 0x00001000  # EF_MIPS_ABI_O32


def archive_members(data: bytes | bytearray) -> Iterator[tuple[str, int, int]]:
    """Yield the name, offset, and size of each object in an ar archive."""
    if not data.startswith(AR_MAGIC):
        sys.exit("lib_archive: not an ar archive")

    long_names = b""
    header_offset = len(AR_MAGIC)
    while header_offset < len(data):
        start = header_offset + MEMBER_HEADER.size
        if start > len(data):
            sys.exit(f"lib_archive: truncated member header at offset 0x{header_offset:X}")
        name, _, _, _, _, size_text, end_marker = MEMBER_HEADER.unpack_from(data, header_offset)
        size_text = size_text.rstrip(b" ")
        if end_marker != MEMBER_END or not size_text.isdigit():
            sys.exit(f"lib_archive: invalid member header at offset 0x{header_offset:X}")
        size = int(size_text)
        if start + size > len(data):
            sys.exit(f"lib_archive: truncated member at offset 0x{header_offset:X}")

        name = name.rstrip(b" ")
        if name == LONG_NAMES:
            long_names = bytes(data[start : start + size])
        if name not in INDEX_MEMBERS:
            is_elf = data[start : start + len(ELF_MAGIC)] == ELF_MAGIC
            if not is_elf or size < ELF_HEADER_SIZE:
                sys.exit(
                    f"lib_archive: the member at offset 0x{header_offset:X} "
                    "is not a 32-bit big-endian ELF object"
                )
            yield member_name(name, long_names), start, size

        # Members start at even offsets
        header_offset = start + size + (size % 2)


def member_name(name: bytes, long_names: bytes) -> str:
    """Decode a member name, stored as "name.o/" or as the offset of a long name ("/123")."""
    if name.startswith(b"/"):
        offset = int(name[1:])
        name = long_names[offset : long_names.index(b"\n", offset)]
    return name.removesuffix(b"/").decode("ascii")


def set_abi(data: bytearray) -> None:
    for _, start, _ in archive_members(data):
        offset = start + ELF_FLAGS_OFFSET
        (flags,) = ELF_FLAGS.unpack_from(data, offset)
        ELF_FLAGS.pack_into(data, offset, (flags & ~ABI_MASK) | ABI_O32)


def main() -> None:
    parser = argparse.ArgumentParser(description="Prepare libultra for linking with GNU ld.")
    parser.add_argument("archive", type=Path, help="library built by ultralib")
    parser.add_argument("out", type=Path, help="output library")
    parser.add_argument("--objcopy", required=True, help="path to the MIPS objcopy")
    args = parser.parse_args()
    try:
        # The debug information contains file offsets, which objcopy does not update
        command = [args.objcopy, "--remove-section=.mdebug", args.archive, args.out]
        result = subprocess.run(command, check=False)
        if result.returncode:
            sys.exit(result.returncode)
        data = bytearray(args.out.read_bytes())
        set_abi(data)
        args.out.write_bytes(data)
    except OSError as error:
        sys.exit(f"lib_archive: {error}")


if __name__ == "__main__":
    main()
