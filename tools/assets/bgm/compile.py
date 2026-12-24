import lzkn64

from tools.assets.bgm.script import parse
from tools.assets.command_line import compile_file
from tools.assets.sound.banks import sound_list

FILE_ALIGN = 16


def compress(data: bytes) -> bytes:
    compressed = bytes(lzkn64.compress(data))
    return compressed + bytes(-len(compressed) % FILE_ALIGN)


if __name__ == "__main__":
    compile_file(
        "Compile a music script (data/bgm/*.txt) to compressed game data.",
        lambda path: compress(parse(path, sound_list()).data),
    )
