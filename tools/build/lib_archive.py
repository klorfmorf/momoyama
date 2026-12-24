import argparse
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ELF_MIPS_32 = b"\x7fELF\x01\x02"
FLAGS_OFFSET = 0x24
ABI_MASK = 0x0000F000
ABI_O32 = 0x00001000


def used_members(ld_script: Path, library: Path) -> list[str]:
    pattern = rf"(?<![^\s,(]){re.escape(library.as_posix())}:(\S+?\.o)\("
    members = list(dict.fromkeys(re.findall(pattern, ld_script.read_text(encoding="utf-8"))))
    if not members:
        sys.exit(f"lib_archive: {ld_script} does not use {library}")
    return members


def set_o32_abi(path: Path) -> None:
    data = bytearray(path.read_bytes())
    if not data.startswith(ELF_MIPS_32):
        sys.exit(f"lib_archive: {path.name} is not a 32-bit big-endian ELF")
    (flags,) = struct.unpack_from(">I", data, FLAGS_OFFSET)
    struct.pack_into(">I", data, FLAGS_OFFSET, flags & ~ABI_MASK | ABI_O32)
    path.write_bytes(data)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Make a library with only the members the linker script uses.",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("archive", type=Path, help="library with all members")
    parser.add_argument("out", type=Path, help="library to write, as the linker script names it")
    parser.add_argument("--ld-script", type=Path, required=True)
    parser.add_argument("--ar", required=True)
    parser.add_argument("--objcopy", required=True)
    args = parser.parse_args()

    members = used_members(args.ld_script, args.out)
    with tempfile.TemporaryDirectory(prefix=f".{args.out.name}-", dir=args.out.parent) as folder:
        subprocess.run([args.ar, "x", args.archive.resolve(), *members], check=True, cwd=folder)
        for member in members:
            subprocess.run([args.objcopy, member], check=True, cwd=folder)
            set_o32_abi(Path(folder, member))
        subprocess.run([args.ar, "rcs", "out.a", *members], check=True, cwd=folder)
        Path(folder, "out.a").replace(args.out)


if __name__ == "__main__":
    main()
