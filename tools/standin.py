#!/usr/bin/env python3
"""Original-code stand-ins: link a retired function from the user's own disc, keep its C measured.

A few functions have C that is functionally equivalent and checked by every gate, but no accepted
source form reproduces the original's last register or scheduling words (the retired and parked rows
of docs/hard-functions.md). For those, and only those listed in config/GYFEA4/standins.txt, the
console build splices the original's instruction words into a copy of our compiled object:

  our object  build/GYFEA4/src/<unit>.o   (pure C: objdiff, equiv/behav/defuse_check keep reading it)
  original    build/GYFEA4/obj/<unit>.o   (dtk's split of the user's main.dol, or <module>/obj/ for RELs)
  output      build/GYFEA4/standin/<unit>.o  (what the linker takes; the C object is left untouched)

Nothing from the disc is in the repository: the words come from the split object at build time.
The splice only replaces instruction words inside the listed function. Our relocations stay as they
are and the linker fills their fields; the bits outside each relocation field come from the original.
It refuses (exit 1, the build stops) unless, for every listed function of the unit:

  1. the symbol exists in both objects, in the same section, with the same size;
  2. both have the same relocations inside the function (offset and type), and each pair resolves to
     the same target (the same global name, or the same section offset or named object + delta);
  3. relocations from elsewhere that point into the function (jump tables, function pointers) land on
     the same offsets in both;
  4. a C++ function's exception-table entry (extab bytes and relocations, extabindex size word) is
     already the original's (extab is data and is not spliced);
  5. the splice changes at least 1 and at most `words` instruction words (the list's count: a stand-in
     never hides more than its row says, and one whose C became exact must leave the list).

The final main.dol / module SHA-1 check still proves the whole result. In `configure.py --non-matching`
builds the pure C object is linked instead (to test the C in the game).

List format (config/GYFEA4/standins.txt), one function per line, `#` starts a comment:
  <unit source path>  <function>  <words>  <reason>
for example `game/map.c  map_draw_base_list  4  register colouring, retired (hard-functions.md)`.

Usage:
  standin.py --list LIST --unit game/map.c --c C.o --orig ORIG.o --out OUT.o   # build step
  standin.py --list LIST --unit game/map.c --c C.o --orig ORIG.o --check       # checks only, -v for words
  standin.py --c C.o --orig ORIG.o --function NAME --check                    # any function (survey)
Python standard library only.
"""

import argparse
import collections
import os
import struct
import sys

SHT_SYMTAB = 2
SHT_RELA = 4
SHN_UNDEF = 0
SHN_ABS = 0xFFF1
STB_LOCAL = 0
STT_SECTION = 3

# Relocation type -> mask of the bits the linker writes, relative to the 32-bit word that holds them.
# Halfword relocations (r_offset = word + 2 for the low half) are handled by shifting.
R_PPC_ADDR32 = 1
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HI = 5
R_PPC_ADDR16_HA = 6
R_PPC_REL24 = 10
R_PPC_REL14 = 11
R_PPC_REL32 = 26
R_PPC_EMB_SDA21 = 109
FIELD = {
    R_PPC_ADDR32: 0xFFFFFFFF,
    R_PPC_REL32: 0xFFFFFFFF,
    R_PPC_ADDR16_LO: 0xFFFF,
    R_PPC_ADDR16_HI: 0xFFFF,
    R_PPC_ADDR16_HA: 0xFFFF,
    R_PPC_REL24: 0x03FFFFFC,
    R_PPC_REL14: 0x0000FFFC,
    R_PPC_EMB_SDA21: 0x001FFFFF,
}
HALF = {R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA}


class StandinError(Exception):
    pass


class Sym:
    __slots__ = ("name", "value", "size", "bind", "type", "shndx")

    def __init__(self, name, value, size, bind, typ, shndx):
        self.name, self.value, self.size, self.bind, self.type, self.shndx = name, value, size, bind, typ, shndx


class Elf:
    """Minimal big-endian ELF32 reader: sections, symbols, RELA relocations."""

    def __init__(self, path):
        self.path = path
        d = self.data = open(path, "rb").read()
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise StandinError(f"{path}: not a big-endian ELF32 object")
        shoff = struct.unpack(">I", d[0x20:0x24])[0]
        shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
        self.secs = []
        for i in range(shnum):
            o = shoff + i * shentsize
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack(">10I", d[o:o + 40])
            self.secs.append(dict(name=name, type=typ, off=off, size=size, link=link, info=info))
        stro = self.secs[shstrndx]["off"]
        for s in self.secs:
            s["name"] = d[stro + s["name"]:d.index(b"\0", stro + s["name"])].decode()
        self.syms = []
        for s in self.secs:
            if s["type"] == SHT_SYMTAB:
                so = self.secs[s["link"]]["off"]
                for i in range(s["size"] // 16):
                    nm, val, sz, info, _other, shndx = struct.unpack(">IIIBBH", d[s["off"] + i * 16:s["off"] + i * 16 + 16])
                    name = d[so + nm:d.index(b"\0", so + nm)].decode()
                    self.syms.append(Sym(name, val, sz, info >> 4, info & 15, shndx))
                break
        # section index -> sorted [(offset, type, symidx, addend)]
        self.relocs = collections.defaultdict(list)
        for s in self.secs:
            if s["type"] == SHT_RELA:
                for i in range(s["size"] // 12):
                    off, info, add = struct.unpack(">IIi", d[s["off"] + i * 12:s["off"] + i * 12 + 12])
                    self.relocs[s["info"]].append((off, info & 0xFF, info >> 8, add))
        for v in self.relocs.values():
            v.sort()
        # named functions and objects per section, for "object + delta" resolution
        self.named = collections.defaultdict(list)
        for s in self.syms:
            if s.name and s.type in (1, 2) and 0 < s.shndx < SHN_ABS:
                self.named[s.shndx].append(s)

    def sec_name(self, idx):
        return self.secs[idx]["name"]

    def func(self, name):
        hits = [s for s in self.syms if s.name == name and s.type == 2 and 0 < s.shndx < SHN_ABS]
        if len(hits) != 1:
            raise StandinError(f"{self.path}: function {name} {'not found' if not hits else 'defined more than once'}")
        return hits[0]

    def target(self, symidx, addend):
        """A relocation target as a set of comparable keys: its global name + addend; and where it
        is defined, its section offset (data sections only: our .text may keep uncalled static
        helpers that the split object lacks) and the named object it falls in + delta (pool labels
        such as dtk's lbl_* and MWCC's @123 are not names)."""
        s = self.syms[symidx]
        keys = set()
        if s.name and s.type != STT_SECTION and (s.shndx == SHN_UNDEF or s.bind != STB_LOCAL):
            keys.add(("name", s.name, addend))
        if s.shndx == SHN_UNDEF:
            return keys
        if s.shndx >= SHN_ABS:
            keys.add(("abs", s.value + addend))
            return keys
        sec = self.sec_name(s.shndx)
        off = s.value + addend
        if not sec.startswith((".text", ".init")):
            keys.add(("sec", sec, off))
        for o in self.named[s.shndx]:
            if o.value <= off < o.value + max(o.size, 1) and not o.name.startswith(("lbl_", "@")):
                keys.add(("obj", o.name, off - o.value))
        return keys


def same_target(ka, kb):
    return bool(ka & kb)


def extab_entry(e, f):
    """A function's exception-table entry: (extabindex size word, extab bytes, [(offset, type, target
    keys)]) or None. extabindex holds 12-byte rows: function address, size/flags, extab address."""
    idx = [i for i, s in enumerate(e.secs) if s["name"] == "extabindex"]
    tab = [i for i, s in enumerate(e.secs) if s["name"] == "extab"]
    if len(idx) != 1 or len(tab) != 1:
        return None
    xi, xt = idx[0], tab[0]
    rel = {r[0]: r for r in e.relocs[xi]}
    row = None
    for off, _t, si, add in e.relocs[xi]:
        s = e.syms[si]
        if off % 12 == 0 and s.shndx == f.shndx and s.value + add == f.value:
            row = off
    if row is None or row + 8 not in rel:
        return None
    starts = sorted({e.syms[r[2]].value + r[3] for o, r in rel.items() if o % 12 == 8})
    r = rel[row + 8]
    start = e.syms[r[2]].value + r[3]
    end = next((x for x in starts if x > start), e.secs[xt]["size"])
    sw = e.data[e.secs[xi]["off"] + row + 4:e.secs[xi]["off"] + row + 8]
    body = e.data[e.secs[xt]["off"] + start:e.secs[xt]["off"] + end]
    rels = [(o - start, t, e.target(si, a)) for o, t, si, a in e.relocs[xt] if start <= o < end]
    return sw, body, rels


def word_field(rtype, offset, start):
    """(word offset in the function, field mask) of one relocation."""
    if rtype not in FIELD:
        raise StandinError(f"relocation type {rtype} at +0x{offset - start:X} is not supported")
    if rtype == R_PPC_EMB_SDA21:
        # MWCC puts the relocation on the word's low halfword, dtk on the word: the field is the same
        return (offset - start) & ~3, FIELD[rtype]
    if rtype in HALF:
        w = (offset - start) & ~3
        shift = 0 if (offset & 3) == 2 else 16
        return w, FIELD[rtype] << shift
    if offset & 3:
        raise StandinError(f"unaligned relocation at +0x{offset - start:X}")
    return offset - start, FIELD[rtype]


def splice(c, o, name, max_words, verbose=False):
    """Check one function; return (file offset, new bytes, changed word count)."""
    fc, fo = c.func(name), o.func(name)
    sc, so = c.sec_name(fc.shndx), o.sec_name(fo.shndx)
    if sc != so:
        raise StandinError(f"{name}: section {sc} in our object, {so} in the original")
    if fc.size != fo.size or fc.size == 0 or fc.size & 3:
        raise StandinError(f"{name}: size 0x{fc.size:X} in our object, 0x{fo.size:X} in the original")
    size = fc.size

    def inner(e, f):
        return [r for r in e.relocs[f.shndx] if f.value <= r[0] < f.value + size]

    rc, ro = inner(c, fc), inner(o, fo)
    if len(rc) != len(ro):
        raise StandinError(f"{name}: {len(rc)} relocations in our object, {len(ro)} in the original")
    masks = {}
    for a, b in zip(rc, ro):
        w, m = word_field(a[1], a[0], fc.value)
        if a[1] != b[1] or (w, m) != word_field(b[1], b[0], fo.value):
            raise StandinError(
                f"{name}: relocation +0x{a[0] - fc.value:X} type {a[1]} in our object, "
                f"+0x{b[0] - fo.value:X} type {b[1]} in the original")
        ta, tb = c.target(a[2], a[3]), o.target(b[2], b[3])
        if not same_target(ta, tb):
            raise StandinError(
                f"{name}: relocation +0x{a[0] - fc.value:X} points at {sorted(ta)} in our object, "
                f"{sorted(tb)} in the original")
        masks[w] = masks.get(w, 0) | m

    # relocations from anywhere (jump tables, pointers, extab) that land inside the function
    def inbound(e, f):
        out = collections.Counter()
        tab = False
        for sec, lst in e.relocs.items():
            for off, _t, si, add in lst:
                s = e.syms[si]
                if s.shndx != f.shndx:
                    continue
                tgt = s.value + add
                if f.value <= tgt < f.value + size and not (sec == f.shndx and f.value <= off < f.value + size):
                    if e.sec_name(sec) in ("extab", "extabindex"):
                        tab = True
                    # calls of the entry point are not compared: our object may keep uncalled
                    # static helpers (dead-stripped at link) that the split object lacks
                    if tgt > f.value:
                        out[tgt - f.value] += 1
        return out, tab

    (ic, tc), (io, to) = inbound(c, fc), inbound(o, fo)
    if ic != io:
        raise StandinError(f"{name}: references into the function differ (ours {sorted(ic)}, original {sorted(io)})")
    if tc or to:
        # C++ units: the extab entry (saved-register summary and actions) is data the splice does not
        # touch, so it must already be the original's
        xc, xo = extab_entry(c, fc), extab_entry(o, fo)
        if xc is None or xo is None or xc[:2] != xo[:2] or len(xc[2]) != len(xo[2]) or not all(
            a[:2] == b[:2] and same_target(a[2], b[2]) for a, b in zip(xc[2], xo[2])
        ):
            raise StandinError(f"{name}: its exception-table entry differs from the original's (extab splicing is not implemented)")

    base_c = c.secs[fc.shndx]["off"] + fc.value
    base_o = o.secs[fo.shndx]["off"] + fo.value
    out = bytearray(c.data[base_c:base_c + size])
    orig = o.data[base_o:base_o + size]
    changed = []
    for w in range(0, size, 4):
        ours = struct.unpack(">I", out[w:w + 4])[0]
        theirs = struct.unpack(">I", orig[w:w + 4])[0]
        m = masks.get(w, 0)
        new = (theirs & ~m & 0xFFFFFFFF) | (ours & m)
        if new != ours:
            changed.append(w)
            struct.pack_into(">I", out, w, new)
    if verbose:
        print(f"{name}: size 0x{size:X}, {len(rc)} relocations, words changed at "
              + ", ".join(f"+0x{w:X}" for w in changed))
    if max_words is not None:
        if not changed:
            raise StandinError(f"{name}: our C now matches the original; remove it from the stand-in list")
        if len(changed) > max_words:
            raise StandinError(f"{name}: the splice changes {len(changed)} words, the list allows {max_words}")
    return base_c, bytes(out), len(changed)


def read_list(path):
    entries = []
    for n, line in enumerate(open(path, encoding="utf-8"), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split(None, 3)
        if len(parts) < 3 or not parts[2].isdigit():
            raise StandinError(f"{path}:{n}: expected '<unit> <function> <words> <reason>'")
        entries.append((parts[0], parts[1], int(parts[2])))
    return entries


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", help="stand-in list (config/GYFEA4/standins.txt)")
    ap.add_argument("--unit", help="unit source path as written in the list (game/map.c)")
    ap.add_argument("--function", action="append", help="check this function (without --list)")
    ap.add_argument("--c", required=True, help="our compiled object")
    ap.add_argument("--orig", required=True, help="the original split object")
    ap.add_argument("--out", help="write the spliced object here")
    ap.add_argument("--check", action="store_true", help="only run the checks")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    try:
        if args.list:
            if not args.unit:
                raise StandinError("--list needs --unit")
            funcs = [(f, w) for u, f, w in read_list(args.list) if u == args.unit]
            if not funcs:
                raise StandinError(f"{args.list}: no entry for {args.unit}")
        elif args.function:
            funcs = [(f, None) for f in args.function]
        else:
            raise StandinError("give --list and --unit, or --function")
        c, o = Elf(args.c), Elf(args.orig)
        data = bytearray(c.data)
        for name, words in funcs:
            off, new, n = splice(c, o, name, words, args.verbose or args.check)
            data[off:off + len(new)] = new
        if args.out and not args.check:
            os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
            tmp = args.out + ".tmp"
            with open(tmp, "wb") as f:
                f.write(data)
            os.replace(tmp, args.out)
    except (StandinError, OSError) as exc:
        print(f"standin: ERROR: {args.unit or ''} {exc}", file=sys.stderr)
        print("standin: the stand-in no longer fits this build (see docs/matching-notes.md section 7)", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
