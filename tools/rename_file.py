import argparse
import os
import re
import subprocess
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

from tools.assets.command_line import errors_to_exit, make_parser
from tools.assets.errors import AssetError
from tools.assets.file_list import PATH as FILE_LIST
from tools.assets.file_list import files
from tools.assets.generated import is_edited, read_record, record_folder, recorded_files
from tools.assets.paths import DATA, RECORDS, ROOT, shown
from tools.assets.rom_files import PATH as ROM_FILE_LIST
from tools.assets.rom_files import rom_files

SUFFIXES = {".c", ".h", ".inc", ".txt", ".yaml", ".py", ".anim"}
FOLDERS = ("config", "data", "include", "src", "configure.py")
WITH_FOLDERS = ("gfx", "tex")
WITH_SOURCES = ("enemy", "ocs", "demo_keys")

type Log = Counter[tuple[str, str]]
type Rules = list[tuple[re.Pattern[str], str]]

SYMBOLS = r"_(?:(?:bss_)?VRAM(?:_END)?|ROM_(?:START|END))"


def rules(old: str, new: str, texture: str, names: list[str]) -> Rules:
    number = re.fullmatch(r"file_(\d+)", old)
    upper = re.sub(r"^FILE_", "", old.upper())
    new_upper = re.sub(r"^FILE_", "", new.upper())
    word = rf"file{number[1]}" if number else old.replace("_", "")
    others = [name.removeprefix(old) for name in names if name.startswith(f"{old}_")]
    part = rf"{old}(?!(?:{'|'.join(others)})(?![A-Za-z0-9]))(?=_)" if others else rf"{old}(?=_)"
    both = [
        (rf"\bFILE_{upper}\b", f"FILE_{new_upper}"),
        (rf"\b([gs]_(?:\w+?_)?){part}" if number else rf"\b([gs]_){part}", rf"\g<1>{new}"),
        (rf"\b{old}(?={SYMBOLS}\b)", new),
        (rf"\b((?:FILE|DECLARE)_\w+\(){old}\b", rf"\g<1>{new}"),
        (rf"\b((?:[A-Z]+\d+A?_)?){word}_?(?=\d\d_\w+tex\b)", rf"\g<1>{texture}"),
        (rf"\b(TEX_(?:[A-Z]+\d+A?_)?){word.upper()}_?(?=\d\d_\w+TEX\b)", rf"\g<1>{texture.upper()}"),
    ]
    if number:
        both.append((rf"\b{old}(?=_|\b)", new))
    return [(re.compile(pattern), replacement) for pattern, replacement in both]


def rename(text: str, path: Path, old: str, new: str, patterns: Rules, log: Log) -> str:
    in_config = path.parts[0] == "config"

    def replace_in(part: str) -> str:
        for pattern, replacement in patterns:
            part = pattern.sub(replacement, part)
        return part

    def word(match: re.Match[str]) -> str:
        changed = replace_in(match[0])
        if changed != match[0]:
            log[match[0], changed] += 1
        return changed

    lines = []
    for line in text.splitlines(keepends=True):
        if in_config and line.lstrip().startswith(("//", "#")):
            lines.append(line)
        else:
            if in_config:
                line = re.sub(rf"(?:(?<=\bname: )|(?<=\bsegment:)){old}\b", new, line)
            line = re.sub(rf'(?<="data/gfx/){old}/{old}(?=\.h")', f"{new}/{new}", line)
            lines.append(re.sub(r"(?<!type:)(?:(?:FILE|DECLARE)_\w+\()?\b\w+\b", word, line))
    return "".join(lines)


def rename_in_list(text: str, old: str, new: str) -> str:
    text = re.sub(rf"^{old}(?!\S)", new, text, flags=re.M)
    return re.sub(
        r"(?:(?<=refs:)|(?<=uses:))\S+", lambda m: ",".join(new if x == old else x for x in m[0].split(",")), text
    )


def source_files() -> list[Path]:
    command = ["git", "ls-files", "--cached", "--others", "--exclude-standard", "--", *FOLDERS]
    out = subprocess.run(command, capture_output=True, text=True, check=True).stdout
    return [path for path in map(Path, sorted(set(out.splitlines()))) if path.suffix in SUFFIXES and path.is_file()]


def own_files() -> list[Path]:
    known = recorded_files(RECORDS)
    if not known:
        raise AssetError("the split did not run yet, so nobody knows which files in data/ were edited; run ninja first")
    tables = DATA / "files"
    paths = (path for path in sorted(DATA.glob("*/**/*")) if path.is_file() and tables not in path.parents)
    return [path.relative_to(ROOT) for path in paths if is_edited(path, known.get(path))]


def new_path(path: Path, old: str, new: str, patterns: Rules) -> Path:
    named = path.with_stem(new) if path.stem == old else path
    match path.parts:
        case ("data", kind, folder, *_) if kind in WITH_FOLDERS:
            if kind == "tex":
                named = path.with_name(rename(path.name, path, old, new, patterns, Counter()))
            return Path("data", kind, new if folder == old else folder, *named.parts[3:])
        case ("data", kind, _) if kind not in WITH_SOURCES:
            return path
        case ("data", _, _, *_, _):
            return path
    return named


@dataclass
class Changes:
    texts: dict[Path, str] = field(default_factory=dict)
    moves: list[tuple[Path, Path]] = field(default_factory=list)
    log: Log = field(default_factory=Counter)

    def write(self) -> None:
        for path, text in self.texts.items():
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
        for path, target in self.moves:
            target.parent.mkdir(parents=True, exist_ok=True)
            path.rename(target)


def check_names(old: str, new: str, texture: str) -> None:
    names = {file.name for file in files()} | rom_files().keys()
    if old not in names:
        raise AssetError(f"there is no file {old} in config/files.txt")
    if not re.fullmatch(r"[A-Za-z][A-Za-z0-9_]*", new) or not re.fullmatch(r"[A-Za-z][A-Za-z0-9]*", texture):
        raise AssetError("that cannot be a name")
    if new.lower() in {name.lower() for name in names}:
        raise AssetError(f"there is a file {new} already")


def find_changes(old: str, new: str, texture: str) -> Changes:
    patterns = rules(old, new, texture, sorted({file.name for file in files()} | rom_files().keys()))
    changes = Changes()
    words: set[str] = set()
    own = own_files()
    for path in [*source_files(), *(path for path in own if path.suffix in SUFFIXES)]:
        text = path.read_bytes().decode("utf-8", "surrogateescape")
        words.update(re.findall(r"\w+", text))
        if path in (shown(FILE_LIST), shown(ROM_FILE_LIST)):
            changed = rename_in_list(text, old, new)
            changes.log[old, new] += changed != text
        else:
            changed = rename(text, path, old, new, patterns, changes.log)
        if changed != text:
            changes.texts[path] = changed
    for path in dict.fromkeys([*source_files(), *own]):
        if (target := new_path(path, old, new, patterns)) != path:
            changes.moves.append((path, target))

    if taken := sorted({after for _, after in changes.log if after in words and after != new and "(" not in after}):
        raise AssetError(f"these names exist already: {', '.join(taken[:10])}")
    if existing := [str(target) for _, target in changes.moves if target.exists()]:
        raise AssetError(f"these files exist already: {', '.join(existing)}")
    return changes


def remove_generated(old: str) -> None:
    folders = {DATA / kind / old for kind in WITH_FOLDERS}
    sources = {RECORDS / kind / f"{old}.sha1" for kind in WITH_SOURCES}
    for record in sorted(RECORDS.rglob("*.sha1")):
        folder = record_folder(record)
        if folder and (folder in folders or record in sources):
            for name, sha1 in read_record(record).items():
                if not is_edited(folder / name, sha1):
                    (folder / name).unlink(missing_ok=True)
            record.unlink()
    for folder in folders:
        if folder.is_dir() and not any(folder.iterdir()):
            folder.rmdir()


def parse_args() -> argparse.Namespace:
    parser = make_parser("Rename a game file everywhere it is used.")
    parser.add_argument("old")
    parser.add_argument("new")
    parser.add_argument("--texture", help="the word for its textures (default: the new name without _)")
    parser.add_argument("--write", action="store_true", help="make the changes")
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    os.chdir(ROOT)
    texture = args.texture or args.new.replace("_", "")
    with errors_to_exit():
        check_names(args.old, args.new, texture)
        changes = find_changes(args.old, args.new, texture)
        if args.write:
            changes.write()
            remove_generated(args.old)

    for before, after in sorted(changes.log):
        print(f"{before}\t{after}")
    for path, target in changes.moves:
        print(f"{path}\t{target}")
    print(f"{'Changed' if args.write else 'Would change'} {len(changes.texts)} files.", file=sys.stderr)


if __name__ == "__main__":
    main()
