"""Compile a music script to compressed game data."""

import lzkn64

from tools.shared.bgm.script import parse
from tools.shared.binary import FILE_ALIGN, pad_to
from tools.shared.command_line import compile_file
from tools.shared.sound.banks import sound_list


def compress(data: bytes) -> bytes:
    return pad_to(lzkn64.compress(data), FILE_ALIGN)


if __name__ == "__main__":
    compile_file(
        "Compile a music script (data/<version>/bgm/*.txt) to compressed game data.",
        lambda path: compress(parse(path, sound_list()).data),
    )
