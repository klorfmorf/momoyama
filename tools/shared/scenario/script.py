"""
Define the scenario language and its representation in the game. For example:

    *100                              start of message 100 (referenced by number in the code)
    [window_style 1]                  window settings
    Hello, <yellow>Goemon<white>!     text
    [menu]
    [choice *100_1] Yes               continues at *100_1
    [choice *100_2] No
    [/menu]
    *100_1
    if #coins < 5 goto *100_2         variables start with #
    #coins -= 5
    #flag.kyushu_gone = on
    [se 291]                          function call, equivalent to [call name 5]
    end

The game stores each message as an int array of commands (Op), each followed by its arguments.
"""

import re
from collections.abc import Iterator
from enum import IntEnum
from pathlib import Path
from typing import NamedTuple

from tools.shared.scenario.characters import CHARACTERS


class Op(IntEnum):
    """The commands. Comments list their arguments."""

    LET = 0x8004  # variable, Assign, value
    IF = 0x8006  # variable, comparison, value (skips the next command if false)
    END = 0x8008
    JUMP = 0x800A  # label
    CALL = 0x800B  # function
    TEXT = 0x8010  # text
    MENU = 0x8011
    MENU_END = 0x8012
    FLAG_ON = 0x8020  # flag
    FLAG_OFF = 0x8021  # flag
    FLAG_JUMP = 0x8022  # flag, label


# Size in words, including the command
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


class Assign(IntEnum):
    SET = 0x8009
    ADD = 0x8013
    SUBTRACT = 0x8014
    COPY = 0x8015  # From another variable
    SET_ADDRESS = 0x8017


ASSIGNS = {"=": Assign.SET, "+=": Assign.ADD, "-=": Assign.SUBTRACT}

# Comparisons with a constant and with another variable
COMPARES = {"==": 0x8002, "!=": 0x8003, "<": 0x800C, ">": 0x800D, "<=": 0x800E, ">=": 0x800F}
COMPARES_VARIABLE = {
    "==": 0x8030,
    "!=": 0x8031,
    "<": 0x8032,
    ">": 0x8033,
    "<=": 0x8034,
    ">=": 0x8035,
}

# Script commands that compile to multiple game commands (assignments, usually with a function call)
CALL_MESSAGE = "sc_wave_call"  # [call *100] continues with a message in another file
COMMAND_CALLS = {"se": "sc_sd_play", "wait": "sc_wait"}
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

# Text consists of character codes (see tools/shared/scenario/characters.py) and these control codes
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
CONTROL_RE = re.compile("|".join(map(re.escape, CONTROLS)))

# Consecutive lines of text are joined with a NEW_LINE unless the first line ends with one of these
ENDINGS = {CONTROLS[name] for name in ("[close]", "[button]", "[page]")}
CONTINUE = "[cont]"  # Suppresses the NEW_LINE (the next script line continues this line)

EMPTY = "[empty]"
SPACE = "[space]"  # Represents a trailing space
MENU = "[menu]"
MENU_END = "[/menu]"
SECOND_UNIT = "[second scenario]"  # Separates two scenarios stored in the same file
UNIT_ALIGN = 16

# Script variable names and their symbols in the code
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
PAK_HEADER = ("pak_header", "g_pak_header")  # Array, accessed as pak_header[<index>]


class Struct(NamedTuple):
    ctype: str
    variable: str
    header: str


# Structs by script prefix (#save.day refers to g_save.day)
STRUCTS = {
    "save.": Struct("SaveFile", "g_save", "sys/save.h"),
    "sys.": Struct("Sys", "g_sys_real", "sys/sys.h"),
}
# Struct used for names without a prefix (#coins refers to g_stats.coins)
DEFAULT_STRUCT = Struct("SaveStats", "g_stats", "sys/save.h")

WAVE_NOS = "g_scenario_wave_nos"


def script_lines(path: Path) -> Iterator[tuple[int, str]]:
    """
    Yield the number and text of each line, excluding empty lines and comments.

    Only ASCII spaces are stripped, since the Japanese font's full-width space is part of the text.
    """
    for number, line in enumerate(path.read_text(encoding="utf-8").split("\n"), start=1):
        text = line.rstrip(" \t\r")
        if text and not text.startswith("//"):
            yield number, text


def has_character(codes: tuple[int, ...]) -> bool:
    return any(code < len(CHARACTERS) for code in codes)
