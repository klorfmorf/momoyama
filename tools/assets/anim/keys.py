from collections.abc import Sequence
from enum import IntEnum

REPEAT = 0x78
WORD = 0xF0


class High(IntEnum):
    SAME = 0x00
    DOWN = 0x20
    UP = 0x40
    SET = 0x60


COUNT_MASK = 0x1F
WORD_COUNT_MASK = 0xF
MAX_WORDS = 15
MAX_COUNT = 31
MAX_COUNT_SET = 23
REPEAT_BIAS = 2

MIN_REPEAT = 4
ZEROS_BEHIND = 2


def high_byte(value: int) -> int:
    return value >> 8


def high_mode(high: int, previous: int) -> High:
    return {0: High.SAME, 1: High.UP, 0xFF: High.DOWN}.get(high - previous & 0xFF, High.SET)


class Compressor:
    def __init__(self, values: Sequence[int]) -> None:
        self.values = values
        self.out = bytearray()
        self.high = 0

    def compress(self) -> bytes:
        frame = 0
        while frame < len(self.values):
            mode = high_mode(high_byte(self.values[frame]), self.high)
            if self.is_repeat(frame):
                frame += self.add_repeat(frame, mode)
            elif mode is High.SET and self.same_high(frame) == 1 and frame + 1 < len(self.values):
                frame += self.add_words(frame)
            else:
                frame += self.add_literal(frame, mode)
        return bytes(self.out)

    def same_value(self, frame: int) -> int:
        end = frame
        while end < len(self.values) and self.values[end] == self.values[frame]:
            end += 1
        return end - frame

    def same_high(self, frame: int) -> int:
        end = frame
        while end < len(self.values) and high_byte(self.values[end]) == high_byte(self.values[frame]):
            end += 1
        return end - frame

    def reaches_zeros(self, frame: int, count: int) -> bool:
        return frame + count == len(self.values) and self.values[frame] & 0xFF == 0

    def is_repeat(self, frame: int) -> bool:
        count = self.same_value(frame)
        if self.reaches_zeros(frame, count):
            return count + ZEROS_BEHIND >= MIN_REPEAT
        is_all_of_high = count == self.same_high(frame) and frame + count < len(self.values)
        return count >= MIN_REPEAT or (count == MIN_REPEAT - 1 and is_all_of_high)

    def ends_literal(self, frame: int) -> bool:
        count = self.same_value(frame)
        return count >= MIN_REPEAT or (count == MIN_REPEAT - 1 and self.reaches_zeros(frame, count))

    def add_repeat(self, frame: int, mode: High) -> int:
        count = self.same_value(frame)
        is_last = frame + count == len(self.values)
        if not is_last:
            count = min(count, (MAX_COUNT_SET if mode is High.SET else MAX_COUNT) + REPEAT_BIAS)
        self.add_code(REPEAT + mode + (0 if is_last else count - REPEAT_BIAS), frame, mode)
        self.out.append(self.values[frame] & 0xFF)
        return count

    def add_literal(self, frame: int, mode: High) -> int:
        limit = self.same_high(frame)
        count = 1
        while count < limit and not self.ends_literal(frame + count):
            count += 1
        is_last = frame + count == len(self.values)
        if not is_last:
            count = min(count, MAX_COUNT_SET if mode is High.SET else MAX_COUNT)
        self.add_code(mode + (0 if is_last else count), frame, mode)
        self.out += bytes(value & 0xFF for value in self.values[frame : frame + count])
        return count

    def add_code(self, code: int, frame: int, mode: High) -> None:
        self.out.append(code)
        self.high = high_byte(self.values[frame])
        if mode is High.SET:
            self.out.append(self.high)

    def add_words(self, frame: int) -> int:
        end = frame
        while end < len(self.values):
            high = high_byte(self.values[end])
            if high_mode(high, self.high) is not High.SET and self.same_high(end) > 1:
                break
            self.high = high
            end += 1
        is_last = end == len(self.values)
        if not is_last:
            end = min(end, frame + MAX_WORDS)
        self.out.append(WORD + (0 if is_last else end - frame))
        for value in self.values[frame:end]:
            self.out += value.to_bytes(2)
        self.high = high_byte(self.values[end - 1])
        return end - frame


def compress(values: Sequence[int]) -> bytes:
    return Compressor(values).compress()


def decompress(data: bytes, start: int, frames: int) -> tuple[list[int], int]:
    values: list[int] = []
    pos = start
    high = 0

    def byte() -> int:
        nonlocal pos
        pos += 1
        return data[pos - 1]

    while (left := frames - len(values)) > 0:
        code = byte()
        if code >= WORD:
            count = code & WORD_COUNT_MASK or left
            values += [byte() << 8 | byte() for _ in range(count)]
            high = high_byte(values[-1])
            continue
        is_repeat = code >= REPEAT
        code -= REPEAT if is_repeat else 0
        match code & ~COUNT_MASK:
            case High.SET:
                high = byte()
            case High.UP:
                high = high + 1 & 0xFF
            case High.DOWN:
                high = high - 1 & 0xFF
        count = code & COUNT_MASK
        if is_repeat:
            values += [high << 8 | byte()] * (count + REPEAT_BIAS if count else left)
        else:
            values += [high << 8 | byte() for _ in range(count or left)]
    return values, pos
