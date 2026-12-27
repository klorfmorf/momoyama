"""
Compress and decompress animation tracks, which contain one 16-bit value per frame.

The high byte rarely changes, so values are stored as runs, each preceded by a code byte:

    0x00-0x77   values with the same high byte (followed by the low byte of each value)
    0x78-0xEF   a repeated value (followed by its low byte)
    0xF0-0xFF   full 16-bit values

Codes in the first two groups combine the high byte change (High) with the length of the run. A
length of 0 covers all remaining frames.
"""

from collections.abc import Iterator, Sequence
from enum import IntEnum

from tools.shared.errors import AssetError

REPEAT = 0x78
WORDS = 0xF0


class High(IntEnum):
    """The change of the high byte relative to the previous value."""

    SAME = 0x00
    DOWN = 0x20
    UP = 0x40
    SET = 0x60  # The new high byte follows the code


COUNT_MASK = 0x1F
MAX_COUNT = 31
MAX_COUNT_SET = 23  # A longer SET run would overflow into the codes of the next group
MAX_WORDS = 15
REPEAT_BIAS = 2  # Repeats have at least 3 values, so a stored length of 1 means 3


def compress(values: Sequence[int]) -> bytes:
    return Compressor(values).compress()


def decompress(data: bytes, start: int, frames: int) -> list[int]:
    try:
        return read_runs(iter(data[start:]), frames)
    except StopIteration:
        raise AssetError(f"the keys at offset 0x{start:X} end before frame {frames}") from None


def read_runs(source: Iterator[int], frames: int) -> list[int]:
    values: list[int] = []
    high = 0
    while (remaining := frames - len(values)) > 0:
        code = next(source)

        if code >= WORDS:
            count = code - WORDS
            if count == 0:
                count = remaining
            for _ in range(count):
                high = next(source)
                values.append((high << 8) | next(source))
            continue

        is_repeat = code >= REPEAT
        if is_repeat:
            code -= REPEAT

        match code & ~COUNT_MASK:
            case High.SET:
                high = next(source)
            case High.UP:
                high = (high + 1) & 0xFF
            case High.DOWN:
                high = (high - 1) & 0xFF

        count = code & COUNT_MASK
        if count == 0:
            count = remaining
        elif is_repeat:
            count += REPEAT_BIAS

        if is_repeat:
            values += [(high << 8) | next(source)] * count
        else:
            values += [(high << 8) | next(source) for _ in range(count)]
    return values


class Compressor:
    """
    Divides values into the same runs as the original tool, producing animations identical to
    those in the ROM.

    The original tool is unavailable. Its rules were inferred from the ROM.
    """

    def __init__(self, values: Sequence[int]) -> None:
        self.values = values
        self.out = bytearray()
        self.high = 0  # High byte of the last written value

    def compress(self) -> bytes:
        frame = 0
        while frame < len(self.values):
            mode = self.high_mode(frame, self.high)
            is_last = frame + 1 == len(self.values)
            if self.is_repeat(frame):
                frame += self.add_repeat(frame, mode)
            elif mode is High.SET and self.same_high(frame) == 1 and not is_last:
                frame += self.add_words(frame)
            else:
                frame += self.add_low_bytes(frame, mode)
        return bytes(self.out)

    def high_mode(self, frame: int, previous_high: int) -> High:
        change = ((self.values[frame] >> 8) - previous_high) & 0xFF
        match change:
            case 0:
                return High.SAME
            case 1:
                return High.UP
            case 0xFF:
                return High.DOWN
        return High.SET

    def same_value(self, frame: int) -> int:
        """Count the consecutive frames that have the same value, starting at the current frame."""
        end = frame
        while end < len(self.values) and self.values[end] == self.values[frame]:
            end += 1
        return end - frame

    def same_high(self, frame: int) -> int:
        """Count the consecutive frames that have the same high byte."""
        high = self.values[frame] >> 8
        end = frame
        while end < len(self.values) and (self.values[end] >> 8) == high:
            end += 1
        return end - frame

    def is_zero_to_the_end(self, frame: int, count: int) -> bool:
        """Return whether a run of equal values reaches the last frame and has a low byte of 0."""
        return frame + count == len(self.values) and (self.values[frame] & 0xFF) == 0

    def is_repeat(self, frame: int) -> bool:
        """
        Return whether to start a repeat at the current frame.

        Four equal values always form a repeat. The remaining rules were inferred from the ROM, and
        their purpose is unknown:

        - At the end of the track, two values are sufficient if their low byte is 0.
        - Three values form a repeat only if the high byte changes immediately after them, and
          never at the end of the track.
        """
        count = self.same_value(frame)
        if self.is_zero_to_the_end(frame, count):
            return count >= 2
        if count == 3:
            return self.same_high(frame) == 3 and frame + count < len(self.values)
        return count > 3

    def ends_low_bytes(self, frame: int) -> bool:
        """
        Return whether to end a run of low bytes before the current frame in favor of a repeat.

        This is stricter than is_repeat(). Three equal values end the run only if they are at the
        end of the track and have a low byte of 0. The reason for this is also unknown.
        """
        count = self.same_value(frame)
        return count > 3 or (count == 3 and self.is_zero_to_the_end(frame, count))

    # Each of these methods writes one run and returns its frame count

    def add_repeat(self, frame: int, mode: High) -> int:
        count = self.same_value(frame)
        code = 0
        if frame + count < len(self.values):
            limit = MAX_COUNT_SET if mode is High.SET else MAX_COUNT
            count = min(count, limit + REPEAT_BIAS)
            code = count - REPEAT_BIAS
        self.add_code(REPEAT + mode + code, frame, mode)
        self.out.append(self.values[frame] & 0xFF)
        return count

    def add_low_bytes(self, frame: int, mode: High) -> int:
        same_high = self.same_high(frame)
        count = 1
        while count < same_high and not self.ends_low_bytes(frame + count):
            count += 1

        code = 0
        if frame + count < len(self.values):
            limit = MAX_COUNT_SET if mode is High.SET else MAX_COUNT
            count = min(count, limit)
            code = count
        self.add_code(mode + code, frame, mode)
        self.out += bytes(value & 0xFF for value in self.values[frame : frame + count])
        return count

    def add_code(self, code: int, frame: int, mode: High) -> None:
        self.out.append(code)
        self.high = self.values[frame] >> 8
        if mode is High.SET:
            self.out.append(self.high)

    def add_words(self, frame: int) -> int:
        high = self.high
        end = frame
        while end < len(self.values):
            if self.high_mode(end, high) is not High.SET and self.same_high(end) > 1:
                break
            high = self.values[end] >> 8
            end += 1

        code = 0
        if end < len(self.values):
            end = min(end, frame + MAX_WORDS)
            code = end - frame

        self.out.append(WORDS + code)
        for value in self.values[frame:end]:
            self.out += value.to_bytes(2, byteorder="big")
        self.high = self.values[end - 1] >> 8
        return end - frame
