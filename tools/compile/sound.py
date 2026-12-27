"""Link a sound bank's encoded samples (.aifc) into .ctl and .tbl files."""

from pathlib import Path

from tools.shared.command_line import errors_to_exit, make_parser
from tools.shared.generated import write_if_changed
from tools.shared.sound.aiff import read_aifc
from tools.shared.sound.banks import PATH, sound_list
from tools.shared.sound.ctl import write_bank
from tools.shared.text import look_up


def compile_bank(name: str, folder: Path) -> tuple[bytes, bytes]:
    bank = look_up(name, sound_list().banks, "bank")
    indices = {instrument.name: index for index, instrument in enumerate(bank.samples)}
    samples = [read_aifc(folder / f"{sample}.aifc") for sample in indices]
    return write_bank(samples, [indices[instrument.sample] for instrument in bank.instruments])


def main() -> None:
    parser = make_parser("Link a sound bank's samples into .ctl and .tbl files.")
    parser.add_argument("bank", help=f"name of the bank in {PATH.name}")
    parser.add_argument("folder", type=Path, help="directory containing the .aifc files")
    parser.add_argument("ctl", type=Path, help="output bank file")
    parser.add_argument("tbl", type=Path, help="output wave table file")
    args = parser.parse_args()
    with errors_to_exit():
        ctl, tbl = compile_bank(args.bank, args.folder)
        write_if_changed(args.ctl, ctl)
        write_if_changed(args.tbl, tbl)


if __name__ == "__main__":
    main()
