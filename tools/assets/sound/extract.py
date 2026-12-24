import struct
from concurrent.futures import ProcessPoolExecutor
from typing import Any, NamedTuple

from tools.assets.errors import AssetError
from tools.assets.generated import write_files
from tools.assets.sound.banks import FOLDER, Bank
from tools.assets.sound.compile import MAGIC
from tools.assets.sound.sample import BOOK_LINES, ORDER, PREDICTORS, Loop, Sample, sample_files

WAVE_RAW = 1


class Wave(NamedTuple):
    start: int
    size: int
    loop: Loop | None
    book: tuple[int, ...]


def write_samples(bank: Bank, ctl: bytes, tbl: bytes) -> None:
    waves = read_waves(ctl)
    names = {instrument.name: instrument.rom for instrument in bank.instruments if instrument.rom is not None}
    if missing := [name for name, number in names.items() if number >= len(waves)]:
        raise AssetError(f"{', '.join(missing)}: the original bank only has {len(waves)} instruments")
    chosen = [waves[number] for number in names.values()]
    samples = [Sample(tbl[wave.start : wave.start + wave.size], wave.loop, wave.book) for wave in chosen]
    files: dict[str, bytes] = {}
    with ProcessPoolExecutor() as pool:
        for name, (aiff, table) in zip(names, pool.map(sample_files, samples, chunksize=4), strict=True):
            files |= {f"{name}.aiff": aiff, f"{name}.table": table}
    write_files(FOLDER / bank.name, f"sound/{bank.name}_samples", files)


def read_waves(ctl: bytes) -> list[Wave]:
    def unpack(form: str, place: int) -> tuple[Any, ...]:
        return struct.unpack_from(f">{form}", ctl, place)

    magic, count, bank = unpack("2hI", 0)
    if magic != MAGIC or count != 1:
        raise AssetError("this is no file with one bank")
    (count,) = unpack("h", bank)
    waves = []
    for instrument in unpack(f"{count}I", bank + 12):
        (sounds, sound) = unpack("hI", instrument + 14)
        if sounds != 1:
            raise AssetError(f"an instrument has {sounds} sounds")
        (place,) = unpack("I", sound + 8)
        start, size, kind, _, loop, book = unpack("Ii2B2x2I", place)
        if kind == WAVE_RAW or unpack("2i", book) != (ORDER, PREDICTORS):
            raise AssetError(f"a sample is no ADPCM with {PREDICTORS} predictors")
        values = unpack(f"{8 * BOOK_LINES}h", book + 8)
        waves.append(Wave(start, size, Loop(*unpack("3I", loop)) if loop else None, values))
    return waves
