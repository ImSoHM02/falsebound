#!/usr/bin/env python3

###
# Cuts the effect REL modules out of the disc's effect/B_MODULE.MRG and
# effect/Z_MODULE.MRG into one .rel file each, for decomp-toolkit.
#
# Usage:
#   python3 tools/slice_modules.py [--effect-dir DIR] [--out-dir DIR]
#   python3 tools/slice_modules.py --list
#
# Archive format (docs/rel-modules.md): there is no table of contents. The
# module for (kind, slot) is the 0x8000-byte slot at byte offset `slot << 15`
# of the kind's archive (B = kind 0, Z = kind 1). Slots that are all zero are
# empty. Z slots 165 and 176 hold stray non-REL data and are skipped. The
# bytes of a valid slot after the end of the module are leftovers of the
# original build tool (mostly zero, some garbage), so each module is trimmed at
#   max(end of every section, import table offset + import table size)
# which is exactly where the original REL file would end.
#
# Module names: <archive letter><slot, 3 digits>, e.g. b002.rel, z310.rel.
# This is the name the game itself uses for loose modules (effect/org/b002.rel)
# and the (kind, id) the effect code asks for. The REL header's own `id` is not
# the slot number; it is recorded in `--list` and in docs/rel-modules.md.
#
# The archives are the user's own disc files (orig/GYFEA4/files/effect/*.MRG,
# gitignored). Their SHA-1 is checked first. The output is gitignored too
# (orig/*/*) and must never be committed.
###

import argparse
import hashlib
import struct
import sys
from pathlib import Path
from typing import List, NamedTuple, Optional

SLOT_SIZE = 0x8000
HEADER_V2_SIZE = 0x48

# (letter, file name, size, SHA-1) of the USA disc's archives (GYFEA4).
ARCHIVES = [
    ("b", "B_MODULE.MRG", 5996544, "4ff07e4882be36a79350e599260a46157f6e1c2d"),
    ("z", "Z_MODULE.MRG", 10190848, "c391ac3e101cae2c611c0e17b3d19cb1b02909da"),
]

# Non-empty Z slots that hold stray non-REL data (no loader path uses them).
STRAY_SLOTS = {("z", 165), ("z", 176)}

DEFAULT_EFFECT_DIR = Path("orig/GYFEA4/files/effect")
DEFAULT_OUT_DIR = Path("orig/GYFEA4/modules")


class Module(NamedTuple):
    name: str  # b002
    letter: str  # b or z
    slot: int
    header_id: int
    offset: int  # byte offset of the slot in the archive
    size: int  # trimmed size
    text_size: int  # size of section 1
    num_sections: int


def sha1_of(data: bytes) -> str:
    return hashlib.sha1(data).hexdigest()


def load_archive(effect_dir: Path, letter: str, file_name: str, size: int, sha1: str, verify: bool) -> bytes:
    path = effect_dir / file_name
    if not path.is_file():
        sys.exit(f"{path} not found: extract the disc into orig/GYFEA4 first")
    data = path.read_bytes()
    if verify and (len(data) != size or sha1_of(data) != sha1):
        sys.exit(
            f"{path}: unexpected contents (size {len(data)}, SHA-1 {sha1_of(data)}); "
            f"expected size {size}, SHA-1 {sha1}. Use the USA disc (GYFEA4)."
        )
    return data


def scan_archive(letter: str, data: bytes) -> List[Module]:
    modules: List[Module] = []
    for slot in range(len(data) // SLOT_SIZE):
        offset = slot * SLOT_SIZE
        blob = data[offset : offset + SLOT_SIZE]
        if not any(blob):
            continue
        if (letter, slot) in STRAY_SLOTS:
            continue
        (
            header_id,
            _next,
            _prev,
            num_sections,
            section_info_offset,
            _name_offset,
            _name_size,
            version,
            _bss_size,
            _rel_offset,
            imp_offset,
            imp_size,
        ) = struct.unpack(">12I", blob[:0x30])
        if version != 2 or not (0 < num_sections <= 32) or section_info_offset != HEADER_V2_SIZE:
            sys.exit(f"{letter}{slot:03d}: not a REL v2 module (version {version}, {num_sections} sections)")
        end = imp_offset + imp_size
        text_size = 0
        for index in range(num_sections):
            sec_offset, sec_size = struct.unpack_from(">II", blob, section_info_offset + index * 8)
            sec_offset &= ~1
            if index == 1:
                text_size = sec_size
            if sec_offset:
                end = max(end, sec_offset + sec_size)
        if end > SLOT_SIZE:
            sys.exit(f"{letter}{slot:03d}: module extends past its slot ({end:#x})")
        modules.append(
            Module(f"{letter}{slot:03d}", letter, slot, header_id, offset, end, text_size, num_sections)
        )
    return modules


def scan_all(effect_dir: Path, verify: bool = True) -> List[Module]:
    modules: List[Module] = []
    for letter, file_name, size, sha1 in ARCHIVES:
        data = load_archive(effect_dir, letter, file_name, size, sha1, verify)
        modules.extend(scan_archive(letter, data))
    ids = [m.header_id for m in modules]
    if len(ids) != len(set(ids)):
        sys.exit("duplicate module header ids")
    return modules


def module_paths(effect_dir: Path, out_dir: Path) -> List[Path]:
    """The .rel files the slicing produces (needs the archives, unverified)."""
    return [out_dir / f"{m.name}.rel" for m in scan_all(effect_dir, verify=False)]


def main() -> None:
    sys.stdout.reconfigure(newline="\n")  # no CRLF in the generated lines on Windows
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--effect-dir", type=Path, default=DEFAULT_EFFECT_DIR, help="directory with B_MODULE.MRG and Z_MODULE.MRG")
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR, help="where to write <name>.rel")
    parser.add_argument("--list", action="store_true", help="print the module table instead of slicing")
    parser.add_argument(
        "--yaml",
        nargs="+",
        metavar="NAME",
        help="print the config.yml `modules:` entries for these modules (for example b002 z310) instead of slicing",
    )
    parser.add_argument(
        "--sha1",
        nargs="+",
        metavar="NAME",
        help="print config/GYFEA4/modules.sha1 lines (hash of the rebuilt REL) for these modules instead of slicing",
    )
    parser.add_argument("--no-verify", action="store_true", help="skip the archive SHA-1 check")
    args = parser.parse_args()

    modules: List[Module] = []
    datas = {}
    for letter, file_name, size, sha1 in ARCHIVES:
        data = load_archive(args.effect_dir, letter, file_name, size, sha1, not args.no_verify)
        datas[letter] = data
        modules.extend(scan_archive(letter, data))
    ids = [m.header_id for m in modules]
    if len(ids) != len(set(ids)):
        sys.exit("duplicate module header ids")

    if args.list:
        print("name  id   size    text    sha1")
        for m in modules:
            blob = datas[m.letter][m.offset : m.offset + m.size]
            print(f"{m.name}  {m.header_id:<4} {m.size:#07x} {m.text_size:#07x}  {sha1_of(blob)}")
        return

    if args.sha1:
        by_name = {m.name: m for m in modules}
        for name in args.sha1:
            m = by_name.get(name)
            if m is None:
                sys.exit(f"unknown module {name}")
            blob = datas[m.letter][m.offset : m.offset + m.size]
            print(f"{sha1_of(blob)}  build/GYFEA4/{m.name}/{m.name}.rel")
        return

    if args.yaml:
        by_name = {m.name: m for m in modules}
        for name in args.yaml:
            m = by_name.get(name)
            if m is None:
                sys.exit(f"unknown module {name}")
            blob = datas[m.letter][m.offset : m.offset + m.size]
            print(f"- object: modules/{m.name}.rel")
            print(f"  hash: {sha1_of(blob)}")
            print(f"  symbols: config/GYFEA4/{m.name}/symbols.txt")
            print(f"  splits: config/GYFEA4/{m.name}/splits.txt")
        return

    args.out_dir.mkdir(parents=True, exist_ok=True)
    written = 0
    for m in modules:
        blob = datas[m.letter][m.offset : m.offset + m.size]
        out = args.out_dir / f"{m.name}.rel"
        if out.is_file() and out.read_bytes() == blob:
            continue  # unchanged; the ninja rule uses restat
        out.write_bytes(blob)
        written += 1
    print(f"{len(modules)} modules in {args.out_dir} ({written} written)")


if __name__ == "__main__":
    main()
