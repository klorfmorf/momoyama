import subprocess
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.generated import digest, read_record, write_if_changed
from tools.assets.paths import RECORDS


def record_path(bank: str, records: Path = RECORDS) -> Path:
    return records / f"sound/{bank}_samples.sha1"


def own_codebook(sample: Path, record: Path) -> bytes | None:
    path = sample.with_suffix(".table")
    if not path.exists():
        return None
    table = path.read_bytes()
    known = read_record(record)
    is_original = known.get(path.name) == digest(table)
    if is_original and known.get(sample.name) != digest(sample.read_bytes()):
        return None
    return table


def main() -> None:
    parser = make_parser("Write the codebook used to compress a sample.")
    parser.add_argument("sample", type=Path, help="data/sound/<bank>/<name>.aiff")
    parser.add_argument("out", type=Path, help="file to write")
    parser.add_argument("tabledesign", type=Path)
    args = parser.parse_args()
    with errors_to_exit():
        table = own_codebook(args.sample, record_path(args.sample.parent.name))
        if table is None:
            result = subprocess.run([args.tabledesign, args.sample], capture_output=True, check=False)
            if result.returncode:
                raise AssetError(result.stderr.decode().strip())
            table = result.stdout
        write_if_changed(args.out, table)


if __name__ == "__main__":
    main()
