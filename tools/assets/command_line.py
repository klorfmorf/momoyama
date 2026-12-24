import argparse
import sys
from collections.abc import Callable, Generator
from contextlib import contextmanager
from pathlib import Path

from tools.assets.errors import AssetError


def make_parser(description: str | None) -> argparse.ArgumentParser:
    return argparse.ArgumentParser(description=description, formatter_class=argparse.RawDescriptionHelpFormatter)


@contextmanager
def errors_to_exit() -> Generator[None]:
    try:
        yield
    except (AssetError, OSError) as error:
        sys.exit(str(error))


def compile_file(description: str | None, compiler: Callable[[Path], str | bytes]) -> None:
    parser = make_parser(description)
    parser.add_argument("source", type=Path, help="file to compile")
    parser.add_argument("out", type=Path, help="file to write")
    args = parser.parse_args()
    with errors_to_exit():
        output = compiler(args.source)
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_bytes(output.encode() if isinstance(output, str) else output)
