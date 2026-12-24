import subprocess
import sys
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.generated import forget_files, recorded_files
from tools.assets.paths import RECORDS, shown


def missing_files(records: Path = RECORDS) -> list[Path]:
    return [path for path in recorded_files(records) if not path.exists()]


def main() -> None:
    parser = make_parser("Split the ROM again if a split file is missing.")
    parser.add_argument("yaml", type=Path, help="the configuration of the split")
    parser.add_argument("stamp", type=Path, help="file to touch")
    args = parser.parse_args()
    with errors_to_exit():
        if missing := missing_files():
            print(f"restore: {', '.join(str(shown(path)) for path in missing[:5])}{', ...' * (len(missing) > 5)}")
            code = subprocess.run([sys.executable, "-m", "splat", "split", str(args.yaml)], check=False).returncode
            if code:
                sys.exit(code)
            forget_files(missing_files())
        args.stamp.parent.mkdir(parents=True, exist_ok=True)
        args.stamp.touch()


if __name__ == "__main__":
    main()
