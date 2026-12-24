import argparse
import hashlib
import sys
from pathlib import Path


def expected_sha1(checksums: Path, file: Path) -> str:
    for line in checksums.read_text(encoding="utf-8").splitlines():
        checksum, _, name = line.partition("  ")
        if name == str(file):
            return checksum
    sys.exit(f"sha1check: {checksums} has no checksum for {file}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Check the SHA-1 checksum of a file.")
    parser.add_argument("file", type=Path, help="file to check, as it is in the list")
    parser.add_argument("checksums", type=Path, help="list of checksums")
    parser.add_argument("stamp", type=Path, help="file to touch")
    parser.add_argument("--hint", help="what to say behind the message for another checksum")
    args = parser.parse_args()

    args.stamp.unlink(missing_ok=True)
    expected = expected_sha1(args.checksums, args.file)
    with args.file.open("rb") as file:
        actual = hashlib.file_digest(file, "sha1").hexdigest()
    if actual != expected:
        hint = f"\n{args.hint}" if args.hint else ""
        sys.exit(f"sha1check: {args.file} is different.\n  Expected: {expected}\n  Actual:   {actual}{hint}")
    print(f"sha1check: Verified {args.file} ({actual}).")
    args.stamp.touch()


if __name__ == "__main__":
    main()
