from collections.abc import Iterable
from pathlib import Path


def to_text(lines: Iterable[str]) -> str:
    return "\n".join(lines) + "\n"


def header_lines(name: str, lines: Iterable[str]) -> list[str]:
    """Wrap the lines of a C header in an include guard."""
    macro = f"{name.upper()}_H"
    return [f"#ifndef {macro}", f"#define {macro}", "", *lines, "", f"#endif  // {macro}"]


def write_if_changed(path: Path, content: bytes | list[str]) -> None:
    """Preserve the timestamp of unchanged files, so that Ninja skips their dependents (restat)."""
    data = content if isinstance(content, bytes) else to_text(content).encode()
    if path.exists() and path.read_bytes() == data:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
