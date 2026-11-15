#!/usr/bin/env python3

###
# Groups identical function bodies across the effect REL modules
# (docs/rel-modules.md, "Shared source"). Standard library only.
#
# Reads the sliced originals (orig/GYFEA4/modules/<name>.rel, made by `ninja`)
# and dtk's function lists (config/GYFEA4/<name>/symbols.txt). Nothing it
# prints is original code: only hashes, names, sizes and counts.
#
# Two functions are the same body when
#   * their instruction words are equal once the fields that depend on the
#     module's layout are masked: the displacement of every branch that leaves
#     the function (calls into main.dol carry a relocation, calls to other
#     functions of the module do not) and the low 16 bits of every
#     instruction that carries a HA/LO relocation;
#   * the main.dol functions they import are the same, in the same order
#     (compared by name);
#   * every data reference reads the same bytes: a constant loaded with
#     lfs/lfd/lwz... by the value; a `lis/addi` anchor by the bytes the
#     function reads through it (displacement and width of every use; if the
#     address escapes, the bytes up to the next reference); a reference to the
#     module's own text (a callback) by the class of that function; a
#     reference to .bss/.data by its section and offset;
#   * the module-local functions they call are the same body classes
#     (refined to a fixed point, so b000's helpers of different callers split
#     exactly when what they call differs).
#
# A class is named eb_<8 hex digits> from a hash of that description (stable:
# it depends only on the body and its callees, not on which modules exist).
# A descriptive name comes from the instances' symbols.txt entries that no
# longer carry the dtk default (`fn_<id>_<offset>`), see --classes.
#
# Usage:
#   python3 tools/module_bodies.py                 # summary
#   python3 tools/module_bodies.py --classes [--min N] [--limit N]
#   python3 tools/module_bodies.py --module b119   # one module's functions and classes
#   python3 tools/module_bodies.py --status        # per-module C / matched counts
#   python3 tools/module_bodies.py --tsv FILE      # every instance: class, module, name, size, status
#   python3 tools/module_bodies.py --apply-names   # rename shared bodies in every module's symbols.txt
#                                                  # (registry: config/GYFEA4/effect_names.txt)
#
# The registry has one line per named class: `<module> <dtk name> <shared name>`
# (an anchor instance of the class, the descriptive name; `#` starts a comment).
# --apply-names gives every instance of the anchor's class that name in its
# module's symbols.txt, so objdiff pairs the module's function with the shared
# source's static function. Run `ninja` afterwards (dtk re-splits).
#
# Status of an instance: "match" (objdiff 100 percent in build/GYFEA4/report.json),
# "C" (the module's source, or a lib .inc it includes, defines the function)
# or "-" (no C yet).
###

import argparse
import hashlib
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import Dict, List, NamedTuple, Optional, Tuple

VERSION = "GYFEA4"
CONFIG_DIR = Path("config") / VERSION
MODULE_DIR = Path("orig") / VERSION / "modules"
SRC_DIR = Path("src") / "effect"
REPORT = Path("build") / VERSION / "report.json"

R_ADDR32, R_ADDR16_LO, R_ADDR16_HI, R_ADDR16_HA, R_REL24 = 1, 4, 5, 6, 10
R_NOP, R_SECTION, R_END = 201, 202, 203

LOAD_STORE_WIDTH = {
    32: 4, 33: 4, 34: 1, 35: 1, 36: 4, 37: 4, 38: 1, 39: 1, 40: 2, 41: 2, 42: 2, 43: 2,
    44: 2, 45: 2, 46: 4, 47: 4, 48: 4, 49: 4, 50: 8, 51: 8, 52: 4, 53: 4, 54: 8, 55: 8,
    56: 8, 57: 8, 60: 8, 61: 8,
}  # D-form loads and stores (lwz .. stfdu, psq_l, psq_st)
ROUNDS = 6  # propagation rounds of the callee classes (fixed, so class names are stable)


def sha(*parts) -> str:
    h = hashlib.sha1()
    for p in parts:
        if isinstance(p, str):
            p = p.encode()
        h.update(struct.pack(">I", len(p)))
        h.update(p)
    return h.hexdigest()


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


class Reloc(NamedTuple):
    offset: int  # in the module's section
    type: int
    module: int  # 0 = main.dol, else the module itself
    section: int
    addend: int


class Rel:
    def __init__(self, name: str, path: Path):
        d = path.read_bytes()
        self.name = name
        self.data = d
        (self.id, _n, _p, self.num_sections, self.sec_info, _no, _ns, self.version, self.bss_size,
         self.rel_off, self.imp_off, self.imp_size) = struct.unpack(">12I", d[:0x30])
        self.sections = []  # (offset, length)
        for i in range(self.num_sections):
            off, ln = struct.unpack_from(">II", d, self.sec_info + i * 8)
            self.sections.append((off & ~1, ln))
        self.relocs: Dict[int, List[Reloc]] = defaultdict(list)  # per section
        self._parse_relocs()

    def section_bytes(self, i: int) -> bytes:
        off, ln = self.sections[i]
        return self.data[off : off + ln] if off else b""

    def _parse_relocs(self) -> None:
        for k in range(self.imp_size // 8):
            module, off = struct.unpack_from(">II", self.data, self.imp_off + k * 8)
            sec, pos = 0, 0
            while True:
                o, t, s, a = struct.unpack_from(">HBBI", self.data, off)
                off += 8
                if t == R_END:
                    break
                pos += o
                if t == R_SECTION:
                    sec, pos = s, 0
                elif t == R_NOP:
                    pass
                else:
                    self.relocs[sec].append(Reloc(pos, t, module, s, a))


def load_dol_symbols() -> Dict[int, str]:
    out: Dict[int, str] = {}
    for line in (CONFIG_DIR / "symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]+);", line)
        if m:
            out.setdefault(int(m.group(2), 16), m.group(1))
    return out


class Func(NamedTuple):
    name: str
    start: int
    size: int


def load_functions(module: str) -> List[Func]:
    out = []
    for line in (CONFIG_DIR / module / "symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)", line)
        if m:
            out.append(Func(m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    out.sort(key=lambda f: f.start)
    return out


class Analysed:
    """One function: masked-bytes description plus the local functions it calls."""

    __slots__ = ("module", "name", "size", "key0", "callees", "cls", "default_name", "dbg")


def window_bytes(rodata: bytes, addend: int, width: int) -> bytes:
    return rodata[addend : addend + width] if 0 <= addend <= len(rodata) else b"?"


def analyse_module(rel: Rel, dol: Dict[int, str]) -> List[Analysed]:
    text = rel.section_bytes(1)
    funcs = load_functions(rel.name)
    relocs = {}
    for r in rel.relocs.get(1, []):
        # a 16-bit relocation (HA/LO/HI) points at the immediate halfword of its instruction
        relocs[r.offset - 2 if r.type in (R_ADDR16_LO, R_ADDR16_HI, R_ADDR16_HA) else r.offset] = r
    starts = [f.start for f in funcs]
    sections_data = {i: rel.section_bytes(i) for i in range(2, rel.num_sections)}
    # addends of every reference into the same section, to bound "escaping" windows
    ref_addends: Dict[int, List[int]] = defaultdict(list)
    for r in rel.relocs.get(1, []):
        if r.module != 0 and r.section != 1:
            ref_addends[r.section].append(r.addend)
    for sec in ref_addends:
        ref_addends[sec] = sorted(set(ref_addends[sec]))

    def func_index(off: int) -> Optional[int]:
        for i, f in enumerate(funcs):
            if f.start <= off < f.start + f.size:
                return i
        return None

    def next_ref(sec: int, addend: int, cap: int) -> int:
        for a in ref_addends.get(sec, []):
            if a > addend:
                return min(a - addend, cap)
        return min(len(sections_data.get(sec, b"")) - addend, cap)

    result: List[Analysed] = []
    for fi, f in enumerate(funcs):
        words = [struct.unpack_from(">I", text, f.start + 4 * i)[0] for i in range(f.size // 4)]
        masked: List[int] = []
        parts: List[str] = []
        mask_out: List[int] = []  # word indices whose displacement is read from the pool by value
        callees: List[Tuple[int, int]] = []  # (function index, offset in it)
        for i, w in enumerate(words):
            off = f.start + 4 * i
            op = w >> 26
            r = relocs.get(off)
            m = w
            if r is not None and r.type == R_REL24:
                m = w & 0xFC000003
                if r.module == 0:
                    parts.append("D:" + dol.get(r.addend, "%08X" % r.addend))
                else:
                    t = func_index(r.addend)
                    callees.append((t, r.addend - funcs[t].start) if t is not None else (-1, r.addend))
                    parts.append("L")
            elif r is not None and r.type in (R_ADDR16_LO, R_ADDR16_HI, R_ADDR16_HA):
                m = w & 0xFFFF0000
                sig = ref_signature(rel, r, words, i, f, dol, sections_data, next_ref, func_index, funcs, callees, mask_out)
                parts.append("R%d:" % r.type + sig)
            elif op in (16, 18) and not (w & 2):  # b/bc, relative
                if op == 18:
                    disp = w & 0x03FFFFFC
                    if disp & 0x02000000:
                        disp -= 0x04000000
                    keep = 0xFC000003
                else:
                    disp = s16(w & 0xFFFC)
                    keep = 0xFFFF0003
                target = off + disp
                if not (f.start <= target < f.start + f.size):
                    m = w & keep
                    t = func_index(target)
                    callees.append((t, target - funcs[t].start) if t is not None else (-1, target))
                    parts.append("L")
            masked.append(m)
        for j in mask_out:
            masked[j] &= 0xFFFF0000
        a = Analysed()
        a.module = rel.name
        a.name = f.name
        a.size = f.size
        a.callees = callees
        a.key0 = sha(struct.pack(">%dI" % len(masked), *masked), "|".join(parts), f.name if f.name in ("_prolog", "_epilog", "_unresolved") else "")
        a.dbg = (masked, parts)
        a.cls = ""
        a.default_name = bool(re.fullmatch(r"fn_\d+_[0-9A-F]+|_prolog|_epilog|_unresolved", f.name))
        result.append(a)
    return result


def ref_signature(rel, r, words, i, f, dol, sections_data, next_ref, func_index, funcs, callees, mask_out) -> str:
    """What the data reference at word i means, independent of the module's layout."""
    if r.module != 0 and r.section == 1:  # address of a function of the module
        t = func_index(r.addend)
        callees.append((t, r.addend - funcs[t].start) if t is not None else (-1, r.addend))
        return "F"
    if r.type != R_ADDR16_LO:
        return "-"  # HA/HI halves carry no layout-independent information
    sec = r.section
    data = sections_data.get(sec, b"")
    w = words[i]
    op = w >> 26
    if op in LOAD_STORE_WIDTH:
        width = LOAD_STORE_WIDTH[op]
        return "v%d=%s" % (width, window_bytes(data, r.addend, width).hex())
    if op == 14:  # addi: anchor or address
        reg = (w >> 21) & 31
        uses: List[Tuple[int, int]] = []
        use_idx: List[int] = []
        escape = False
        for j in range(i + 1, len(words)):
            w2 = words[j]
            op2 = w2 >> 26
            ra = (w2 >> 16) & 31
            rb = (w2 >> 11) & 31
            if op2 in LOAD_STORE_WIDTH and ra == reg:
                uses.append((s16(w2 & 0xFFFF), LOAD_STORE_WIDTH[op2]))
                use_idx.append(j)
            elif op2 == 14 and ra == reg:
                escape = True
                uses.append((s16(w2 & 0xFFFF), 0))
            elif op2 == 31 and (ra == reg or rb == reg):
                escape = True
        if not uses:
            escape = True
        if sec != 4:
            return "S%d:%d" % (sec, r.addend) if not data else "A%d:%s" % (sec, window_bytes(data, r.addend, next_ref(sec, r.addend, 0x40)).hex())
        if not escape:
            # Only constants are read through the anchor: what matters is the value read by each
            # use, in code order, not where the pool happens to keep it in this module. The
            # displacements are masked in the instruction words (mask_out).
            mask_out.extend(use_idx)
            return "u=" + ";".join("%d:%s" % (wd, window_bytes(data, r.addend + d, wd).hex()) for d, wd in uses)
        end = max([d + wd for d, wd in uses if wd] + [0])
        end = max(end, next_ref(sec, r.addend, 0x40))
        return "a=" + window_bytes(data, r.addend, end).hex()
    return "?%d" % op


def classify(all_funcs: Dict[str, List[Analysed]]) -> None:
    cur = {}
    for m, fl in all_funcs.items():
        for a in fl:
            cur[(m, a.name)] = a.key0
    funcs_by_idx = {m: load_functions(m) for m in all_funcs}
    for rnd in range(ROUNDS):
        nxt = {}
        for m, fl in all_funcs.items():
            fs = funcs_by_idx[m]
            for a in fl:
                ck = []
                for idx, off in a.callees:
                    ck.append("%s+%d" % (cur[(m, fs[idx].name)], off) if idx >= 0 else "X")
                nxt[(m, a.name)] = sha(a.key0, "|".join(ck))
        cur = nxt
    for m, fl in all_funcs.items():
        for a in fl:
            a.cls = "eb_" + cur[(m, a.name)][:8]


def defines(name: str, text: str) -> bool:
    if re.search(r"\b" + re.escape(name) + r"\s*\([^;{)]*\)\s*\{", text) is not None:
        return True
    # the macro-templated bodies (lib/trail/fx_trail_init.inc) get their name from `#define FXTI_NAME <name>`
    return re.search(r"#\s*define\s+FXTI_NAME\s+" + re.escape(name) + r"\b", text) is not None


def source_text(module: str, seen=None) -> str:
    p = SRC_DIR / f"{module}.c"
    if not p.is_file():
        return ""
    out = []

    def add(path: Path, depth: int) -> None:
        t = path.read_text(errors="replace")
        out.append(t)
        if depth > 4:
            return
        for inc in re.findall(r'#\s*include\s+"([^"]+)"', t):
            for q in (path.parent / inc, Path("src") / inc, Path("include") / inc):
                if q.is_file():
                    add(q, depth + 1)
                    break

    add(p, 0)
    return "\n".join(out)


def load_matches() -> Dict[Tuple[str, str], float]:
    out = {}
    if not REPORT.is_file():
        return out
    for u in json.load(open(REPORT)).get("units", []):
        m = re.fullmatch(r"([bz]\d{3})/effect/\1", u["name"])
        if m:
            for fn in u.get("functions", []):
                out[(m.group(1), fn["name"])] = float(fn.get("fuzzy_match_percent", 0))
    return out


NAMES_FILE = CONFIG_DIR / "effect_names.txt"
LIB_DIR = Path("src") / "effect" / "lib"
POOL_PREFIX = struct.pack(
    ">f f d f f f f f f f f d d f f f f".replace(" ", ""),
    3.1415927, 32768.0, 4503601774854144.0, 633.0, 640.0, 480.0, 0.0, 1.5707964, -1.5707964,
    0.5, 100.0, 0.5, 3.0, 1.0, 0.25, -633.0, 0.15,
)  # the 0x50 bytes with which 157 modules start .rodata (src/effect/lib/pool_prefix.inc)
_ATLAS = [0, 0, 0, 0, 0, .125, 0, .25, .125, .25, 0, .25, .25, .375, 0, .25, .375, .5, 0, .25,
          0, .125, .25, .5, .125, .25, .25, .5, .25, .375, .25, .5, .375, .5, .25, .5,
          .5, .75, 0, .5, .75, 1, 0, .5, 0, .25, .5, 1, .25, .5, .5, 1, .5, .75, .5, 1, .75, 1, .5, 1]
POOL_HEAD_A = (
    struct.pack(">%df" % len(_ATLAS), *_ATLAS)
    + bytes(0x40)
    + struct.pack(">f4xddfffff4xdffff", 0.0, 0.5, 3.0, 1.5707964, -1.5707964, 2.0, 3.0, 1.0,
                  4503601774854144.0, 200.0, 100.0, 180.0, 3.1415927)
)  # the atlas table, 0x40 zero bytes and the shared constants of the stripped bodies (src/effect/lib/pool_head_a.inc)


class Entry(NamedTuple):
    module: str
    fn: str  # dtk name or the shared name (the anchor instance)
    shared: str
    path: str  # relative to src/effect/lib, "" = none yet (only the name is registered)


def load_registry() -> List[Entry]:
    out = []
    if not NAMES_FILE.is_file():
        return out
    for ln, line in enumerate(NAMES_FILE.read_text().splitlines(), 1):
        line = line.split("#")[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) not in (3, 4):
            sys.exit(f"{NAMES_FILE}:{ln}: expected `<module> <dtk name> <shared name> [<group>/<file>.inc]`")
        out.append(Entry(parts[0], parts[1], parts[2], parts[3] if len(parts) == 4 else ""))
    return out


def anchored(all_funcs, entries) -> Dict[str, Entry]:
    """class -> registry entry."""
    by_cls: Dict[str, Entry] = {}
    for e in entries:
        a = next((x for x in all_funcs.get(e.module, []) if x.name == e.fn or x.name == e.shared), None)
        if a is None:
            sys.exit(f"{NAMES_FILE}: no function {e.fn} in {e.module}")
        old = by_cls.get(a.cls)
        if old is not None and (old.shared != e.shared or (old.path and e.path and old.path != e.path)):
            sys.exit(f"{NAMES_FILE}: class {a.cls} registered twice ({old.shared} / {e.shared})")
        if old is None or (e.path and not old.path):
            by_cls[a.cls] = e
    return by_cls


def apply_names(all_funcs, classes) -> None:
    by_cls = anchored(all_funcs, load_registry())
    new_names: Dict[Tuple[str, str], str] = {}
    for cls, e in by_cls.items():
        for a in classes[cls]:
            if a.name != e.shared:
                if not a.default_name:
                    print(f"note: {a.module} {a.name} is in class {cls} named {e.shared}; keeping its name")
                    continue
                if not e.shared.startswith("_"):
                    new_names[(a.module, a.name)] = e.shared
    by_mod: Dict[str, Dict[str, str]] = defaultdict(dict)
    for (m, old), new in new_names.items():
        by_mod[m][old] = new
    for m, ren in sorted(by_mod.items()):
        p = CONFIG_DIR / m / "symbols.txt"
        text = p.read_text()
        out = []
        for line in text.splitlines():
            mm = re.match(r"(\S+) = ", line)
            if mm and mm.group(1) in ren:
                line = ren[mm.group(1)] + line[len(mm.group(1)):]
            out.append(line)
        p.write_bytes(("\n".join(out) + "\n").encode())
    print(f"renamed {len(new_names)} functions in {len(by_mod)} modules")


MARK_RE = re.compile(r"^(?:#include \"effect/lib/[^\"]+\" )?/\* @text 0x([0-9A-Fa-f]+)\b.*\*/\s*$")


ENTRY_POINTS = ("_prolog", "_epilog", "_unresolved")

# Modules whose source places some bodies away from their @text line by hand (a body included later in the
# file, or a module-specific .inc at a shared body's offset, for pool or source order): --sync leaves them alone.
SYNC_SKIP = frozenset({"z034", "z042", "z069", "z121", "z151", "z163", "z181", "z271"})


def module_c_template(name: str, head: str) -> List[str]:
    lines = [
        # `--sync` turns each @text line into an #include once its body exists in src/effect/lib.
        f"/* Effect module {name}: see effect/effect.h and docs/effect-lib.md."
        " Each @text line is the function at that .text offset. */",
        "#include <effect/effect.h>",
        "#include <effect/lib/fxlib.h>",
        "",
    ]
    if head:
        lines += [f'#include "effect/lib/{head}.inc"', ""]
    return lines


def sync_module(name: str, funcs, lib_of: Dict[str, str], init: bool) -> bool:
    """funcs: Analysed list of the module in address order. Returns True if the file changed."""
    path = SRC_DIR / f"{name}.c"
    fl = load_functions(name)
    off_of = {f.name: f.start for f in fl}
    want: Dict[int, str] = {}
    for a in funcs:
        off = off_of[a.name]
        if a.cls in lib_of:
            want[off] = f'#include "effect/lib/{lib_of[a.cls]}" /* @text 0x{off:X} */'
        else:
            want[off] = f"/* @text 0x{off:X} {a.name} (size 0x{a.size:X}) */"
    if not path.is_file():
        if not init:
            return False
        rel = Rel(name, MODULE_DIR / f"{name}.rel")
        ro = rel.section_bytes(4)
        head = "pool_head_a" if ro[: len(POOL_HEAD_A)] == POOL_HEAD_A else "pool_prefix" if ro[:0x50] == POOL_PREFIX else ""
        # The linker puts the three entry points first in .text, but the compiler saw the
        # library bodies before them (their literals come first in .rodata): bodies first,
        # entry points last (docs/effect-lib.md, "Source order").
        entry = {off_of[a.name] for a in funcs if a.name in ENTRY_POINTS}
        text = module_c_template(name, head) + [want[o] for o in sorted(want) if o not in entry]
        text += [want[o] for o in sorted(entry)]
        path.write_bytes(("\n".join(text) + "\n").encode())
        return True
    if name in SYNC_SKIP:
        return False
    old = path.read_text().replace("\r", "")
    out = []
    seen = set()
    for line in old.split("\n"):
        m = MARK_RE.match(line)
        if m:
            off = int(m.group(1), 16)
            seen.add(off)
            if off in want and (line.startswith("#include") or want[off].startswith("#include")):
                line = want[off]
        out.append(line)
    new = "\n".join(out)
    if new != old:
        path.write_bytes(new.encode())
        return True
    return False


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--classes", action="store_true")
    ap.add_argument("--min", type=int, default=2, help="with --classes: minimum number of instances")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--module")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--tsv", type=Path)
    ap.add_argument("--apply-names", action="store_true")
    ap.add_argument("--init", nargs="+", metavar="MODULE", help="create src/effect/<module>.c (or `all`) with one @text line per function")
    ap.add_argument("--sync", action="store_true", help="turn @text lines into #includes for bodies that exist in src/effect/lib")
    args = ap.parse_args()

    dol = load_dol_symbols()
    names = sorted(p.name for p in CONFIG_DIR.iterdir() if re.fullmatch(r"[bz]\d{3}", p.name) and (p / "symbols.txt").is_file())
    all_funcs: Dict[str, List[Analysed]] = {}
    for n in names:
        rel_path = MODULE_DIR / f"{n}.rel"
        if not rel_path.is_file():
            sys.exit(f"{rel_path} missing: run ninja (slices the modules) first")
        all_funcs[n] = analyse_module(Rel(n, rel_path), dol)
    classify(all_funcs)

    matches = load_matches()
    sources = {n: source_text(n) for n in names}

    def status(a: Analysed) -> str:
        if matches.get((a.module, a.name), 0) >= 99.9999:
            return "match"
        if defines(a.name, sources[a.module]):
            return "C"
        return "-"

    classes: Dict[str, List[Analysed]] = defaultdict(list)
    for fl in all_funcs.values():
        for a in fl:
            classes[a.cls].append(a)

    def class_name(c: str) -> str:
        cands = Counter(a.name for a in classes[c] if not a.default_name)
        return cands.most_common(1)[0][0] if cands else ""

    if args.tsv:
        with open(args.tsv, "w", newline="") as fh:
            fh.write("class\tname\tmodule\tfunction\tsize\tstatus\n")
            for c, lst in sorted(classes.items(), key=lambda kv: (-len(kv[1]), -kv[1][0].size, kv[0])):
                for a in lst:
                    fh.write(f"{c}\t{class_name(c)}\t{a.module}\t{a.name}\t{a.size:#x}\t{status(a)}\n")
        print(f"wrote {args.tsv}")
        return

    if args.apply_names:
        apply_names(all_funcs, classes)
        return

    if args.init or args.sync:
        entries = load_registry()
        by_cls = anchored(all_funcs, entries)
        lib_of = {c: e.path for c, e in by_cls.items() if e.path and (LIB_DIR / e.path).is_file()}
        targets = names if (args.init and args.init == ["all"]) else (args.init or [n for n in names if (SRC_DIR / f"{n}.c").is_file()])
        changed = [n for n in targets if sync_module(n, all_funcs[n], lib_of, bool(args.init))]
        print(f"updated {len(changed)} module sources" + (": " + " ".join(changed[:20]) if changed else ""))
        return

    if args.module:
        for a in all_funcs[args.module]:
            print(f"{a.name:16} {a.size:#7x}  {a.cls}  x{len(classes[a.cls]):<4} {status(a):5} {class_name(a.cls)}")
        return

    if args.status:
        tot = Counter()
        for n in names:
            c = Counter(status(a) for a in all_funcs[n])
            tot.update(c)
            print(f"{n}  {len(all_funcs[n]):3} functions  match {c['match']:3}  C {c['C']:3}  none {c['-']:3}")
        print(f"total  match {tot['match']}  C {tot['C']}  none {tot['-']}")
        return

    if args.classes:
        rows = sorted(classes.items(), key=lambda kv: (-len(kv[1]), -kv[1][0].size, kv[0]))
        shown = 0
        for c, lst in rows:
            if len(lst) < args.min:
                continue
            st = Counter(status(a) for a in lst)
            mods = ",".join(sorted({a.module for a in lst})[:6]) + ("..." if len({a.module for a in lst}) > 6 else "")
            print(f"{c}  x{len(lst):<4} {lst[0].size:#7x}  match {st['match']:3} C {st['C']:3} none {st['-']:3}  {class_name(c) or lst[0].name:20} {mods}")
            shown += 1
            if args.limit and shown >= args.limit:
                break
        return

    # summary
    total = sum(len(v) for v in all_funcs.values())
    multi = [lst for lst in classes.values() if len(lst) >= 2]
    ten = [lst for lst in classes.values() if len(lst) >= 10]
    print(f"modules {len(names)}  function instances {total}  body classes {len(classes)}")
    print(f"classes with 2+ instances {len(multi)} (cover {sum(len(l) for l in multi)} instances); 10+ instances {len(ten)} (cover {sum(len(l) for l in ten)})")
    print(f"classes with 1 instance {sum(1 for l in classes.values() if len(l) == 1)}")
    done = {c for c, lst in classes.items() if any(status(a) != "-" for a in lst)}
    print(f"classes with C or matched in at least one instance: {len(done)}")
    st = Counter(status(a) for fl in all_funcs.values() for a in fl)
    print(f"instances: match {st['match']}  C {st['C']}  none {st['-']}")
    code = sum(lst[0].size for lst in classes.values())
    print(f"bytes of distinct bodies {code:#x} ({code})")


if __name__ == "__main__":
    main()
