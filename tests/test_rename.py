import subprocess
from collections.abc import Callable
from pathlib import Path

import pytest

from tools import rename_file
from tools.assets import file_list, paths, rom_files
from tools.assets.errors import AssetError
from tools.assets.generated import recorded_files, write_files

SOURCE = """\
#include "data/gfx/tree/tree.h"
Gfx *g_list = g_tree_dl; // FILE_TREE, tree, TEX_C8_TREE01_BTEX
int file = FILE_ROM_START(tree) + g_tree_top_dl;
"""


@pytest.fixture
def game(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> Path:
    texts = {
        "config/files.txt": "[0x08]\ntree wave\ntree_top wave\n"
        "[0x09]\nleaf_pic pic\nwind_tlb code uses:leaf_pic,tree\n",
        "config/usa/rom_files.txt": "tree\ntree_top refs:tree\nleaf_pic\n",
        "config/usa/wave/tree.txt": "g_tree_dl = 0x08000000; // type:dl\n",
        "config/usa/tex/leaf_pic.txt": "C8_tree01_Btex = 0x0;\n",
        "src/main.c": SOURCE,
        ".gitignore": "data/\n",
    }
    for name, text in texts.items():
        path = tmp_path / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
    subprocess.run(["git", "init", "-q", str(tmp_path)], check=True)

    files = file_list.parse(tmp_path / "config/files.txt")
    monkeypatch.setattr(rename_file, "files", lambda: files)
    originals = rom_files.parse(tmp_path / "config/usa/rom_files.txt")
    monkeypatch.setattr(rename_file, "rom_files", lambda: originals)
    monkeypatch.setattr(rename_file, "FILE_LIST", tmp_path / "config/files.txt")
    monkeypatch.setattr(rename_file, "ROM_FILE_LIST", tmp_path / "config/usa/rom_files.txt")
    for module in (rename_file, paths):
        monkeypatch.setattr(module, "ROOT", tmp_path)
    monkeypatch.setattr("tools.assets.generated.ROOT", tmp_path)
    monkeypatch.setattr(rename_file, "DATA", tmp_path / "data")
    monkeypatch.setattr(rename_file, "RECORDS", tmp_path / "records")
    monkeypatch.chdir(tmp_path)
    split(tmp_path, "gfx/tree", {"tree.h": b"extern Gfx g_tree_dl[];", "tree.c": b"Gfx g_tree_dl[];", "a.anim": b"1"})
    split(tmp_path, "gfx/tree_top", {"b.anim": b"joint g_tree_dl"})
    split(tmp_path, "tex/leaf_pic", {"C8_tree01_Btex.png": b"1", "C8_leaf01_Btex.png": b"1"})
    split(tmp_path, "sound/first", {"tree.aiff": b"1"})
    return tmp_path


def split(game: Path, folder: str, files: dict[str, bytes]) -> None:
    write_files(game / "data" / folder, folder, files, records=game / "records")


@pytest.fixture
def rename(game: Path) -> Callable[[str, str], None]:
    def write(old: str, new: str) -> None:
        rename_file.find_changes(old, new, new).write()
        rename_file.remove_generated(old)

    return write


type Rename = Callable[[str, str], None]


def data_files(game: Path) -> set[str]:
    return {str(path.relative_to(game / "data")) for path in (game / "data").rglob("*") if path.is_file()}


def test_source_and_configuration(game: Path, rename: Rename) -> None:
    rename("tree", "bush")
    assert (
        (game / "src/main.c").read_text(encoding="utf-8")
        == """\
#include "data/gfx/bush/bush.h"
Gfx *g_list = g_bush_dl; // FILE_BUSH, tree, TEX_C8_BUSH01_BTEX
int file = FILE_ROM_START(bush) + g_tree_top_dl;
"""
    )
    assert (game / "config/files.txt").read_text(encoding="utf-8").splitlines()[1:3] == ["bush wave", "tree_top wave"]
    assert "wind_tlb code uses:leaf_pic,bush" in (game / "config/files.txt").read_text(encoding="utf-8")
    assert "tree_top refs:bush" in (game / "config/usa/rom_files.txt").read_text(encoding="utf-8")
    assert (game / "config/usa/wave/bush.txt").read_text(encoding="utf-8").startswith("g_bush_dl = ")
    assert not (game / "config/usa/wave/tree.txt").exists()


def test_what_the_split_wrote_is_removed(game: Path, rename: Rename) -> None:
    rename("tree", "bush")
    assert data_files(game) == {
        "gfx/tree_top/b.anim",
        "tex/leaf_pic/C8_tree01_Btex.png",
        "tex/leaf_pic/C8_leaf01_Btex.png",
        "sound/first/tree.aiff",
    }
    assert not any("gfx/tree/" in str(path) for path in recorded_files(game / "records"))


def test_own_files_are_changed_and_moved(game: Path, rename: Rename) -> None:
    data = game / "data"
    (data / "gfx/tree/a.anim").write_text("joint 1 g_tree_dl\n", encoding="utf-8")
    (data / "gfx/tree/new.c").write_text('#include "data/gfx/tree/tree.h"\n', encoding="utf-8")
    (data / "gfx/tree_top/b.anim").write_text("joint 2 g_tree_dl\n", encoding="utf-8")
    (data / "tex/leaf_pic/C8_tree01_Btex.png").write_bytes(b"\x89mine g_tree_dl")
    (data / "sound/first/tree.aiff").write_bytes(b"mine")
    rename("tree", "bush")
    assert (data / "gfx/bush/a.anim").read_text(encoding="utf-8") == "joint 1 g_bush_dl\n"
    assert (data / "gfx/bush/new.c").read_text(encoding="utf-8") == '#include "data/gfx/bush/bush.h"\n'
    assert (data / "gfx/tree_top/b.anim").read_text(encoding="utf-8") == "joint 2 g_bush_dl\n"
    assert (data / "tex/leaf_pic/C8_bush01_Btex.png").read_bytes() == b"\x89mine g_tree_dl"
    assert (data / "sound/first/tree.aiff").read_bytes() == b"mine"
    assert not (data / "gfx/tree").exists()

    split(game, "gfx/bush", {"a.anim": b"2", "bush.c": b"2"})
    assert (data / "gfx/bush/a.anim").read_text(encoding="utf-8") == "joint 1 g_bush_dl\n"


def test_names_that_exist(game: Path) -> None:
    (game / "src/other.c").write_text("int g_bush_dl;\n", encoding="utf-8")
    with pytest.raises(AssetError, match="these names exist already: g_bush_dl"):
        rename_file.find_changes("tree", "bush", "bush")
    with pytest.raises(AssetError, match="there is a file tree_top already"):
        rename_file.check_names("tree", "tree_top", "tree")
    with pytest.raises(AssetError, match="there is no file bush"):
        rename_file.check_names("bush", "shrub", "shrub")


def test_needs_a_split(game: Path) -> None:
    for record in (game / "records").rglob("*.sha1"):
        record.unlink()
    with pytest.raises(AssetError, match="run ninja first"):
        rename_file.find_changes("tree", "bush", "bush")
