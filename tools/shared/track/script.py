"""
Define the track format shared by music and sound effects. Each script line is a command or a note:

    inst flute            command and its arguments (COMMANDS marks signed arguments with +)
    C4 24 90% 100         note with duration (in ticks), gate (percentage of duration), and velocity
    C4 24 3/128 100       note with an exact gate, for values between two percentages
    snare 24 90% 100      drum, with the same arguments as a note
    end

In the binary format, a note starts with its pitch, a byte below FIRST_COMMAND. Pitches starting at
FIRST_DRUM are drums. The ticks, gate, and velocity follow, omitting values equal to those of the
previous note:

    pitch + SAME_TICKS       no ticks byte
    velocity + VELOCITY      no gate byte before it
"""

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

FIRST_DRUM = 0x48
DRUM_ESCAPE = 0x67  # The next byte contains the pitch, which does not fit below SAME_TICKS
SAME_TICKS = 0x68
VELOCITY = 0x80

# Playback can reach these from different notes, so the next note must store its ticks and gate
JOINS = frozenset(("loop_1_start", "loop_2_start", "loop_3_start", "bracket_start", "bracket_end"))

NOTES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")


def pitch_name(pitch: int) -> str:
    return f"{NOTES[pitch % 12]}{pitch // 12 - 1}"


PITCHES = {pitch_name(pitch): pitch for pitch in range(0x100)}


# The gate is the audible portion of a note's duration, in 128ths
GATE_ONE = 128
GATES = range(GATE_ONE)
PERCENTS = range(101)


def gate_byte(percent: int) -> int:
    """Convert a percentage to 128ths, rounded to the nearest value and limited to 7 bits."""
    return min((percent * GATE_ONE + 50) // 100, GATES[-1])


# Gates without an equivalent percentage are written as 128ths to preserve the exact byte. Both 99%
# and 100% correspond to 127, which is always decoded as 100%
PERCENT_BY_GATE = {gate_byte(percent): percent for percent in PERCENTS}
