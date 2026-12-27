from collections.abc import Generator
from contextlib import contextmanager
from pathlib import Path


class AssetError(Exception):
    """An input error, reported without a traceback."""


class SourceError(AssetError):
    """An error in a text file, including its location if known."""

    def __init__(self, message: str, *, path: Path | None = None, line: int | None = None) -> None:
        super().__init__(message)
        self.message = message
        self.path = path
        self.line = line

    def __str__(self) -> str:
        location = ":".join(str(part) for part in (self.path, self.line) if part is not None)
        return f"{location}: error: {self.message}" if location else self.message


@contextmanager
def located(*, path: Path | None = None, line: int | None = None) -> Generator[None]:
    """Add the path and line to any SourceError that lacks them."""
    try:
        yield
    except SourceError as error:
        if error.path is None:
            error.path = path
        if error.line is None:
            error.line = line
        raise
