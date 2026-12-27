"""Encode text as character codes and reject text that resembles a mistyped command."""

import re
from difflib import get_close_matches

from tools.shared.errors import SourceError
from tools.shared.scenario.characters import CHARACTERS
from tools.shared.scenario.script import CONTROL_RE, CONTROLS, EMPTY, SPACE

BRACKETS = re.compile(r"\[/?(\w+)\]", re.ASCII)
COLOR = re.compile(r"<\w+>", re.ASCII)
COMMAND_LIKE = re.compile(r"[*#].*|(?:if (?:not )?(?:#|flag )|goto ).*|\[[a-z][^\]]*\]")

COLORS = [name for name in CONTROLS if COLOR.fullmatch(name)]
CONTROL_WORDS = [name.strip("[/]") for name in CONTROLS if name.startswith("[")]


def encode_text(text: str) -> tuple[int, ...]:
    if text == EMPTY:
        return ()
    text = text.replace(SPACE, " ")
    check_text(text)

    codes: list[int] = []
    position = 0
    while position < len(text):
        if control := CONTROL_RE.match(text, position):
            codes.append(CONTROLS[control[0]])
            position = control.end()
            continue
        code = CHARACTERS.find(text[position])
        if code < 0:
            raise SourceError(f"the font does not contain the character {text[position]!r}")
        codes.append(code)
        position += 1
    return tuple(codes)


def check_text(text: str) -> None:
    # Replace valid control codes with a placeholder that matches no pattern
    rest = CONTROL_RE.sub("<>", text)
    if COMMAND_LIKE.fullmatch(rest):
        raise SourceError(f"invalid command {text!r}")
    for word in BRACKETS.findall(rest):
        if names := get_close_matches(word.lower(), CONTROL_WORDS, n=1, cutoff=0.75):
            raise SourceError(f"unknown command [{word}] (did you mean [{names[0]}]?)")
    if color := COLOR.search(rest):
        raise SourceError(f"unknown color {color[0]} (expected {' '.join(COLORS)})")
