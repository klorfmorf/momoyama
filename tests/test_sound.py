import struct
from pathlib import Path

import pytest

from tools.assets.bgm.extract import Entry
from tools.assets.errors import AssetError, SourceError
from tools.assets.generated import write_files
from tools.assets.sound.banks import Params, SoundList, parse
from tools.assets.sound.codebook import own_codebook, record_path
from tools.assets.sound.compile import Sample, read_aifc, write_bank
from tools.assets.sound.extract import Wave, read_waves
from tools.assets.sound.original import Names
from tools.assets.sound.sample import Loop, extended
from tools.build.sound_segments import bank_segments, bgm_entries

LIST = """\
[bank first] rom:0
added 1 -2 127 16 0 20 64
flute 0 0 127 0 0 20 64  rom:1
low_flute -12 0 127 0 0 20 64  sample:flute

[bank second]
shout

[drums]
kick low_flute -8 26 127 0 0 20 64  rom:3
"""

PARAMS = "0 0 127 0 0 20 64"
BOOK = tuple(range(64))


def parse_text(tmp_path: Path, text: str) -> SoundList:
    path = tmp_path / "sound.txt"
    path.write_text(text, encoding="utf-8")
    return parse(path)


def test_list(tmp_path: Path) -> None:
    sounds = parse_text(tmp_path, LIST)
    assert [bank.name for bank in sounds.banks.values()] == ["first", "second"]
    assert [bank.name for bank in sounds.param_banks] == ["first"]
    assert [instrument.name for instrument in sounds.banks["first"].samples] == ["added", "flute"]
    assert sounds.instruments["added"].params == Params(1, -2, 127, 16, 0, 20, 64)
    assert sounds.instruments["low_flute"].number == 2
    assert sounds.drums["kick"].instrument is sounds.instruments["low_flute"]


@pytest.mark.parametrize(
    ("text", "message"),
    [
        ("", "sound.txt: error: there is no bank"),
        ("flute", "1: error: a bank has to start first"),
        ("[bank a]", "1: error: the bank a has no instrument"),
        ("[bank a] rmo:1\nb", "1: error: 'rmo:1' is no option here; there is rom:"),
        ("[bank a]\nb\n[bank a]\nc", "3: error: there is another bank a"),
        ("[bank a]\nb\nb", "3: error: b is listed twice"),
        ("[bank a]\nb 1 2", "2: error: there have to be 7 numbers, not 2: transpose, detune, attack"),
        ("[bank a]\nb 0 0 128 0 0 20 64", "2: error: attack: '128' is no number from 0 to 127"),
        (f"[bank a]\nb {PARAMS}\nc", "3: error: c: a bank has the 7 numbers for all of its instruments or for none"),
        (f"[bank a]\nb\n[bank c]\nd {PARAMS}", "3: error: the bank c has numbers, so it has to be in front of a"),
        ("[bank a]\nb rom:1\nc rom:1", "3: error: another instrument of the bank is rom:1 already: b"),
        ("[bank a] rom:1\nb\n[bank c] rom:1", "3: error: another bank is rom:1 already: a"),
        (f"[bank a]\nb\n[drums]\nd b {PARAMS} rom:1\ne b {PARAMS} rom:1", "5: error: another drum is rom:1 already: d"),
        ("[bank a]\nb sample:c", "2: error: there is no instrument in the bank a 'c'"),
        ("[bank a]\nb\nc sample:b\nd sample:c", "4: error: c has no sample of its own"),
        ("[bank a]\nb\nc sample:b rom:1", "3: error: c: rom: is where its own sample is"),
        (f"[bank a]\nb\n[drums]\nd c {PARAMS}", "4: error: there is no instrument 'c'"),
        (f"[bank a]\nb\n[drums]\nrest b {PARAMS}", "4: error: rest is a note or a command already"),
        (f"[bank a]\nb\n[drums]\nd b {PARAMS}\n[bank c]", "5: error: the drums have to be the last block"),
    ],
)
def test_list_mistakes(tmp_path: Path, text: str, message: str) -> None:
    with pytest.raises(SourceError) as error:
        parse_text(tmp_path, text)
    assert message in str(error.value)


def test_split_only_depends_on_the_names_of_the_original(tmp_path: Path) -> None:
    lines = Names(parse_text(tmp_path, LIST)).lines()
    assert lines == ["bank 0 first", "instrument 0 1 flute", "drum 3 kick"]
    changed = LIST.replace("1 -2 127", "5 6 100").replace("shout", "shout\nwhisper")
    assert Names(parse_text(tmp_path, changed)).lines() == lines


def book() -> bytes:
    return struct.pack(">2i64h", 2, 4, *BOOK)


def test_bank_round_trip() -> None:
    loop = struct.pack(">3I", 0, 16, 0xFFFFFFFF) + bytes(32)
    samples = [Sample(b"a" * 9, book(), None), Sample(b"b" * 18, book(), loop)]
    ctl, tbl = write_bank(samples, [0, 1, 1])
    assert tbl == (b"a" * 9).ljust(16, b"\0") + (b"b" * 18).ljust(32, b"\0")
    first = Wave(0, 10, None, BOOK)
    second = Wave(16, 18, Loop(0, 16, 0xFFFFFFFF), BOOK)
    assert read_waves(ctl) == [first, second, second]


def aifc(*, rate: int = 44100, loop: tuple[int, int] | None = None) -> bytes:
    def chunk(name: bytes, content: bytes) -> bytes:
        return name + struct.pack(">I", len(content)) + content + bytes(len(content) % 2)

    body = b"AIFC" + chunk(b"COMM", struct.pack(">hIh", 1, 32, 16) + extended(rate) + b"VAPC\0\0")
    body += chunk(b"APPL", b"stoc\x0bVADPCMCODES" + struct.pack(">3h64h", 1, 2, 4, *BOOK))
    body += chunk(b"SSND", bytes(8) + bytes(range(18)))
    if loop:
        body += chunk(b"APPL", b"stoc\x0bVADPCMLOOPS" + struct.pack(">2h3I", 1, 1, *loop, 0xFFFFFFFF) + bytes(32))
    return b"FORM" + struct.pack(">I", len(body)) + body


def test_read_aifc(tmp_path: Path) -> None:
    path = tmp_path / "flute.aifc"
    path.write_bytes(aifc())
    assert read_aifc(path) == Sample(bytes(range(18)), book(), None)
    path.write_bytes(aifc(loop=(0, 32)))
    assert read_aifc(path).loop == struct.pack(">3I", 0, 32, 0xFFFFFFFF) + bytes(32)


@pytest.mark.parametrize(
    ("data", "message"),
    [
        (b"RIFF", "flute.aifc is no .aifc"),
        (aifc(rate=22050), "flute.aiff: the game plays samples with 44100 Hz, and this has another rate"),
        (aifc(loop=(0, 33)), "flute.aiff: the loop is from 0 to 33, but there are 32 samples"),
    ],
)
def test_aifc_mistakes(tmp_path: Path, data: bytes, message: str) -> None:
    path = tmp_path / "flute.aifc"
    path.write_bytes(data)
    with pytest.raises(AssetError) as error:
        read_aifc(path)
    assert str(error.value).endswith(message)


def test_codebook_belongs_to_its_sample(tmp_path: Path) -> None:
    sample, table = tmp_path / "flute.aiff", tmp_path / "flute.table"
    write_files(tmp_path, "sound/first_samples", {sample.name: b"sound", table.name: b"book"}, records=tmp_path)
    record = record_path("first", tmp_path)
    assert own_codebook(sample, record) == b"book"
    sample.write_bytes(b"other sound")
    assert own_codebook(sample, record) is None
    table.write_bytes(b"other book")
    assert own_codebook(sample, record) == b"other book"
    table.unlink()
    assert own_codebook(sample, record) is None


def test_segments_come_from_the_rom(tmp_path: Path) -> None:
    starts = [0x100 + 0x10 * number for number in range(9)]
    samples = [0x200 + 0x10 * number for number in range(8)]
    entries = bytes([2, 0, 0, 0, 6, 1, 3, 0, 7, 0, 3, 1]) + bytes(4 * 92)
    rom = struct.pack(">24I", *starts[:8], *starts[1:], *samples) + bytes(28) + entries
    main = {"subsegments": [[0, "c", "sd_main"], [0, ".data", "sd_main"], [96, ".data", "bgm_tbl"]]}

    segments = bank_segments(rom, main, parse_text(tmp_path, LIST))
    assert segments[0] == {"name": "sound_first_ctl", "type": "bank", "start": 0x100, "align": 16, "tbl": 0x200}
    assert segments[1] == {"name": "sound_removed_1_ctl", "type": "linker_offset", "start": 0x110}
    assert [s["start"] for s in segments if s["name"].startswith("sound_second")] == [0x180, 0x200]
    assert [s["start"] for s in segments] == sorted(s["start"] for s in segments)

    found = bgm_entries(rom, main)
    assert [found[name] for name in ("bgm_10", "bgm_11", "bgm_12")] == [Entry(2, 0, 0), Entry(6, 1, 3), Entry(7, 0, 3)]
    assert len(found) == 95
