# Mystical Ninja Starring Goemon Decompilation

![Decompiled: 100%](https://img.shields.io/badge/decompiled-100%25-brightgreen)

## Building

### Prerequisites

#### 1. Install `uv`

Install [`uv`](https://docs.astral.sh/uv/), which manages Python, project dependencies, and Ninja for the build:

```bash
curl -LsSf https://astral.sh/uv/install.sh | sh
```

#### 2. Install MIPS Binutils and a Host C Compiler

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

2. Place a copy of your retail ROM in its corresponding directory:

   | Version | ROM | `--version` |
   | --- | --- | --- |
   | USA | `config/usa/baserom.z64` | `usa` (default) |
   | Europe | `config/europe/baserom.z64` | `europe` |
   | Japan (Rev 0) | `config/japan_0/baserom.z64` | `japan_0` |
   | Japan (Rev 1) | `config/japan_1/baserom.z64` | `japan_1` |

3. Extract the game assets from your ROM. This only needs to be done once:

   ```bash
   uv run extract.py
   ```

   This generates `data/usa/`, containing everything excluded from the repository (scripts, textures, models, animations, music, and stage objects).

4. Configure and build the game:

   ```bash
   uv run configure.py
   uv run ninja
   ```

   This builds `build/usa/mnsg.compressed.z64` from the source code and `data/usa/`, producing a ROM identical to the retail version. The build does not require the original ROM.

To build a version other than USA, pass the `--version` flag to both commands (for example, `uv run extract.py --version europe` and `uv run configure.py --version europe`). Its files are placed in directories named after that version instead of `usa`.

### Commands

| Command | Description |
| --- | --- |
| `uv run extract.py` | Extract assets into `data/usa/`. Existing modified files are preserved (pass `--force` to delete `data/usa/` first). |
| `uv run ninja` | Build `build/usa/mnsg.compressed.z64` and verify its SHA-1 checksum. If the game has been modified, a mismatch warning is emitted, though the ROM can still be run. `build/usa/mnsg.z64` is the uncompressed ROM. |
| `uv run ninja -t clean` | Remove build outputs (pass `-g` to remove downloaded tools as well). |

### Editor

The editor changes the game without a terminal or a code editor. It runs in the browser:

| System | Start |
| --- | --- |
| Windows | Double-click `editor.bat`. It requires the [Windows Subsystem for Linux](https://learn.microsoft.com/windows/wsl/install). |
| Linux | Run `./editor.sh`, or `uv run editor.py` if `uv` is installed. |

On the first start, the editor installs the prerequisites, asks for the ROM, extracts the assets, and builds the game.

| Page | Purpose |
| --- | --- |
| Stages | Place objects, enemies, and exits, choose the model, music, fog, and backdrop, and exchange the stage model with Blender as `.glb` files |
| Movements | Edit the paths of people and the recorded input of demos |
| Textures | Paint textures and palettes, or replace them with `.png` files |
| Dialogue | Edit the scripts with a preview of the text box |
| Music, Sound effects | Edit tracks in a piano roll and import MIDI files |
| Instruments | Replace samples and change their loops and envelopes |
| Name sounds | Listen to the instruments and drums one by one and name them |

**Test this stage** builds a copy of the game that starts in the open stage. **Build and play** builds the full game, which can also be saved as a `.bps` patch.

The editor changes the files in `data/usa/` and `src/`, which can still be edited by hand. It keeps the original of each changed file in `.editor/`, and the start page can restore them.

### Changing the Game

Edit the files in `src/` and `data/usa/`, then run `uv run ninja`.

| Task | Action |
| --- | --- |
| Add a texture | Place its `.png` in a subdirectory of `data/usa/tex/` and register it in that directory's `textures.h`. |
| Apply a texture to a model | Add a buffer for the texture to `textures.h` in the model's subdirectory under `data/usa/gfx/`. |
| Add a model or animation | Place its `.c` or `.anim` file in a subdirectory of `data/usa/gfx/` and add it to that directory's `.ld` file. |
| Add a `.c` file | Place it in a subdirectory of `src/` and add it to that directory's `files.txt`. |
| Add a file | Register it in `include/files.h` and place its contents in `data/usa/` or `src/`. |
| Replace an audio sample | Replace its `.aiff` file in `data/usa/sound/` and delete the accompanying `.table` file. |
| Add an instrument | Add it to `data/usa/sound/sound.txt` and place its `.aiff` file alongside the other samples in its bank. |

### Tools

Extraction and building are separate processes that share only the assets in `data/usa/` and the utilities in `tools/shared/`.

| Directory | Used by | Purpose |
| --- | --- | --- |
| `tools/extract/` | `extract.py` | Converts ROM files into the assets in `data/usa/` |
| `tools/configure/` | `configure.py` | Reads `spec` and `include/files.h` to generate the linker script |
| `tools/compile/` | `ninja` | Compiles C source files and assets in `data/usa/` |
| `tools/link/` | `ninja` | Combines each segment's code before the final link |
| `tools/editor/` | `editor.py` | Serves the editor to the browser |
| `tools/shared/` | All | File formats, ROM compression, and checksums |

### ROM Layout

The `spec` file defines the ROM segments using the `makerom` format from the Nintendo 64 SDK:

```
beginseg
    name    "douchu_obj"
    flags   OBJECT
    after   "main"
    include "douchu_obj.o"
endseg
```

This places the `douchu_obj` segment in memory immediately after `main`. `douchu_obj.o` is linked from the files listed in `src/douchu/files.txt`.

`configure.py` reads `spec` to generate the linker script `build/usa/mnsg.ld`. It also generates the segment definitions for audio data and most entries in `include/files.h`, which `spec` includes from `build/usa/spec/`. The build fails if the file ordering in `spec` does not match `include/files.h`.