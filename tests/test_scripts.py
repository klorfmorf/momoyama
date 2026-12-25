import re
import struct
from collections.abc import Callable
from pathlib import Path

import pytest

from tools.assets.bgm.compile import compress
from tools.assets.bgm.extract import Entry, bgm_lines, extract_bgm
from tools.assets.bgm.script import Bgm
from tools.assets.bgm.script import parse as parse_bgm
from tools.assets.bgm.tables import ENTRIES, GROUP_ROWS, sizes, tables
from tools.assets.demo_keys.extract import extract_demo_keys
from tools.assets.enemy.compile import compile_objects
from tools.assets.enemy.grid import CAMERA, Grid, GridItem
from tools.assets.errors import AssetError, SourceError
from tools.assets.file_list import File
from tools.assets.ocs.extract import Symbol, extract_ocs, load_symbols
from tools.assets.ocs.header import declarations
from tools.assets.scenario.compile import Compiler
from tools.assets.scenario.extract import Script
from tools.assets.scenario.flags import flags
from tools.assets.scenario.script import Op, wave_order
from tools.assets.se.compile import compile_sounds
from tools.assets.se.extract import extract_sounds
from tools.assets.se.header import header_lines
from tools.assets.sound.banks import SoundList, parse
from tools.assets.sound.original import Names
from tools.assets.track.script import PERCENTS, gate_byte

BGM = """\
bank first
group 2

[track 0]
tempo 120
C#4 24 90% 100
E4 24 90% 100
kick 12 0% 90
inst flute
bank second
inst shout
transpose -3
C4 6 78% 100
sweep 0 6 G4
end

[track 1 unused]
rest 48
tie 12 100%
end"""


SOUND_LIST = """\
[bank first] rom:0
flute 0 0 127 0 0 20 64  rom:0
drum_skin 0 0 127 0 0 20 64  rom:1

[bank second] rom:1
shout rom:0

[bank third] rom:2
whisper rom:0

[drums]
snare drum_skin 0 0 127 0 0 20 64 rom:1
kick drum_skin -8 0 127 0 0 20 64 rom:0
"""


@pytest.fixture
def listed(tmp_path: Path) -> SoundList:
    path = tmp_path / "sound.txt"
    path.write_text(SOUND_LIST, encoding="utf-8")
    return parse(path)


@pytest.fixture
def source(tmp_path: Path) -> Callable[[str], Path]:
    def write(text: str) -> Path:
        path = tmp_path / "test.txt"
        path.write_text(text, encoding="utf-8")
        return path

    return write


type Source = Callable[[str], Path]


def test_bgm_round_trip(source: Source, listed: SoundList) -> None:
    bgm = parse_bgm(source(BGM), listed)
    assert (bgm.bank.name, bgm.group, bgm.played) == ("first", 2, 1)
    names = Names(listed)
    names.drums = {drum.number: drum.name for drum in listed.drums.values()}
    assert "\n".join(bgm_lines(bgm.data, Entry(1, 0, 2), names)) == BGM
    assert "\n".join(extract_bgm(compress(bgm.data), Entry(1, 0, 2), names)) == BGM


def test_names_of_the_original(listed: SoundList) -> None:
    data = bytes([0, 2, 0x48, 24, 115, 100, 0x49 + 0x68, 0xE4, 0xD2, 1, 0xF0, 1, 0xD2, 0, 0xD2, 7, 0xFF])
    assert bgm_lines(data, Entry(1, 0, 0), Names(listed)) == [
        "bank first",
        "",
        "[track 0]",
        "kick 24 90% 100",
        "snare 24 90% 100",
        "inst drum_skin",
        "bank second",
        "inst shout",
        "inst removed_instrument_1_7",
        "end",
    ]


class Track:
    def __init__(self, source: Source, listed: SoundList) -> None:
        self.source = source
        self.listed = listed

    def __call__(self, *lines: str) -> list[int]:
        data = parse_bgm(self.source("\n".join(["bank first", "[track 0]", *lines, "end"])), self.listed).data
        assert data[:2] == bytes([0, 2])
        assert data[-1] == 0xFF
        return list(data[2:-1])


@pytest.fixture
def track(source: Source, listed: SoundList) -> Track:
    return Track(source, listed)


def test_names_have_the_numbers_of_the_list(track: Track) -> None:
    assert track("inst drum_skin", "bank second", "inst shout") == [0xD2, 1, 0xF0, 1, 0xD2, 0]
    assert track("kick 24 90% 100") == [0x49, 24, 115, 100]


def test_notes_leave_out_what_is_the_same(track: Track) -> None:
    first = [60, 24, 115, 100]
    assert track("C4 24 90% 100", "C4 24 90% 100") == [*first, 60 + 0x68, 100 + 0x80]
    assert track("C4 24 90% 100", "C4 12 90% 100") == [*first, 60, 12, 100 + 0x80]
    assert track("C4 24 90% 100", "C4 24 50% 100") == [*first, 60 + 0x68, 64, 100]
    assert track("C4 24 90% 100", "rest 6", "C4 24 90% 100") == [*first, 0xF2, 6, 60 + 0x68, 100 + 0x80]


@pytest.mark.parametrize(
    ("command", "data"),
    [("loop_1_start", [0xE7]), ("loop_3_start", [0xEB]), ("bracket_start", [0xED]), ("bracket_end", [0xEE])],
)
def test_notes_are_whole_where_a_repeat_comes_in(track: Track, command: str, data: list[int]) -> None:
    note = [60, 24, 115, 100]
    assert track("C4 24 90% 100", command, "C4 24 90% 100") == [*note, *data, *note]


def test_notes_go_on_behind_a_loop(track: Track) -> None:
    lines = ["C4 24 90% 100", "loop_1_end 2 0 0", "C4 24 90% 100"]
    assert track(*lines) == [60, 24, 115, 100, 0xE8, 2, 0, 0, 60 + 0x68, 100 + 0x80]


def test_gates() -> None:
    gates = [gate_byte(percent) for percent in PERCENTS]
    assert gates == sorted(gates)
    assert [gate_byte(percent) for percent in (0, 1, 25, 30, 50, 90, 100)] == [0, 1, 32, 38, 64, 115, 127]


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("tempo 1", "1: error: the bank that the tracks start with has to be first, like bank first"),
        ("bank frist", "1: error: there is no bank 'frist'; is it first?"),
        ("bank first\ntempo 1", "2: error: a track has to start first"),
        ("bank first\n[track 1]", "2: error: this has to be track 0"),
        ("bank first\n[track 0]\ntmpo 1", "3: error: there is no command or note 'tmpo'; is it tempo?"),
        ("bank first\n[track 0]\ntempo", "3: error: tempo takes 1 arguments, not 0: tempo"),
        ("bank first\n[track 0]\ntempo 256", "3: error: '256' is no number from 0 to 255"),
        ("bank first\n[track 0]\nsweep 0 6 H4", "3: error: there is no note 'H4'"),
        ("bank first\n[track 0]\nC4 1 1% 1", "3: error: the last track has no end"),
        ("bank first\n[track 0]\nC4 24 90 100", "3: error: '90' is no gate"),
        ("bank first\n[track 0]\nC4 24 101% 100", "3: error: '101%' is no gate"),
        ("bank first\n[track 0]\nC4 24 90%", "3: error: a note is: name ticks gate velocity"),
        ("bank first\n[track 0]\ninst fluet", "3: error: there is no instrument 'fluet'; is it flute?"),
        ("bank first\n[track 0]\ninst shout", "3: error: shout is in the bank second, but here first is set"),
        ("bank second\n[track 0]\nkick 1 1% 1", "3: error: kick is in the bank first, but here second is set"),
        ("bank first\ngroup 9", "2: error: '9' is no number from 1 to 8"),
        ("bank first\ngroup 1\ngroup 2", "3: error: there is another group"),
        ("bank first\n[track 0]\nend\ngroup 1", "4: error: a track has to start first"),
        ("bank first\n[track 0 unused]\nend\n[track 1]", "4: error: the track in front of this is unused"),
        ("bank first\n[track 0 unused]\nend", "3: error: 0 tracks play, but it can only be 1 to 16"),
        (
            "bank first\n" + "\n".join(f"[track {number}]\nend" for number in range(17)),
            "35: error: 17 tracks play, but it can only be 1 to 16",
        ),
        ("bank first", "1: error: there is no track"),
        ("", "1: error: there is no track"),
    ],
)
def test_bgm_mistakes(source: Source, listed: SoundList, text: str, message: str) -> None:
    with pytest.raises(SourceError) as error:
        parse_bgm(source(text), listed)
    assert f"test.txt:{message}" in str(error.value)


def music(listed: SoundList, *entries: tuple[int, int]) -> dict[int, Bgm]:
    bank = listed.banks["second"]
    return {number: Bgm(bank, group, 3, bytes(size)) for number, (group, size) in enumerate(entries, start=0x10)}


def test_bgm_tables(listed: SoundList) -> None:
    files = tables(music(listed, (0, 1), (2, 1), (0, 1), (2, 1)))
    assert files[ENTRIES].decode().splitlines() == [
        "    { 3, 1, 0, 0 },  // 0x10: second",
        "    { 3, 1, 2, 0 },  // 0x11: second",
        "    { 3, 1, 0, 0 },  // 0x12: second",
        "    { 3, 1, 2, 1 },  // 0x13: second",
    ]
    assert files[GROUP_ROWS].decode().splitlines() == [
        "    { 0x00, 0x00, 0x00, 0x00 },  // Group 1",
        "    { 0x11, 0x13, 0x00, 0x00 },  // Group 2",
    ]
    with pytest.raises(AssetError, match="group 1 has 5 BGMs"):
        tables(music(listed, *[(1, 1)] * 5))


@pytest.mark.parametrize(
    ("entries", "slot", "buffer"),
    [
        ([(0, 100)], 0x1800, 0x6000),
        ([(0, 0x6001)], 0x1800, 0x6010),
        ([(1, 0x1800), (1, 0x4800)], 0x1800, 0x6000),
        ([(1, 0x1800), (1, 0x4801)], 0x1800, 0x6010),
        ([(1, 0x3001), (1, 10), (1, 0x100)], 0x3010, 0x6120),
    ],
)
def test_music_fits_into_the_buffer(listed: SoundList, entries: list[tuple[int, int]], slot: int, buffer: int) -> None:
    pieces = music(listed, *entries)
    groups = {1: list(pieces)} if entries[0][0] else {}
    assert sizes(pieces, groups) == (slot, buffer)


SOUNDS_1 = """\
[sound 0x101] priority 10 bank second
[track 0]
C4 24 90% 100
end
[track 1]
rest 3
end

[sound unused] bank second
[track 0]
end
[track 1]
end

[sound 0x100] priority 15 bank second voice 14 tracks_of 0x101"""

SOUNDS_2 = """\
[sound 0x201 0x203-0x2FF] priority 10 bank second per_place
[track 0]
C4 24 90% 100
end

[sound 0x200 0x202] priority 31 bank third voice 15
[track 0]
end"""


@pytest.fixture
def sounds(tmp_path: Path) -> Callable[[str, str], Path]:
    def write(name: str, text: str) -> Path:
        path = tmp_path / f"{name}.txt"
        path.write_text(text, encoding="utf-8")
        return path

    return write


type Sounds = Callable[[str, str], Path]


def test_sounds_to_c(sounds: Sounds, listed: SoundList) -> None:
    assert compile_sounds(sounds("se_tbl_1", SOUNDS_1), listed).splitlines()[2:] == [
        "static unsigned char se_101_track_0[5] = {",
        "    0x3C, 0x18, 0x73, 0x64, 0xFF,",
        "};",
        "",
        "static unsigned char se_101_track_1[3] = {",
        "    0xF2, 0x03, 0xFF,",
        "};",
        "",
        "static unsigned char *se_101_tracks[2] = { se_101_track_0, se_101_track_1 };",
        "",
        "static unsigned char unused_1_track_0[1] = {",
        "    0xFF,",
        "};",
        "",
        "static unsigned char unused_1_track_1[1] = {",
        "    0xFF,",
        "};",
        "",
        "static unsigned char *unused_1_tracks[2] = { unused_1_track_0, unused_1_track_1 };",
        "",
        "SdData g_se_tbl_1_sounds[2] = {",
        "    { 0x2F, 0xE1, { 0, 0 }, (unsigned char *)&se_101_tracks },",
        "    { 0x2A, 0x01, { 0, 0 }, (unsigned char *)&se_101_tracks },",
        "};",
    ]


def test_extract_sounds_with_track_lists(listed: SoundList) -> None:
    start = 0x80001000
    data = bytes([60, 24, 115, 100, 0xFF, 0, 0, 0, 0xF2, 3, 0xFF, 0]) + struct.pack(">2I", start, start + 8)
    data += bytes([0xFF, 0, 0, 0, 0xFF, 0, 0, 0]) + struct.pack(">2I", start + 20, start + 24)
    data += struct.pack(">BBHI", 0x2F, 0xE1, 0, start + 12) + struct.pack(">BBHI", 0x2A, 0x01, 0, start + 12)
    lines = extract_sounds("se_tbl_1", data + bytes(12), start, Names(listed))
    tracks = SOUNDS_1.splitlines()
    assert lines == [
        "[sound 0x100] priority 15 bank second voice 14",
        *tracks[1:7],
        "",
        "[sound 0x101] priority 10 bank second tracks_of 0x100",
        "",
        *tracks[8:13],
    ]


def test_extract_sounds_with_one_track(listed: SoundList) -> None:
    start = 0x80001000
    data = bytes([60, 24, 115, 100, 0xFF, 0, 0, 0, 0xFF, 0, 0, 0])
    rows = [(0x1F, 0xF2, 0, start + 8), (0x8A, 1, 0, start), (0x1F, 0xF2, 0, start + 8), *[(0x8A, 1, 0, start)] * 253]
    data += b"".join(struct.pack(">BBHI", *row) for row in rows)
    assert "\n".join(extract_sounds("se_tbl_2", data, start, Names(listed))) == SOUNDS_2


def test_sound_header(sounds: Sounds, listed: SoundList) -> None:
    lines = header_lines([sounds("se_tbl_1", SOUNDS_1), sounds("se_tbl_2", SOUNDS_2)], listed)
    assert [line for line in lines if line.startswith(("#define", "extern"))] == [
        "#define SE_TBL_1_END 0x102  // Behind the last number",
        "extern SdData g_se_tbl_1_sounds[2];",
        "#define SE_TBL_2_END 0x300  // Behind the last number",
        "extern SdData g_se_tbl_2_sounds[256];",
    ]


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("[track 0]\nend", "1: error: a sound has to start first"),
        ("[sound 0x300] priority 1\n[track 0]\nend", "1: error: the sound has no bank"),
        ("[sound 0x300] priority 32 bank second", "1: error: '32' is no number from 0 to 31"),
        ("[sound 0x300] priority 1 bank second vocie 3", "1: error: 'vocie' is unknown here"),
        ("[sound 0x200] priority 1 bank second", "1: error: 0x200: the numbers of this file are 0x300 to 0x3FF"),
        ("[sound 768] priority 1 bank second", "1: error: '768' is no number of a sound"),
        ("[sound 0x300] priority 1 bank second", "1: error: the sound has 0 tracks, but the sounds of this file"),
        ("[sound 0x300] priority 1 bank second\n[track 0]\nrest 1", "3: error: the last track has no end"),
        (
            "[sound 0x301] priority 1 bank second\n[track 0]\nend",
            " error: there is no sound 0x300. Every number up to 0x301",
        ),
        ("[sound 0x300 0x300] priority 1 bank second\n[track 0]\nend", "1: error: 0x300 is there already, in line 1"),
        ("[sound 0x300] priority 1 bank second tracks_of 0x305", "1: error: 0x305 has no tracks"),
        (
            "[sound 0x300] priority 1 bank second\n[track 0]\nend\n[sound 0x301] priority 1 bank first tracks_of 0x300",
            "4: error: 0x300 has the bank second, so this needs it too",
        ),
        ("[sound unused] priority 1", "1: error: 'priority' is unknown here"),
        (
            "[sound 0x300] priority 1 bank second\n[track 0 unused]\nend",
            "2: error: a track of a sound cannot be unused",
        ),
    ],
)
def test_sound_mistakes(sounds: Sounds, listed: SoundList, text: str, message: str) -> None:
    with pytest.raises(SourceError) as error:
        compile_sounds(sounds("se_tbl_3", text), listed)
    assert f"se_tbl_3.txt:{message}" in str(error.value)


def test_tracks_of_another_sound_need_voices(sounds: Sounds, listed: SoundList) -> None:
    path = sounds("se_tbl_1", SOUNDS_1.replace("voice 14", "voice 15"))
    with pytest.raises(SourceError, match=r"se_tbl_1\.txt:15: error: .* 16 voices, and the 2 tracks start at 15"):
        compile_sounds(path, listed)


@pytest.mark.parametrize("padding", [0, 8])
def test_demo_keys(padding: int) -> None:
    data = struct.pack(">H2bi", 0x8001, -57, 0, 12) + struct.pack(">H2bi", 0, 0, 0, 3) + bytes(8 + padding)
    assert extract_demo_keys("demo_keys_1", data) == [
        '#include "data/demo_keys/demo_keys.h"',
        "",
        "DemoKey g_demo_keys_1[] = {",
        "    { A_BUTTON | R_CBUTTONS, -57, 0, 12 },",
        "    { 0, 0, 0, 3 },",
        "    { 0, 0, 0, 0 },",
        "};",
    ]


def test_demo_keys_mark_an_early_end() -> None:
    lines = extract_demo_keys("demo_keys_1", bytes(8) + struct.pack(">H2bi", 0, 1, 0, 3) + bytes(8))
    assert lines[3:-1] == [
        "    { 0, 0, 0, 0 },  // The demo ends here: the rest is not played.",
        "    { 0, 1, 0, 3 },",
        "    { 0, 0, 0, 0 },",
    ]


@pytest.mark.parametrize(
    ("data", "message"),
    [
        (struct.pack(">H2bi", 0, 0, 0, 3), "the last key is not the end"),
        (struct.pack(">H2bi", 0x8040, 0, 0, 3) + bytes(8), "no button is 0x40"),
    ],
)
def test_demo_keys_mistakes(data: bytes, message: str) -> None:
    with pytest.raises(AssetError, match=message):
        extract_demo_keys("demo_keys_1", data)


def test_ocs(monkeypatch: pytest.MonkeyPatch) -> None:
    symbols = (
        Symbol("3", 0, "ocs_1", "program"),
        Symbol("4", 16, "ocs_1", "steps"),
        Symbol("4", 32, "ocs_1", "buttons"),
    )
    monkeypatch.setattr("tools.assets.ocs.extract.load_symbols", lambda: symbols)
    data = struct.pack(">7hxx", 8, 0, 5, 18, 5, 7, 3)
    data += struct.pack(">3hH3hH", 1, -2, 3, 40, 1, 2, 3, 0x8000 + 40)
    data += struct.pack(">4H8x", 0x8100, 20, 0, 0)
    assert extract_ocs("ocs_1", data) == [
        '#include "data/files/ocs.h"',
        "",
        "short g_ocs_program_3[] = {",
        "    EC_ANIM, 0, 5,",
        "    EC_TURN_PLAYER, 5,  // 3",
        "    EC_GOTO, 3,",
        "};",
        "",
        "OCS_W g_ocs_steps_4[] = {",
        "    { 1, -2, 3, 40 },",
        "    { 1, 2, 3, 40 + OCS_END },",
        "};",
        "",
        "OCS_BUTTON_W g_ocs_buttons_4[] = {",
        "    { A_BUTTON | R_JPAD, 20 },",
        "    { 0, 0 },",
        "};",
    ]


def test_ocs_unknown_command(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setattr("tools.assets.ocs.extract.load_symbols", lambda: (Symbol("3", 0, "ocs_1", "program"),))
    with pytest.raises(AssetError, match="no command 2"):
        extract_ocs("ocs_1", struct.pack(">8h", 2, 0, 0, 0, 0, 0, 0, 0))


def test_ocs_names_are_for_the_original_rom(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setattr("tools.assets.ocs.extract.CONFIG", tmp_path)
    line = "g_ocs_program_163 = 0x08000000; // file:ocs_new type:program"
    (tmp_path / "ocs.txt").write_text(f"\n{line}\n", encoding="utf-8")
    load_symbols.cache_clear()
    with pytest.raises(SourceError, match=r"ocs\.txt:2: error: ocs_new is no file of the original ROM"):
        load_symbols()


def test_ocs_declarations(source: Source) -> None:
    path = source(
        """\
#include "data/files/ocs.h"

static short helper[] = { EC_END, 1 };
extern short g_elsewhere[];

short g_ocs_program_163[] = {
    EC_END, 1,
};

OCS_W g_villager_steps[2] = {
    { 0, 0, 0, 40 + OCS_END },
};

OCS_BUTTON_W g_villager_buttons[]
    = { { 0, 0 } };
"""
    )
    assert declarations(path) == [
        "extern short g_ocs_program_163[];",
        "extern OCS_W g_villager_steps[];",
        "extern OCS_BUTTON_W g_villager_buttons[];",
    ]


def test_ocs_without_programs(source: Source) -> None:
    with pytest.raises(AssetError, match="there is no array"):
        declarations(source("static short program[] = { EC_END, 1 };"))


def test_objects_share_definitions(source: Source) -> None:
    output = compile_objects(
        source(
            "cell 100 100 100\ntree 0 0 0 pos(0,0,0)\ntree 0 0 0 pos(150,0,0) near\ntree 1 0 0 pos(0,0,0) rot(0,9,0)"
        )
    )
    assert re.findall(r"EneDef (\w+)", output) == ["g_test_def_0", "g_test_def_1"]
    assert "{ 0, 0, 0, 0, 9, 0, &g_test_def_1 }," in output
    assert "EneSpawn *g_test_cells[2] = {\n    NULL, g_test_spawns_1,\n};" in output


def test_objects_mistake(source: Source) -> None:
    with pytest.raises(SourceError, match=r"test\.txt:2: error: tree has no pos"):
        compile_objects(source("cell 1 1 1\ntree 0 0 0"))


def test_grid_puts_a_border_into_the_first_cell() -> None:
    grid = Grid.around((10, 10, 10), [GridItem(1, (x, 0, 0), near=True) for x in (0, 20)])
    assert grid.count == (2, 1, 1)
    assert [grid.index((x, 0, 0)) for x in (0, 10, 11, 20)] == [0, 0, 1, 1]


@pytest.mark.parametrize(("near", "count"), [(False, 1), (True, 5)])
def test_grid_reaches_a_camera_in_a_cell(near: bool, count: int) -> None:
    items = [GridItem(1, (0, 0, 0), near=True), GridItem(CAMERA, (50, 0, 0), near=near)]
    assert Grid.around((10, 10, 10), items).count == (count, 1, 1)


SCENARIO = """\
// test

*7
#coins = 5
<yellow>Hello<white>
[space]
world [cont]
it's me,[space]
[open]
[menu]
[choice *7_1] Yes[space]
[choice *7] No
[/menu]
[window_id 1]
[button]
if #coins >= -1 goto *7_1
end
*7_1
if #flag.kyushu_gone goto *7_1
#flag.scenario_trigger_1 = on
[wait 60]
goto *7_1"""


class Symbols:
    def __init__(self, names: dict[int, str]) -> None:
        self.names = names

    def name(self, address: int) -> str:
        return self.names[address]

    def variable(self, address: int) -> str:
        return self.names[address]

    def message_numbers(self, wave: int, address: int) -> list[int]:
        return [7] if address == min(a for a in self.names if self.names[a] == "scenario_message_7") else []

    def wave_at(self, address: int) -> int:
        raise NotImplementedError


def test_scenario_round_trip(source: Source) -> None:
    output = Compiler(source(SCENARIO)).compile()
    base = 0x08000000
    data = b""
    places: dict[str, int] = {}
    for name, body in re.findall(r"unsigned short (\w+)\[\] = \{ (.*?) \};", output):
        places[name] = base + len(data)
        codes = [int(code, 16) for code in body.split(", ")]
        data += struct.pack(f">{len(codes)}H", *codes)
        data += bytes(-len(data) % 4)
    words: list[str] = []
    for name, body in re.findall(r"\bint (\w+)\[\d*\] = \{\n(.*?)\n\};", output, re.DOTALL):
        places[name] = base + len(data) + 4 * len(words)
        words += [word for line in body.splitlines() if line[0] == " " for word in line.strip(" ,").split(", ")]
    others = sorted({word for word in re.findall(r"\(int\)&?([\w.]+)", output) if word not in places})
    places |= {name: 0x80000000 + index for index, name in enumerate(others)}

    def value(word: str) -> int:
        if match := re.fullmatch(r"\(int\)&?([\w.]+)", word):
            return places[match[1]]
        if word.startswith("SAVE_FLAG_"):
            return flags()[word.removeprefix("SAVE_FLAG_").lower()]
        return int(word, 0) & 0xFFFFFFFF

    data += struct.pack(f">{len(words)}I", *map(value, words))

    shown = {"g_scenario_arg_1": "arg_1", "g_scenario_window_id": "window_id", "g_stats.coins": "coins"}
    symbols = Symbols({address: shown.get(name, name) for name, address in places.items()})
    lines = Script(name="test", wave=1, vram=base, data=data, code_symbols=symbols).lines()
    assert [line for line in lines if line] == [line for line in SCENARIO.splitlines() if line]


def test_scenario_ignores_spaces_that_nobody_sees(source: Source) -> None:
    assert Compiler(source("*1  \nHi  \n  \nend")).compile() == Compiler(source("*1\nHi\n\nend")).compile()


def test_scenario_labels_are_arrays(source: Source) -> None:
    output = Compiler(source("*1\ngoto *1_1\n*1_1\ngoto *1")).compile()
    lines = [line for line in output.splitlines() if not line.startswith("#")]
    assert lines[lines.index("static int s_label_1_1[3];") :] == [
        "static int s_label_1_1[3];",
        "",
        "",
        "int scenario_message_1[] = {",
        f"    0x{Op.JUMP:X}, (int)s_label_1_1,",
        f"    0x{Op.END:X},",
        "};",
        "",
        "static int s_label_1_1[3] = {",
        f"    0x{Op.JUMP:X}, (int)scenario_message_1,",
        f"    0x{Op.END:X},",
        "};",
    ]


@pytest.mark.parametrize("label", ["*200", "*200  ", "*0200"])
def test_scenario_goes_to_a_message_of_another_file(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, label: str
) -> None:
    scenarios = [File(number, f"m_{number}", "scenario", 1, 8) for number in (3, 5, 9)]
    monkeypatch.setattr("tools.assets.scenario.compile.files", lambda: scenarios)
    (tmp_path / "m.3.sc").write_text("*100\nHi\n", encoding="utf-8")
    (tmp_path / "m.5.sc").write_text(f"*2\nHi\n{label}\nHi\n", encoding="utf-8")
    script = tmp_path / "m.9.sc"
    script.write_text("*1\n[call *200]\n[call *100]\n[call *1]\n", encoding="utf-8")
    compiler = Compiler(script)
    order = [file.number for file in wave_order(scenarios)]
    places = re.findall(r"&g_scenario_file_ids\[(\d+)\]", compiler.compile())
    assert [order[int(place)] for place in places] == [5, 3, 9]
    assert {path.name for path in compiler.dependencies} == {"m.3.sc", "m.5.sc", "m.9.sc"}


def test_scenario_joins_lines(source: Source) -> None:
    compiler = Compiler(source("*1\nab\ncd"))
    compiler.compile()
    assert list(compiler.units[0].texts) == [(65, 66, 0xFFC4), (67, 68)]
    assert compiler.units[0].blocks[0].commands[-1].words == [f"0x{Op.END:X}"]


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("Hello", "1: error: a message has to start first"),
        ("*1\ngoto *2\nend", "2: error: there is no *2 in this file"),
        ("*1\n[opne]", "2: error: '[opne]' is no command and no text"),
        ("*1\ngoto 1", "2: error: 'goto 1' is no command and no text"),
        ("*1\n#flag.kyushu_gon = on", "2: error: there is no flag 'kyushu_gon'; is it kyushu_gone?"),
        ("*1\n#flag.kyushu_gone = 1", "2: error: a flag is only used like this"),
        ("*1\nif #flag.kyushu_gone == 1 goto *1", "2: error: a flag is only used like this"),
        ("*1\nif not #flag.kyushu_gone goto *1", "2: error: 'if not #flag.kyushu_gone goto *1' is no command"),
        ("*1\n<1>Hi", "2: error: there is no color <1>; the colors are <white_2> <green>"),
        ("*1\n[flag 3 on]", "2: error: '[flag 3 on]' is no command and no text"),
        ("*1\n*1", "2: error: there is another *1"),
        ("*1\n*01", "2: error: there is another *01"),
        ("*1\n*a\n*a", "3: error: there is another *a"),
        ("*a", "1: error: a message has to start first"),
        ("*1\n[pos 1]", "2: error: [pos] takes 2 values"),
        ("*1\n\u3042", "2: error: the font has no"),
    ],
)
def test_scenario_mistakes(source: Source, text: str, message: str) -> None:
    with pytest.raises(SourceError) as error:
        Compiler(source(text)).compile()
    assert f"test.txt:{message}" in str(error.value)
