import argparse
import platform
import shutil
import sys
import tarfile
import tempfile
import tomllib
from dataclasses import dataclass
from pathlib import Path, PurePosixPath

import pooch

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "tools/tools.toml"
FOLDER = Path("build/tools")
TIMEOUT = 60  # Seconds


@dataclass(frozen=True)
class Tool:
    name: str
    version: str
    exe: str
    url: str
    sha256: str
    strip: int = 0  # Number of leading directories to strip from archive paths

    @property
    def folder(self) -> Path:
        return FOLDER / f"{self.name}-{self.version}-{self.sha256[:8]}"

    @property
    def path(self) -> Path:
        return self.folder / self.exe


def host_platform() -> str:
    system = platform.system().lower()
    system = {"darwin": "macos"}.get(system, system)
    machine = platform.machine().lower()
    machine = {"amd64": "x86_64", "arm64": "aarch64"}.get(machine, machine)
    return f"{system}-{machine}"


def load_tool(name: str) -> Tool:
    try:
        manifest = tomllib.loads(MANIFEST.read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        sys.exit(f"download_tool: {MANIFEST}: {error}")
    if name not in manifest:
        sys.exit(f"download_tool: unknown tool {name!r} (expected {', '.join(manifest)})")

    entry = manifest[name]
    if platforms := entry.pop("platforms", None):
        host = host_platform()
        if host not in platforms:
            sys.exit(
                f"download_tool: {name} is not available for {host}, "
                f"only for {', '.join(platforms)}"
            )
        entry |= platforms[host]

    try:
        return Tool(name=name, **entry)
    except TypeError as error:  # A missing or unknown key
        sys.exit(f"download_tool: {MANIFEST}: {name}: {error}")


def extract(archive: Path, folder: Path, strip: int) -> None:
    def strip_folders(member: tarfile.TarInfo, destination: str) -> tarfile.TarInfo | None:
        parts = PurePosixPath(member.name).parts[strip:]
        if not parts:
            return None
        renamed = member.replace(name="/".join(parts))
        return tarfile.data_filter(renamed, destination)

    with tarfile.open(archive) as tar:
        tar.extractall(folder, filter=strip_folders)


def fetch(tool: Tool, folder: Path) -> Path:
    """Download a tool's archive to a directory and verify its checksum."""
    try:
        archive = pooch.retrieve(
            tool.url,
            known_hash=f"sha256:{tool.sha256}",
            path=folder,
            downloader=pooch.HTTPDownloader(timeout=TIMEOUT),
        )
    except (OSError, ValueError) as error:  # ValueError indicates a hash mismatch
        sys.exit(f"download_tool: {tool.url}: {error}")
    return Path(archive)


def download(tool: Tool) -> None:
    # Extract next to the target, then rename it, to avoid leaving a partial tool if interrupted
    target = ROOT / tool.folder
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=f".{tool.name}-", dir=target.parent) as folder:
        archive = fetch(tool, Path(folder))
        extracted = Path(folder, "files")
        try:
            extract(archive, extracted, tool.strip)
        except tarfile.TarError as error:
            sys.exit(f"download_tool: {tool.url}: {error}")
        if not (extracted / tool.exe).is_file():
            sys.exit(f"download_tool: {tool.url}: {tool.exe} is not in the archive")
        if target.exists():
            shutil.rmtree(target)
        extracted.rename(target)


def main() -> None:
    parser = argparse.ArgumentParser(description="Download a tool to build/tools/.")
    parser.add_argument("name", help="name in tools/tools.toml")
    tool = load_tool(parser.parse_args().name)

    path = ROOT / tool.path
    try:
        if not path.is_file():
            download(tool)
        # Ninja runs this again when tools.toml changes. The timestamp must be updated even if the
        # tool is unchanged, since Ninja would otherwise run this in every build
        path.touch()
    except OSError as error:
        sys.exit(f"download_tool: {error}")


if __name__ == "__main__":
    main()
