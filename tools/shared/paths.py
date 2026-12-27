from pathlib import Path

from tools.versions import current

ROOT = Path(__file__).resolve().parents[2]

# Intentionally determined at import time. Each process handles a single version, which is
# specified by the environment.
VERSION = current()

DATA = ROOT / "data" / VERSION.name
CONFIG = ROOT / "config" / VERSION.name
INCLUDE = ROOT / "include"


def shown(path: Path) -> Path:
    """Return the path to display in messages, relative to the repository if possible."""
    return path.relative_to(ROOT) if path.is_relative_to(ROOT) else path
