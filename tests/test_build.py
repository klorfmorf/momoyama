import io
import struct
import tarfile
from pathlib import Path

import lzkn64
import pytest

from tools import download_tool
from tools.build import rom
from tools.build.checksum import compute_checksum
from tools.python_deps import python_deps

HEADER = 0x40


def make_rom(contents: list[bytes]) -> bytes:
    size = HEADER + len(rom.SIGNATURE) + 4 * (len(contents) + 2)
    offsets = [size + sum(map(len, contents[:i])) for i in range(len(contents) + 1)]
    table = struct.pack(f">{len(offsets) + 1}I", *offsets, 0)
    return bytes(HEADER) + rom.SIGNATURE + table + b"".join(contents)


def test_files_survive_compression() -> None:
    contents = [b"goemon" * 50, b"", bytes(range(256)), b"x" * 4]
    original = make_rom(contents)
    table = rom.FileTable(original)
    packed = [lzkn64.compress(contents[0]), b"", contents[2], contents[3]]
    packed[0] += b"\0" * (len(packed[0]) % 2)
    compressed = rom.rebuild(original, table, packed, [True, False, False, False])
    assert rom.FileTable(bytes(compressed)).entries[0] & rom.COMPRESSED
    assert rom.decompress(bytes(compressed)).rstrip(b"\0") == original.rstrip(b"\0")


def test_rom_has_the_size_of_a_chip() -> None:
    assert len(rom.decompress(make_rom([b"a" * 1000]))) == 2048


def test_damaged_table() -> None:
    with pytest.raises(SystemExit, match="no table"):
        rom.FileTable(bytes(64))
    with pytest.raises(SystemExit, match="damaged"):
        rom.FileTable(rom.SIGNATURE + struct.pack(">3I", 64, 32, 0))


def test_checksum_covers_the_first_megabyte() -> None:
    data = bytearray(0x200000)
    empty = compute_checksum(data)
    data[0x1000 + 0x100000] = 1
    assert compute_checksum(data) == empty
    data[0x1000 + 0x100000 - 1] = 1
    assert compute_checksum(data) != empty


def test_python_deps_follow_imports() -> None:
    deps = python_deps("tools.build.rom")
    assert {"tools/__init__.py", "tools/build/checksum.py", "tools/assets/text.py"} <= set(deps)
    assert not any("splat_ext" in path for path in deps)


def make_archive(name: str) -> bytes:
    buffer = io.BytesIO()
    with tarfile.open(fileobj=buffer, mode="w:gz") as tar:
        info = tarfile.TarInfo(name)
        info.size = 4
        tar.addfile(info, io.BytesIO(b"tool"))
    return buffer.getvalue()


def test_extract_without_folders(tmp_path: Path) -> None:
    download_tool.extract(make_archive("tool-1.0/bin/cc"), tmp_path, strip=1)
    assert (tmp_path / "bin/cc").read_bytes() == b"tool"


def test_extract_stays_in_the_folder(tmp_path: Path) -> None:
    with pytest.raises(tarfile.FilterError):
        download_tool.extract(make_archive("tool-1.0/../../cc"), tmp_path / "out", strip=1)
