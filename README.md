# Mystical Ninja Starring Goemon Decompilation

## Building

### Prerequisites

#### 1. Install `uv`

Install [`uv`](https://docs.astral.sh/uv/), which manages Python, project dependencies, and Ninja for the build:

```bash
curl -LsSf https://astral.sh/uv/install.sh | sh
```

#### 2. Install MIPS Binutils and a Host C Compiler

The host C compiler checks the syntax, finds the headers each file uses, and builds the SDK's tools for samples (`vadpcm_enc` and `tabledesign`). The build downloads IDO 5.3, the original compiler, by itself.

**Debian / Ubuntu:**

```bash
sudo apt install build-essential git binutils-mips-linux-gnu
```

**Fedora:**

```bash
sudo dnf install gcc git binutils-mips64-linux-gnu
```

**Arch Linux:**

```bash
sudo pacman -S base-devel
# Also install the mips64-elf-binutils package from the AUR.
```

### Setup and Build

1. Clone the repository along with its submodules:

   ```bash
   git clone https://github.com/klorfmorf/mnsg.git --recurse-submodules
   cd mnsg
   ```

2. Place a copy of your US retail ROM at `config/usa/baserom.z64`.

3. Configure and build the ROM:

   ```bash
   uv run configure.py
   uv run ninja
   ```

   This splits the ROM into `asm/`, `bin/` and `data/`, builds `build/usa/mnsg.z64` and compares its SHA-1 checksum. That ROM has all its files decompressed; `uv run ninja compressed` makes the one that was sold.

### Commands

| Command | Description |
| --- | --- |
| `uv run ninja` | Build the ROM and verify its SHA-1 checksum. |
| `uv run ninja compressed` | Also compress it to `build/usa/mnsg.compressed.z64`, which is identical to the retail ROM. |
| `uv run ninja boot` | Write `build/usa/mnsg.boot.z64` with a header checksum that matches its contents. Use it to run a modified ROM; the SHA-1 check of `uv run ninja` fails for those. |
| `uv run ninja build/usa/src/sys/anime.c.o` | Build a single object file. |
| `uv run ninja overlaycheck` | Only check that no overlay uses something of another one that is not loaded with it. `uv run ninja` and `uv run ninja boot` do it too. |
| `uv run ninja -t clean` | Remove build outputs (pass `-g` to remove downloaded tools and split files as well). |
| `uv run configure.py --profiler` | Then run `uv run ninja`: `build/usa/mnsg.boot.z64` shows the developers' load bars (`src/sys/profiler.c`). Run `uv run configure.py` again to go back to the matching build. |

The files in `data/` can be edited: scripts, textures, models, animations, music and the objects of the stages. A split keeps those that were changed. To get the original of a file back, delete it and run `uv run ninja`.

## Development

### Comparing code

When a change to the code makes the ROM differ, [`asm-differ`](https://github.com/simonlindholm/asm-differ) shows what changed in a function. It needs a copy of a matching build:

```bash
uv run ninja && mkdir -p expected/build && cp -r build/usa expected/build/
uv run ninja asm-differ
uv run --group diff python build/tools/asm-differ-*/diff.py -mwo FUNCTION
```

### Build scripts

`configure.py` writes `build.ninja`. What the build runs is in `tools/build/`, and what extracts and compiles the files in `data/` is in `tools/assets/`, with a folder for each format. `tools/splat_ext/` connects these to [splat](https://github.com/ethteck/splat). To check changes to them:

```bash
uv run --group dev pytest
uv run --group dev ruff check
uv run --group dev mypy
```

To rename a file of the game everywhere, run `uv run python -m tools.rename_file OLD NEW`. It lists the changes; `--write` makes them.
