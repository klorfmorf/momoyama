import argparse
import hashlib
import io
import platform
import shutil
import tarfile
import tempfile
import tomllib
import urllib.request
from dataclasses import dataclass
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "tools/tools.toml"
FOLDER = Path("build/tools")
TIMEOUT = 60


@dataclass(frozen=True)
class Tool:
    name: str
    version: str
    exe: str
    url: str
    sha256: str
    strip: int = 0

    @property
    def folder(self) -> Path:
        return FOLDER / f"{self.name}-{self.version}-{self.sha256[:8]}"

    @property
    def path(self) -> Path:
        return self.folder / self.exe


def host_platform() -> str:
    system = {"Darwin": "macos"}.get(platform.system(), platform.system().lower())
    machine = platform.machine().lower()
    machine = {"amd64": "x86_64", "arm64": "aarch64"}.get(machine, machine)
    return f"{system}-{machine}"


def load_tool(name: str) -> Tool:
    entry = tomllib.loads(MANIFEST.read_text(encoding="utf-8"))[name]
    if platforms := entry.pop("platforms", None):
        host = host_platform()
        if host not in platforms:
            raise SystemExit(f"download_tool: there is no {name} for {host}, only for {', '.join(platforms)}")
        entry |= platforms[host]
    return Tool(name=name, **entry)


def extract(archive: bytes, folder: Path, strip: int) -> None:
    def without_folders(member: tarfile.TarInfo, folder: str) -> tarfile.TarInfo | None:
        parts = PurePosixPath(member.name).parts[strip:]
        return tarfile.data_filter(member.replace(name="/".join(parts)), folder) if parts else None

    with tarfile.open(fileobj=io.BytesIO(archive)) as tar:
        tar.extractall(folder, filter=without_folders)


def download(tool: Tool) -> None:
    print(f"download_tool: {tool.url}")
    try:
        with urllib.request.urlopen(tool.url, timeout=TIMEOUT) as response:
            archive = response.read()
    except OSError as error:
        raise SystemExit(f"download_tool: {tool.url}: {error}") from error
    digest = hashlib.sha256(archive).hexdigest()
    if digest != tool.sha256:
        raise SystemExit(f"download_tool: {tool.url} has the SHA-256 {digest}, not {tool.sha256}")

    target = ROOT / tool.folder
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=f".{tool.name}-", dir=target.parent) as folder:
        extracted = Path(folder, "files")
        extract(archive, extracted, tool.strip)
        if not (extracted / tool.exe).is_file():
            raise SystemExit(f"download_tool: {tool.url} has no {tool.exe}")
        if target.exists():
            shutil.rmtree(target)
        extracted.rename(target)


def main() -> None:
    parser = argparse.ArgumentParser(description="Download a tool to build/tools/.")
    parser.add_argument("name", help="name in tools/tools.toml")
    tool = load_tool(parser.parse_args().name)
    path = ROOT / tool.path
    if not path.is_file():
        download(tool)
    path.touch()


if __name__ == "__main__":
    main()
