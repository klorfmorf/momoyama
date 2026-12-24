import re
from collections.abc import Iterator, Sequence
from enum import IntEnum
from pathlib import Path
from typing import NamedTuple


class Op(IntEnum):
    LET = 0x8004
    IF = 0x8006
    END = 0x8008
    JUMP = 0x800A
    CALL = 0x800B
    TEXT = 0x8010
    MENU = 0x8011
    MENU_END = 0x8012
    FLAG_ON = 0x8020
    FLAG_OFF = 0x8021
    FLAG_JUMP = 0x8022


OP_WORDS = {
    Op.LET: 4,
    Op.IF: 4,
    Op.END: 1,
    Op.JUMP: 2,
    Op.CALL: 2,
    Op.TEXT: 2,
    Op.MENU: 1,
    Op.MENU_END: 1,
    Op.FLAG_ON: 2,
    Op.FLAG_OFF: 2,
    Op.FLAG_JUMP: 3,
}

ASSIGNS = {"=": 0x8009, "+=": 0x8013, "-=": 0x8014}
SET = ASSIGNS["="]
COPY = 0x8015
SET_ADDRESS = 0x8017

COMPARES = {"==": 0x8002, "!=": 0x8003, "<": 0x800C, ">": 0x800D, "<=": 0x800E, ">=": 0x800F}
COMPARES_VARIABLE = {symbol: 0x8030 + index for index, symbol in enumerate(COMPARES)}

TEXT_END = 0xFFFF
NEW_LINE = 0xFFC4
CONTROLS = {
    "[close]": 0xFFB9,
    "[open]": 0xFFBA,
    "[clear]": 0xFFC1,
    "[button]": 0xFFC2,
    "[page]": 0xFFC3,
    "[nl]": NEW_LINE,
    "[/zoom]": 0xFFC7,
    "[zoom]": 0xFFC8,
    "[/spin]": 0xFFC9,
    "[spin]": 0xFFCA,
    "[wide]": 0xFFCB,
    "[narrow]": 0xFFCC,
    "[/blink]": 0xFFCD,
    "[blink]": 0xFFCE,
    "<white_2>": 0xFFDB,
    "<green>": 0xFFDC,
    "<blue>": 0xFFDD,
    "<red>": 0xFFDE,
    "<yellow>": 0xFFDF,
    "<white>": 0xFFE0,
}
CONTROL_NAMES = {code: name for name, code in CONTROLS.items()}
CONTROL_RE = re.compile("|".join(map(re.escape, CONTROLS)))
FIRST_CHARACTER = " "
CHARACTER_COUNT = 0x5F

ENDINGS = {CONTROLS[name] for name in ("[close]", "[button]", "[page]")}
CONTINUE = "[cont]"
EMPTY = "[empty]"
SPACE = "[space]"
MENU_END = "[/menu]"
SECOND_UNIT = "[second scenario]"

VARIABLES = {
    "arg_1": "g_scenario_arg_1",
    "arg_2": "g_scenario_arg_2",
    "arg_3": "g_scenario_arg_3",
    "arg_4": "g_scenario_arg_4",
    "result": "g_scenario_result",
    "no_cancel": "g_scenario_no_cancel",
    "window_id": "g_scenario_window_id",
    "window_x": "g_scenario_window_x",
    "window_y": "g_scenario_window_y",
    "window_style": "g_scenario_window_style",
    "window_effect": "window_effect",
    "chars_per_frame": "g_scenario_chars_per_frame",
    "char_wait": "g_scenario_char_wait",
    "face_id": "g_scenario_face_id",
    "status": "g_scenario_status",
    "inn_room": "g_scenario_flags_inn_room",
}
FLAG_PREFIX = "flag."
PAK_HEADER = ("pak_header", "g_pak_header")


class Struct(NamedTuple):
    ctype: str
    variable: str
    header: str


STRUCTS = {
    "save.": Struct("SaveFile", "g_save", "sys/save.h"),
    "sys.": Struct("Sys", "g_sys_real", "sys/sys.h"),
    "": Struct("SaveStats", "g_stats", "sys/save.h"),
}

SETTINGS = {
    "window_style": ("window_style",),
    "window_id": ("window_id",),
    "pos": ("window_x", "window_y"),
    "speed": ("chars_per_frame", "char_wait"),
    "face": ("face_id",),
}
FACES = {
    "goemon": 0,
    "ebisumaru": 2,
    "sasuke": 4,
    "yae": 6,
    "shalon": 8,
    "baron": 10,
    "colon": 12,
    "danshin": 14,
    "polon": 16,
    "impact": 18,
    "korezou": 20,
    "koryuta": 22,
    "monoshiri": 24,
    "omitsu": 26,
    "ranko": 28,
    "none": 0x100,
}

COMMAND_CALLS = {"se": "sc_sd_play", "wait": "sc_wait"}
CALL_MESSAGE = "sc_wave_call"

WAVE_TABLE = "g_scenario_file_ids"


def wave_order[T](scenarios: Sequence[T]) -> list[T]:
    return [*scenarios[1:], *scenarios[:1]]


def script_lines(path: Path) -> Iterator[tuple[int, str]]:
    for number, line in enumerate(path.read_text(encoding="utf-8").split("\n"), start=1):
        if line.strip() and not line.startswith("//"):
            yield number, line.rstrip()


def has_character(codes: tuple[int, ...]) -> bool:
    return any(code < CHARACTER_COUNT for code in codes)


def script_name(source: str) -> str:
    return f"{re.sub(r'^m_', 'm.', source)}.sc"
