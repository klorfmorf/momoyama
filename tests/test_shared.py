import logging
from pathlib import Path

import pytest

from tools.assets import file_list, rom_files, symbol_files
from tools.assets.errors import AssetError, SourceError, located
from tools.assets.generated import forget_files, read_record, recorded_files, write_files
from tools.assets.text import look_up, parse_number, signed, source_lines
from tools.build import link_script, overlay_check
from tools.build.restore import missing_files
from tools.python_deps import python_deps


def test_source_lines_drops_comments_and_keeps_numbers(tmp_path: Path) -> None:
    path = tmp_path / "a.txt"
    path.write_text("// comment\n\none 1 // more\n  two\n", encoding="utf-8")
    assert list(source_lines(path)) == [(3, "one 1"), (4, "two")]


def test_error_has_the_innermost_place() -> None:
    with (
        pytest.raises(SourceError, match=r"^a\.txt:3: error: wrong$"),
        located(path=Path("a.txt"), line=9),
        located(line=3),
    ):
        raise SourceError("wrong")


@pytest.mark.parametrize("text", ["128", "-129", "0x10", "", "1.5"])
def test_parse_number_rejects(text: str) -> None:
    with pytest.raises(SourceError, match="is no number from -128 to 127"):
        parse_number(text, range(-128, 128))


def test_look_up_suggests_a_name() -> None:
    with pytest.raises(SourceError, match=r"there is no command 'tmpo'; is it tempo\?"):
        look_up("tmpo", {"tempo": 1, "pan": 2}, "command")


def test_signed() -> None:
    assert [signed(value, 8) for value in (0, 0x7F, 0x80, 0xFF)] == [0, 127, -128, -1]


def test_write_files_keeps_edited_files(tmp_path: Path, caplog: pytest.LogCaptureFixture) -> None:
    folder, records = tmp_path / "data", tmp_path / "records"

    def write(**files: bytes) -> None:
        write_files(folder, "test", files, records=records)

    write(edited=b"1", plain=b"1", gone=b"1")
    (folder / "edited").write_bytes(b"mine")
    with caplog.at_level(logging.WARNING):
        write(edited=b"2", plain=b"2")
        write(edited=b"3", plain=b"3")
    assert {path.name: path.read_bytes() for path in folder.iterdir()} == {"edited": b"mine", "plain": b"3"}
    assert len(caplog.records) == 2

    (folder / "edited").write_bytes(b"3")
    write(edited=b"3")
    write(edited=b"4")
    assert (folder / "edited").read_bytes() == b"4"


def test_files_that_are_gone(tmp_path: Path) -> None:
    folder, records = tmp_path / "data", tmp_path / "records"
    folder.mkdir()
    (folder / "edited").write_bytes(b"mine")
    write_files(folder, "some/files", {"edited": b"1", "plain": b"1"}, records=records)
    assert missing_files(records) == []
    (records / "old.sha1").write_text("0123  other\n", encoding="utf-8")
    for name in ("edited", "plain"):
        (folder / name).unlink()
    assert missing_files(records) == [folder / "edited", folder / "plain"]

    forget_files([folder / "plain"], records)
    assert list(recorded_files(records)) == [folder / "edited"]
    assert read_record(records / "old.sha1") == {"other": "0123"}


def test_file_list(tmp_path: Path) -> None:
    path = tmp_path / "files.txt"
    path.write_text("[0x08]\ntree wave\nrock wave\n[0x09]\nm_kai scenario source:m_kai2\n", encoding="utf-8")
    tree, _rock, kai = file_list.parse(path)
    assert (tree.number, tree.segment, tree.enum) == (1, 0x08, "FILE_TREE")
    assert (kai.number, kai.group, kai.source) == (3, 2, "m_kai2")


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("tree wave", "1: error: a file in front of the first segment"),
        ("[0x08]\ntree wave\nTree wave", "3: error: Tree is listed twice"),
        ("[0x08]\ntree wood", "2: error: tree: the kind has to be one of"),
        ("[0x08]\ntree code size:4", "2: error: tree: 'size:4' is no option of a code file"),
    ],
)
def test_file_list_mistakes(tmp_path: Path, text: str, message: str) -> None:
    path = tmp_path / "files.txt"
    path.write_text(text, encoding="utf-8")
    with pytest.raises(SourceError) as error:
        file_list.parse(path)
    assert message in str(error.value)


OVERLAYS = {
    "douchu_obj": 0x801CB460,
    "diary_obj": 0x801CB460,
    "enemy_obj": 0x8020D2A0,
    "boss_obj": 0x8020D2A0,
    "door_tlb": 0x08000000,
    "fish_tlb": 0x08000000,
}


@pytest.mark.parametrize(
    ("file", "loaded"),
    [
        ("douchu_obj", {"enemy_obj", "door_tlb", "fish_tlb"}),
        ("enemy_obj", {"douchu_obj", "door_tlb", "fish_tlb"}),
        ("door_tlb", {"douchu_obj", "enemy_obj"}),
        ("boss_obj", {"douchu_obj"}),
        ("diary_obj", set()),
    ],
)
def test_overlays_that_are_loaded_together(file: str, loaded: set[str]) -> None:
    assert {name for name in OVERLAYS if overlay_check.is_loaded_with(name, file, OVERLAYS)} == {file, *loaded}


def test_overlay_check(tmp_path: Path) -> None:
    path = tmp_path / "files.txt"
    path.write_text("[0x08]\ndoor_tlb code uses:diary_obj\nfish_tlb code\ndiary_obj code\n", encoding="utf-8")
    found = [
        overlay_check.Reference("door_tlb", "door_init", "fish_tlb", "fish_swim"),
        overlay_check.Reference("door_tlb", "door_init", "fish_tlb", "fish_swim"),
        overlay_check.Reference("door_tlb", "door_init", "diary_obj", "diary_task"),
    ]
    assert overlay_check.find_problems(found, OVERLAYS, file_list.parse(path)) == [
        "door_tlb: door_init uses fish_swim of fish_tlb, which is not loaded with it"
    ]

    path.write_text("[0x08]\ndoor_tlb code uses:pond_tlb\n", encoding="utf-8")
    with pytest.raises(AssetError, match="door_tlb: there is no file pond_tlb"):
        file_list.parse(path)


def test_rom_files(tmp_path: Path) -> None:
    path = tmp_path / "rom_files.txt"
    path.write_text("// comment\ntree\nrock refs:tree,lake\nlake\n", encoding="utf-8")
    files = rom_files.parse(path)
    assert [(file.number, file.name, file.refs) for file in files.values()] == [
        (1, "tree", ()),
        (2, "rock", ("tree", "lake")),
        (3, "lake", ()),
    ]


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("tree wave", "1: error: cannot parse 'tree wave'"),
        ("tree\ntree", "2: error: tree is listed twice"),
        ("tree refs:rock", "error: tree: there is no file rock"),
    ],
)
def test_rom_file_mistakes(tmp_path: Path, text: str, message: str) -> None:
    path = tmp_path / "rom_files.txt"
    path.write_text(text, encoding="utf-8")
    with pytest.raises(SourceError) as error:
        rom_files.parse(path)
    assert message in str(error.value)


def linker_script(*names: str) -> str:
    segments = "".join(f"    {n}_ROM_START = __romPos;\n    .{n} {{ {n}.o }}\n\n" for n in names)
    return f"SECTIONS\n{{\n    __romPos = 0;\n{segments}    /DISCARD/ :\n    {{ *(*); }}\n}}\n"


def test_link_script() -> None:
    script = linker_script("main", "tree", "rock", "lake")
    assert link_script.reorder(script, ["tree", "rock", "lake"], set()) == script
    assert link_script.reorder(script, ["lake", "tree"], {"rock"}) == linker_script("main", "lake", "tree")
    with pytest.raises(AssetError, match="no segment for hill"):
        link_script.reorder(script, ["hill"], set())


@pytest.fixture
def config(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> Path:
    monkeypatch.setattr(symbol_files, "CONFIG", tmp_path)
    symbol_files.load_wave.cache_clear()
    symbol_files.load_textures.cache_clear()
    for folder in ("wave", "tex"):
        (tmp_path / folder).mkdir()
    return tmp_path


def test_wave_symbols(config: Path) -> None:
    lines = [
        "g_a_tex_2 = 0x09000100; // type:tex pic:two",
        "g_a_dl = 0x09000000; // type:dl",
        "g_a_tex_3; // type:tex pic:three",
        "g_a_new_dl; // type:dl file:new.c",
        "g_a_tex_1 = 0x09000080; // type:tex pic:one",
    ]
    (config / "wave/a.txt").write_text("\n".join(lines), encoding="utf-8")
    symbols = symbol_files.load_wave("a")
    assert [symbol.pic for symbol in symbols.buffers] == ["one", "two", "three"]
    assert symbols.new_files == ["new.c"]
    assert len(symbols.original) == 3


@pytest.mark.parametrize(
    ("line", "message"),
    [
        ("g_a_tex; // type:tex", "a tex needs pic:"),
        ("g_a_dl; // type:dl", "file: is for what has no address"),
        ("g_a_dl = 0x09000000; // type:dl file:a.c", "file: is for what has no address"),
        ("g_a_dl = 0x09000000; // type:model", "there is no type 'model'"),
    ],
)
def test_wave_symbol_mistakes(config: Path, line: str, message: str) -> None:
    (config / "wave/a.txt").write_text(line, encoding="utf-8")
    with pytest.raises(SourceError, match=message):
        symbol_files.load_wave("a")


def test_texture_list(config: Path) -> None:
    lines = ["b = 0x40; // raw:32x64 flaw:stray_end", "c;", "d; // raw", "a = 0x0;"]
    (config / "tex/t.txt").write_text("\n".join(lines), encoding="utf-8")
    b, c, d, a = symbol_files.load_textures("t")
    assert (b.start, b.raw_size, b.flaw, b.file) == (0x40, (32, 64), symbol_files.Flaw.STRAY_END, "b.raw.png")
    assert (c.start, c.file) == (None, "c.png")
    assert (d.start, d.file) == (None, "d.raw.png")
    assert (a.start, a.raw_size) == (0, None)


@pytest.mark.parametrize("text", ["a = 0x0; // size:0x10", "a = 0x0; // raw", "a; // flaw:none", "a;\na = 0x0;"])
def test_texture_list_mistakes(config: Path, text: str) -> None:
    (config / "tex/t.txt").write_text(text, encoding="utf-8")
    with pytest.raises(SourceError, match=r"t\.txt:\d: error: a"):
        symbol_files.load_textures("t")


def test_python_deps_follows_imports() -> None:
    deps = python_deps("tools.assets.enemy.compile")
    assert {"tools/assets/enemy/compile.py", "tools/assets/errors.py", "tools/assets/text.py"} <= set(deps)
    assert "tools/assets/enemy/extract.py" not in deps
