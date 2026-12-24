# Mystical Ninja Starring Goemon Decompilation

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

2. Place a copy of your US retail ROM at `config/usa/baserom.z64`.

3. Configure and build the ROM:

   ```bash
   uv run configure.py
   uv run ninja
   ```

   This splits the ROM into `asm/`, `bin/` and `data/`, builds `build/usa/mnsg.z64` and compares its SHA-1 checksum. The built ROM has all its files decompressed. If you run `uv run ninja compressed` it will build a ROM identical to the retail release.

### Commands

| Command | Description |
| --- | --- |
| `uv run ninja` | Build the ROM and verify its SHA-1 checksum. If you changed the game, the check fails, but you can still run `build/usa/mnsg.z64`. |
| `uv run ninja compressed` | Also compress it to `build/usa/mnsg.compressed.z64`, which is identical to the retail ROM. |
| `uv run ninja overlaycheck` | Only check that no overlay uses something of another one that is not loaded with it. |
| `uv run ninja -t clean` | Remove build outputs (pass `-g` to remove downloaded tools and split files as well). |

The files in `data/` can be edited: scripts, textures, models, animations, music and the objects of the stages. Re-splitting keeps those that were changed. To get the original of a file back, delete it and run `uv run ninja`.

To rename a file of the game everywhere, run `uv run python -m tools.rename_file OLD NEW`. It lists the changes; `--write` makes them.
