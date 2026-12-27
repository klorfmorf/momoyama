import os
import sys
from dataclasses import dataclass

VARIABLE = "MNSG_VERSION"
DEFAULT = "usa"


@dataclass(frozen=True)
class Version:
    name: str
    title: str
    define: str
    libultra: str
    characters: str = "western"


VERSIONS = {
    "japan_0": Version(
        "japan_0", "Japanese (Rev 0)", "JAPAN_0", libultra="H", characters="japanese"
    ),
    "japan_1": Version(
        "japan_1", "Japanese (Rev 1)", "JAPAN_1", libultra="H", characters="japanese"
    ),
    "usa": Version("usa", "US", "USA_0", libultra="I"),
    "europe": Version("europe", "European", "EUROPE", libultra="H_patch"),
}


def current() -> Version:
    name = os.environ.get(VARIABLE, DEFAULT)
    if name not in VERSIONS:
        sys.exit(f"{VARIABLE}: unknown version {name!r} (expected {', '.join(VERSIONS)})")
    return VERSIONS[name]
