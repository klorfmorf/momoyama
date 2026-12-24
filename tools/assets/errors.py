from collections.abc import Generator
from contextlib import contextmanager
from pathlib import Path


class AssetError(Exception):
    pass


class SourceError(AssetError):
    def __init__(self, message: str, *, path: Path | None = None, line: int | None = None) -> None:
        super().__init__(message)
        self.message = message
        self.path = path
        self.line = line

    def __str__(self) -> str:
        place = ":".join(str(part) for part in (self.path, self.line) if part is not None)
        return f"{place}: error: {self.message}" if place else self.message


@contextmanager
def located(*, path: Path | None = None, line: int | None = None) -> Generator[None]:
    try:
        yield
    except SourceError as error:
        if error.path is None:
            error.path = path
        if error.line is None:
            error.line = line
        raise
