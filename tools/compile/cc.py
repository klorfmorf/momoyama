import argparse
import shlex
import subprocess
import sys
from pathlib import Path


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Compile a C file with IDO.")
    parser.add_argument("src", type=Path, help="C file to compile")
    parser.add_argument(
        "obj",
        type=Path,
        help="output object file (header dependencies are written to <obj>.d)",
    )
    parser.add_argument("--ido", required=True, help="path to the IDO cc executable")
    parser.add_argument("--check", help="host compiler command for the syntax check")
    parser.add_argument(
        "--generated",
        action="store_true",
        help="suppress syntax check warnings (for generated code)",
    )
    parser.add_argument("--encoding", required=True, help="text encoding used by the game")
    parser.add_argument("cflags", nargs="*", help="flags for IDO, after --")
    return parser.parse_args()


def run(command: list[str]) -> None:
    result = subprocess.run(command, check=False)
    if result.returncode:
        sys.exit(result.returncode)


def check_syntax(args: argparse.Namespace, depfile: Path) -> None:
    """Check the syntax with the host compiler and generate the header dependencies for Ninja."""
    command = shlex.split(args.check)
    if args.generated:
        command.append("-w")
    command += ["-MMD", "-MT", str(args.obj), "-MF", str(depfile), str(args.src)]
    run(command)


def compile_object(args: argparse.Namespace) -> None:
    command = [args.ido, *args.cflags, "-c", "-o", str(args.obj)]

    source = args.src.read_bytes()
    if source.isascii():
        run([*command, str(args.src)])
        return

    # IDO copies string literals byte by byte, so convert the source to the game's encoding
    encoded = args.obj.with_name(f"{args.obj.name}.encoded.c")
    try:
        encoded.write_bytes(source.decode("utf-8").encode(args.encoding))
        run([*command, str(encoded)])
    except (UnicodeError, LookupError) as error:
        sys.exit(f"cc: {args.src}: {error}")
    finally:
        encoded.unlink(missing_ok=True)


def main() -> None:
    args = parse_args()
    depfile = args.obj.with_name(f"{args.obj.name}.d")
    try:
        if args.check:
            check_syntax(args, depfile)
        else:
            # Ninja requires the file even if there are no dependencies
            depfile.write_text(f"{args.obj}:\n", encoding="utf-8")
        compile_object(args)
    except OSError as error:
        sys.exit(f"cc: {error}")


if __name__ == "__main__":
    main()
