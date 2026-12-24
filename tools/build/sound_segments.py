import struct
from collections import Counter
from collections.abc import Iterator
from typing import Any

from tools.assets.bgm.extract import Entry
from tools.assets.errors import AssetError
from tools.assets.sound.banks import SoundList
from tools.assets.text import look_up

ALIGN = 16

BANK_COUNT = 8
BANK_TABLES = struct.Struct(f">{3 * BANK_COUNT}I")

GROUPS_SIZE = 8 + 5 * 4
FIRST_BGM = 0x10
BGM_COUNT = 95
ENTRY = struct.Struct(">4B")
NOT_IN_ROM = Entry(0, 0, 0)


def bank_segments(rom: bytes, main: dict[str, Any], sounds: SoundList) -> list[dict[str, Any]]:
    addresses = BANK_TABLES.unpack_from(rom, data_start(main, "sd_main"))
    starts, ends, samples = (addresses[i : i + BANK_COUNT] for i in range(0, len(addresses), BANK_COUNT))
    for bank in sounds.banks.values():
        if bank.rom is not None and bank.rom >= BANK_COUNT:
            raise AssetError(f"the bank {bank.name}: the original game only has {BANK_COUNT} banks")
    names = {bank.rom: bank.name for bank in sounds.banks.values()}
    added = [bank.name for bank in sounds.banks.values() if bank.rom is None]

    def half(suffix: str, places: tuple[int, ...]) -> Iterator[dict[str, Any]]:
        for number, start in enumerate(places):
            if number in names:
                more = {"tbl": samples[number]} if suffix == "ctl" else {}
                yield segment(names[number], suffix, start, more)
            else:
                yield {"name": f"sound_removed_{number}_{suffix}", "type": "linker_offset", "start": start}

    return [
        *half("ctl", starts),
        *(segment(name, "ctl", ends[-1], {}) for name in added),
        *(segment(name, "tbl", samples[0], {}) for name in added),
        *half("tbl", samples),
    ]


def segment(bank: str, half: str, start: int, more: dict[str, int]) -> dict[str, Any]:
    return {"name": f"sound_{bank}_{half}", "type": "bank", "start": start, "align": ALIGN, **more}


def bgm_entries(rom: bytes, main: dict[str, Any]) -> dict[str, Entry]:
    start = data_start(main, "bgm_tbl") + GROUPS_SIZE
    entries: dict[str, Entry] = {}
    slots: Counter[int] = Counter()
    for number, (*values, slot) in enumerate(ENTRY.iter_unpack(rom[start : start + BGM_COUNT * ENTRY.size]), FIRST_BGM):
        entry = Entry(*values)
        if slot != (slots[entry.group] if entry.group else 0):
            raise AssetError(f"BGM 0x{number:X} is not in the slot that its number gives")
        slots[entry.group] += 1
        entries[f"bgm_{number:x}"] = entry
    return entries


def data_start(main: dict[str, Any], file: str) -> int:
    parts = {part[2]: part[0] for part in main["subsegments"] if isinstance(part, list) and part[1] == ".data"}
    start: int = look_up(file, parts, "data of")
    return start
