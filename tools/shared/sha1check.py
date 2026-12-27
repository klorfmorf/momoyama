import argparse
import hashlib
import sys
from pathlib import Path


def expected_sha1(checksums: Path, file: Path) -> str:
    """Return a file's checksum from a list in sha1sum format."""
    for line in checksums.read_text(encoding="utf-8").splitlines():
        checksum, _, name = line.partition("  ")
        if name == str(file):
            return checksum
    sys.exit(f"sha1check: {checksums}: no checksum listed for {file}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Verify the SHA-1 checksum of a file.")
    parser.add_argument(
        "file", type=Path, help="file to verify, using the same path as in the list"
    )
    parser.add_argument("checksums", type=Path, help="list of checksums")
    parser.add_argument("stamp", type=Path, help="file created if the checksum matches")
    parser.add_argument("--hint", help="additional text to display if the checksum does not match")
    args = parser.parse_args()

    try:
        args.stamp.unlink(missing_ok=True)
        expected = expected_sha1(args.checksums, args.file)
        with args.file.open("rb") as file:
            actual = hashlib.file_digest(file, "sha1").hexdigest()

        if actual != expected:
            # A mismatch only emits a warning. Without the stamp, the next build repeats the check
            message = (
                f"sha1check: {args.file} does not match its checksum.\n"
                f"  Expected: {expected}\n"
                f"  Actual:   {actual}"
            )
            if args.hint:
                message += f"\n{args.hint}"
            print(message)
            return

        print(f"sha1check: Verified {args.file} ({actual}).")
        args.stamp.touch()
    except (OSError, UnicodeError) as error:
        sys.exit(f"sha1check: {error}")


if __name__ == "__main__":
    main()
