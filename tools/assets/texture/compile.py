from pathlib import Path

import png

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.symbol_files import RAW_SUFFIX, Flaw
from tools.assets.texture import pic, raw
from tools.assets.texture.png_file import from_png


def compile_texture(path: Path, flaw: Flaw | None = None) -> bytes:
    is_raw = path.name.endswith(RAW_SUFFIX)
    if flaw and is_raw == (flaw == Flaw.BLACK_PATHS):
        raise AssetError(f"{path}: error: {flaw} is no flaw of a {'raw texture' if is_raw else 'PIC'}")
    try:
        image = from_png(path.read_bytes(), path.name)
        return raw.encode(image, flaw) if is_raw else pic.encode(image, black_paths=flaw == Flaw.BLACK_PATHS)
    except (AssetError, png.Error) as error:
        raise AssetError(f"{path}: error: {error}") from error


def main() -> None:
    parser = make_parser("Compile a .png texture to game data.")
    parser.add_argument("source", type=Path)
    parser.add_argument("out", type=Path)
    parser.add_argument("--flaw", type=Flaw, choices=list(Flaw), help="a mistake of the original to make again")
    args = parser.parse_args()
    with errors_to_exit():
        data = compile_texture(args.source, args.flaw)
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_bytes(data)


if __name__ == "__main__":
    main()
