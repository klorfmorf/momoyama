from typing import NamedTuple


class Command(NamedTuple):
    byte: int
    name: str
    arguments: tuple[str, ...]


def command(byte: int, name: str, arguments: str = "") -> Command:
    return Command(byte, name, tuple(arguments.split(", ")) if arguments else ())


COMMANDS = (
    command(0xD0, "tempo", "tempo"),
    command(0xD1, "tempo_move", "ticks, tempo"),
    command(0xD2, "inst", "instrument"),
    command(0xD3, "volume_inst", "volume, instrument"),
    command(0xD4, "volume_inst_pan", "volume, instrument, pan"),
    command(0xD5, "volume", "volume"),
    command(0xD6, "volume_move", "ticks, volume"),
    command(0xD7, "atk_decay", "attack, decay"),
    command(0xD8, "sustain", "sustain"),
    command(0xD9, "release", "release"),
    command(0xDA, "echo_params", "delay, feedback"),
    command(0xDD, "pan", "pan"),
    command(0xDE, "pan_move", "ticks, pan"),
    command(0xDF, "transpose", "+semitones"),
    command(0xE0, "tune", "+tune"),
    command(0xE1, "vibrato", "delay, speed, depth"),
    command(0xE2, "vibrato_fade", "ticks"),
    command(0xE3, "rand", "speed, mask, mask"),
    command(0xE4, "sweep", "delay, ticks, note"),
    command(0xE5, "auto_sweep", "delay, ticks, +semitones"),
    command(0xE6, "portamento", "speed"),
    command(0xE7, "loop_1_start"),
    command(0xE8, "loop_1_end", "count, +volume, +pitch"),
    command(0xE9, "loop_2_start"),
    command(0xEA, "loop_2_end", "count, +volume, +pitch"),
    command(0xEB, "loop_3_start"),
    command(0xEC, "loop_3_end"),
    command(0xED, "bracket_start"),
    command(0xEE, "bracket_end"),
    command(0xEF, "echo", "echo"),
    command(0xF0, "bank", "bank"),
    command(0xF1, "group", "group"),
    command(0xF2, "rest", "ticks"),
    command(0xF3, "tie", "ticks, gate"),
    command(0xFF, "end"),
)
FIRST_COMMAND = 0xD0
END = "end"

SAME_TICKS = 0x68
FIRST_DRUM = 0x48
DRUM_ESCAPE = 0x67
VELOCITY = 0x80

JOINS = frozenset(("loop_1_start", "loop_2_start", "loop_3_start", "bracket_start", "bracket_end"))

NOTES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")


def pitch_name(pitch: int) -> str:
    return f"{NOTES[pitch % 12]}{pitch // 12 - 1}"


PITCHES = {pitch_name(pitch): pitch for pitch in range(0x100)}


def gate_byte(percent: int) -> int:
    return min((percent * 128 + 50) // 100, 127)


PERCENTS = range(101)
PERCENT_BY_GATE = {gate_byte(percent): percent for percent in PERCENTS}
