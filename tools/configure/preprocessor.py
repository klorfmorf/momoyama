import subprocess
from pathlib import Path

from tools.shared.errors import AssetError
from tools.shared.paths import ROOT, VERSION, shown


def preprocess(host_cc: list[str], path: Path, *flags: str) -> str:
    """Run the C preprocessor on a file with the current version's macro defined."""
    command = [*host_cc, "-E", "-undef", f"-D{VERSION.define}", *flags, "-x", "c", str(shown(path))]
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, check=False)
    if result.returncode:
        raise AssetError(f"{shown(path)}: the preprocessor failed\n{result.stderr.strip()}")
    return result.stdout
