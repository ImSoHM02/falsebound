#!/usr/bin/env python3

###
# Sets up effect REL modules for decompilation (docs/rel-modules.md, "Recipe").
#
# Usage:
#   python3 tools/module_setup.py add b002 z310 ...     # step 1 (or: add --all)
#   ninja                                               # dtk analyses the modules
#   python3 tools/module_setup.py splits b002 z310 ...  # step 2
#   python3 tools/module_setup.py status                # which modules are configured / matched
#
# add     appends the modules to config/GYFEA4/config.yml (`modules:`) and to
#         config/GYFEA4/modules.sha1 (the hash the rebuilt REL must have).
#         `ninja` then makes dtk write config/GYFEA4/<name>/symbols.txt and
#         splits.txt (its own analysis: functions and the module's data labels).
# splits  rewrites <name>/splits.txt to one unit, effect/<name>.c, that covers
#         every section of the module (the unit the source file reproduces),
#         and marks the module's data labels and helper functions `scope:local`: dtk would otherwise
#         put them into the linker script's FORCEACTIVE list, and a label that
#         the compiler does not emit under that name makes mwld warn.
#
# Needs the sliced RELs (orig/GYFEA4/modules/<name>.rel, made by `ninja` or
# tools/slice_modules.py).
###

import argparse
import re
import struct
import sys
from pathlib import Path
from typing import List

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools import slice_modules  # noqa: E402

VERSION = "GYFEA4"
CONFIG_DIR = Path("config") / VERSION
CONFIG_YML = CONFIG_DIR / "config.yml"
MODULES_SHA1 = CONFIG_DIR / "modules.sha1"
EFFECT_DIR = Path("orig") / VERSION / "files" / "effect"
MODULE_DIR = Path("orig") / VERSION / "modules"


def write(path: Path, text: str) -> None:
    path.write_bytes(text.encode())  # LF line endings on every platform


def configured_names() -> List[str]:
    return re.findall(r"^- object: modules/(\w+)\.rel", CONFIG_YML.read_text(), re.M)


def cmd_add(names: List[str]) -> None:
    modules = {m.name: m for m in slice_modules.scan_all(EFFECT_DIR)}
    archives = {}
    for letter, file_name, size, sha1 in slice_modules.ARCHIVES:
        archives[letter] = (EFFECT_DIR / file_name).read_bytes()
    have = set(configured_names())
    yml = CONFIG_YML.read_text()
    sha = MODULES_SHA1.read_text() if MODULES_SHA1.is_file() else ""
    if not yml.endswith("\n"):
        yml += "\n"
    for name in names:
        m = modules.get(name)
        if m is None:
            sys.exit(f"unknown module {name} (valid: b000..b182, z008.. etc; see tools/slice_modules.py --list)")
        if name in have:
            print(f"{name}: already configured")
            continue
        blob = archives[m.letter][m.offset : m.offset + m.size]
        digest = slice_modules.sha1_of(blob)
        yml += (
            f"- object: modules/{name}.rel\n"
            f"  hash: {digest}\n"
            f"  symbols: config/{VERSION}/{name}/symbols.txt\n"
            f"  splits: config/{VERSION}/{name}/splits.txt\n"
        )
        sha += f"{digest}  build/{VERSION}/{name}/{name}.rel\n"
        print(f"{name}: added (REL id {m.header_id})")
    write(CONFIG_YML, yml)
    write(MODULES_SHA1, sha)
    print("next: ninja, then `python tools/module_setup.py splits <names>`")


def cmd_splits(names: List[str]) -> None:
    for name in names:
        rel_path = MODULE_DIR / f"{name}.rel"
        splits_path = CONFIG_DIR / name / "splits.txt"
        symbols_path = CONFIG_DIR / name / "symbols.txt"
        if not rel_path.is_file() or not splits_path.is_file() or not symbols_path.is_file():
            sys.exit(f"{name}: run `ninja` after `add` first (needs {rel_path}, {splits_path}, {symbols_path})")
        rel = rel_path.read_bytes()
        num_sections, section_info = struct.unpack(">2I", rel[0x0C:0x14])
        sizes = [struct.unpack_from(">II", rel, section_info + i * 8)[1] for i in range(num_sections)]
        text = splits_path.read_text()
        header = text.split("\neffect/")[0].rstrip("\n") + "\n"
        names_in_order = [
            line.split()[0]
            for line in header.splitlines()
            if line.startswith("\t") and "type:" in line
        ]
        present = [i for i in range(1, num_sections) if sizes[i] > 0]
        if len(present) != len(names_in_order):
            sys.exit(f"{name}: section list of splits.txt does not match the REL header")
        unit = [f"\neffect/{name}.c:"]
        for index, section in zip(present, names_in_order):
            if section in (".ctors", ".dtors"):
                continue  # mwld makes these 4-byte terminators itself
            unit.append(f"\t{section:<11} start:0x00000000 end:0x{sizes[index]:08X}")
        write(splits_path, header + "\n".join(unit) + "\n")
        # data labels are not referenced by the linker script, so they must not be global
        symbols = symbols_path.read_text()
        out = []
        for line in symbols.splitlines():
            if re.match(r"lbl_\w+ = \.\w+:0x[0-9A-Fa-f]+; // type:object", line) and "scope:" not in line:
                line = line.replace(" size:", " scope:local size:", 1) if " size:" in line else line
            elif re.match(r"\w+ = \.text:0x[0-9A-Fa-f]+; // type:function size:0x[0-9A-Fa-f]+$", line) and not line.startswith("_"):
                line += " scope:local"  # the module's functions are static in the C source
            out.append(line)
        write(symbols_path, "\n".join(out) + "\n")
        print(f"{name}: unit effect/{name}.c written")
    print("next: create src/effect/<name>.c, then `python configure.py && ninja`")


def cmd_status() -> None:
    cfg = CONFIG_YML.read_text()
    matching = re.search(r"^effect_matching = \{(.*?)\}", Path("configure.py").read_text(), re.M)
    done = set(re.findall(r'"(\w+)"', matching.group(1))) if matching else set()
    names = configured_names()
    print(f"{len(names)} configured modules, {len(done & set(names))} matching")
    for name in names:
        src = Path("src/effect") / f"{name}.c"
        print(f"  {name:6} {'MATCHING' if name in done else 'todo    '} {'source' if src.is_file() else ''}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="cmd", required=True)
    for cmd in ("add", "splits"):
        p = sub.add_parser(cmd)
        p.add_argument("names", nargs="*")
        p.add_argument("--all", action="store_true", help="every valid module (add) / every configured module (splits)")
    sub.add_parser("status")
    args = parser.parse_args()
    if args.cmd in ("add", "splits"):
        names = args.names
        if args.all:
            if args.cmd == "add":
                names = [m.name for m in slice_modules.scan_all(EFFECT_DIR)]
            else:
                names = configured_names()
        if not names:
            parser.error("give module names or --all")
        (cmd_add if args.cmd == "add" else cmd_splits)(names)
    else:
        cmd_status()


if __name__ == "__main__":
    main()
