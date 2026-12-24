import hashlib
import logging
from collections.abc import Iterable, Mapping
from pathlib import Path

from tools.assets.paths import RECORDS, ROOT, shown

logger = logging.getLogger(__name__)

FOLDER_MARK = "# "


def to_text(lines: Iterable[str]) -> str:
    return "\n".join(lines) + "\n"


def to_bytes(lines: Iterable[str]) -> bytes:
    return to_text(lines).encode()


def header_lines(name: str, lines: Iterable[str]) -> list[str]:
    macro = f"{name.upper()}_H"
    return [f"#ifndef {macro}", f"#define {macro}", "", *lines, "", f"#endif  // {macro}"]


def header(name: str, lines: Iterable[str]) -> bytes:
    return to_bytes(header_lines(name, lines))


def write_if_changed(path: Path, data: bytes) -> None:
    if path.exists() and path.read_bytes() == data:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def write_files(folder: Path, record_name: str, files: Mapping[str, bytes], *, records: Path = RECORDS) -> None:
    folder.mkdir(parents=True, exist_ok=True)
    record = records / f"{record_name}.sha1"
    known = read_record(record)

    written: dict[str, str] = {}
    for name, data in files.items():
        path = folder / name
        if is_edited(path, known.get(name), data):
            logger.warning("%s: kept, it was edited", shown(path))
            written[name] = known.get(name, digest(data))
            continue
        write_if_changed(path, data)
        written[name] = digest(data)

    for name in known.keys() - files.keys():
        path = folder / name
        if is_edited(path, known[name]):
            logger.warning("%s: not used anymore, but it was edited", shown(path))
        else:
            path.unlink(missing_ok=True)

    write_record(record, folder, written)


def is_edited(path: Path, known: str | None, new: bytes | None = None) -> bool:
    if not path.exists():
        return False
    data = path.read_bytes()
    return data != new and digest(data) != known


def write_record(path: Path, folder: Path, checksums: Mapping[str, str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    lines = [f"{FOLDER_MARK}{shown(folder)}", *(f"{sha1}  {name}" for name, sha1 in checksums.items())]
    path.write_text(to_text(lines), encoding="utf-8")


def read_record(path: Path) -> dict[str, str]:
    if not path.exists():
        return {}
    lines = path.read_text(encoding="utf-8").splitlines()
    pairs = (line.split("  ", maxsplit=1) for line in lines if not line.startswith(FOLDER_MARK))
    return {name: sha1 for sha1, name in pairs}


def record_folder(path: Path) -> Path | None:
    with path.open(encoding="utf-8") as file:
        first = file.readline().rstrip("\n")
    return ROOT / first.removeprefix(FOLDER_MARK) if first.startswith(FOLDER_MARK) else None


def recorded_files(records: Path = RECORDS) -> dict[Path, str]:
    return {
        folder / name: sha1
        for record in sorted(records.rglob("*.sha1"))
        if (folder := record_folder(record))
        for name, sha1 in read_record(record).items()
    }


def forget_files(paths: Iterable[Path], records: Path = RECORDS) -> None:
    gone = set(paths)
    if not gone:
        return
    for record in sorted(records.rglob("*.sha1")):
        folder = record_folder(record)
        known = read_record(record)
        if folder and any(folder / name in gone for name in known):
            write_record(record, folder, {name: sha1 for name, sha1 in known.items() if folder / name not in gone})


def digest(data: bytes) -> str:
    return hashlib.sha1(data).hexdigest()
