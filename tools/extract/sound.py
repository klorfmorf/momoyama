"""
Decode a sound bank's samples into data/<version>/sound/<bank>/.

Each sample is extracted as an .aiff file and a .table file containing its original ADPCM codebook,
which allows the SDK encoder to reproduce the original frames.
"""

import subprocess
import tempfile
from itertools import batched

from tools.shared.errors import AssetError
from tools.shared.generated import to_text
from tools.shared.paths import ROOT
from tools.shared.sound.aiff import aiff
from tools.shared.sound.banks import Bank
from tools.shared.sound.ctl import ORDER, PREDICTORS, read_waves

UNDO = ROOT / "build/tools/vadpcm_undo"  # Built from vadpcm_undo.c by extract.py
FRAME_SIZE = 9  # Size of an ADPCM frame, which decodes to 16 samples
VALUES_PER_LINE = 8


def extract_samples(bank: Bank, ctl: bytes, tbl: bytes) -> dict[str, bytes]:
    waves = read_waves(ctl)
    files = {}
    for instrument in bank.samples:
        if instrument.number >= len(waves):
            raise AssetError(f"bank {bank.name} contains only {len(waves)} instruments in the ROM")
        wave = waves[instrument.number]
        table = table_file(wave.book)
        frames = tbl[wave.start : wave.start + wave.size]
        samples = decode(frames, table)
        files[f"{instrument.name}.aiff"] = aiff(samples, wave.loop)
        files[f"{instrument.name}.table"] = table
    return files


def table_file(book: tuple[int, ...]) -> bytes:
    """Format a codebook using the output format of the SDK's tabledesign."""
    rows = [" ".join(f"{value:5}" for value in row) for row in batched(book, VALUES_PER_LINE)]
    return to_text([str(ORDER), str(PREDICTORS), *rows]).encode()


def decode(data: bytes, table: bytes) -> bytes:
    frame_count = len(data) // FRAME_SIZE
    frames = data[: frame_count * FRAME_SIZE]
    with tempfile.NamedTemporaryFile(suffix=".table") as file:
        file.write(table)
        file.flush()
        result = subprocess.run([UNDO, file.name], input=frames, capture_output=True, check=False)
    if result.returncode:
        raise AssetError(result.stderr.decode().strip())
    return result.stdout
