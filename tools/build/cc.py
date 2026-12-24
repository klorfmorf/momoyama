import argparse
import shlex
import subprocess
import sys
from pathlib import Path


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Compile a C file with IDO.", formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("src", type=Path, help="C file to compile")
    parser.add_argument("obj", type=Path, help="object file to write; the headers go to <obj>.d")
    parser.add_argument("--ido", required=True, help="cc of IDO")
    parser.add_argument("--check", help="command that checks the syntax")
    parser.add_argument("--generated", action="store_true", help="show errors of the check, but no warnings")
    parser.add_argument("--encoding", required=True, help="encoding of the text in the game")
    parser.add_argument("cflags", nargs="*", help="flags for IDO, behind --")
    return parser.parse_args()


def run(command: list[str]) -> None:
    result = subprocess.run(command, check=False)
    if result.returncode:
        sys.exit(result.returncode)


def main() -> None:
    args = parse_args()
    depfile = args.obj.with_name(f"{args.obj.name}.d")
    if args.check:
        check = [*shlex.split(args.check), *(["-w"] if args.generated else [])]
        run([*check, "-MMD", "-MT", str(args.obj), "-MF", str(depfile), str(args.src)])
    else:
        depfile.write_text(f"{args.obj}:\n", encoding="utf-8")

    source = args.src.read_bytes()
    command = [args.ido, *args.cflags, "-c", "-o", str(args.obj)]
    if source.isascii():
        run([*command, str(args.src)])
        return
    encoded = args.obj.with_name(f"{args.obj.name}.encoded.c")
    try:
        encoded.write_bytes(source.decode("utf-8").encode(args.encoding))
        run([*command, str(encoded)])
    except UnicodeError as error:
        sys.exit(f"{args.src}: error: {error}")
    finally:
        encoded.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
