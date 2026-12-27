import argparse
import sys
from collections.abc import Callable, Generator
from contextlib import contextmanager
from pathlib import Path

from tools.shared.errors import AssetError
from tools.shared.generated import write_if_changed


def make_parser(description: str | None) -> argparse.ArgumentParser:
    return argparse.ArgumentParser(
        description=description, formatter_class=argparse.RawDescriptionHelpFormatter
    )


@contextmanager
def errors_to_exit() -> Generator[None]:
    """Exit with a message instead of a traceback if an expected error occurs."""
    try:
        yield
    except (AssetError, OSError) as error:
        sys.exit(str(error))


def compile_file(description: str | None, compiler: Callable[[Path], str | bytes]) -> None:
    """Run the command line of a tool that compiles one source file to one output file."""
    parser = make_parser(description)
    parser.add_argument("source", type=Path, help="source file")
    parser.add_argument("out", type=Path, help="output file")
    args = parser.parse_args()
    with errors_to_exit():
        output = compiler(args.source)
        write_if_changed(args.out, output.encode() if isinstance(output, str) else output)
