import argparse
import shutil
from typing import Any


def apply(config: dict[str, Any], args: argparse.Namespace) -> None:
    config["baseimg"] = "expected/build/usa/mnsg.z64"
    config["myimg"] = "build/usa/mnsg.z64"
    config["mapfile"] = "build/usa/mnsg.map"
    config["source_directories"] = ["src", "include"]
    config["objdump_flags"] = ["-Mreg-names=32"]
    for prefix in ("mips-linux-gnu-", "mips64-linux-gnu-", "mips64-elf-"):
        if shutil.which(prefix + "objdump"):
            config["objdump_executable"] = prefix + "objdump"
            break
    config["make_command"] = ["ninja"]
