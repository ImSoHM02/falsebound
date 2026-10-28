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

  1. the symbol exists in both objects, in the same section, with the same size (a linked effect
     module's .init function may stand against the original's .text at the same offset, when the
     original has no .init: module_init.lcf puts .init first in the module's one code section);
  2. both have the same relocations inside the function (offset and type), and each pair resolves to
     the same target (the same global name, or the same section offset or named object + delta);
  3. relocations from elsewhere that point into the function (jump tables, function pointers) land on
     the same offsets in both;
  4. a C++ function's exception-table entry (extab bytes and relocations, extabindex size word) is
     already the original's (extab is data and is not spliced);
  5. the splice changes at least 1 and at most `words` instruction words (the list's count: a stand-in
     never hides more than its row says, and one whose C became exact must leave the list).

Whole-function mode (SL309), for a function whose C has another size than the original (`asset_load`):
the original's code for that one function, its words and its relocations (mapped to our object's
symbols), replaces ours, and the object is rewritten around it: later .text symbols and every
relocation into or after the function move by the size difference, the function's symbol takes the
original's size, and its jump tables (the only data allowed to come from the original) take the
original's entries, pointing into the original's code. Everything else stays ours. It refuses unless:

  1. the original and our C have the sizes the list line gives (a different split object or a changed
     C stops the build), the sizes differ (equal sizes: use the splice mode) and the list's jump-table
     count is right;
  2. both make the same calls (REL24 targets by name, as a multiset);
  3. the only references into the function from elsewhere are jump tables (ADDR32 objects whose every
     entry points into it), at the same section offsets and sizes in both objects;
  4. every data section the original's code addresses is the original's in our object (bytes outside
     relocation fields and jump tables, and relocations), as its code may address them through one
     pool base; every original target maps to one of our symbols (the same global name, the symbol our
     own C uses for that address, such as MWCC's pool base `...rodata.0`, which keeps the whole pool
     alive at link time, or the object at the same offset);
  5. neither object has an exception-table entry for it (not implemented);
  6. self-check of the result: it splices against the original with no word left to change, and every
     other function, data section and relocation is ours, moved.

Both modes, every listed unit: in each code section the functions of both objects come in the same order
at the same offsets once our own extra functions (dead-stripped statics, weak copies) are left out; the
error names the first function out of place (objdiff pairs functions by name and cannot see the order).

The final main.dol / module SHA-1 check still proves the whole result. In `configure.py --non-matching`
builds the pure C object is linked instead (to test the C in the game).

List format (config/GYFEA4/standins.txt), one function per line, `#` starts a comment:
  <unit source path>  <function>  <words>  <reason>
  <unit source path>  <function>  whole:<original size>/<our C's size>/<jump tables>  <reason>
for example `game/map.c  map_draw_base_list  4  register colouring, retired (hard-functions.md)` or
`game/asset_path.c  asset_load  whole:0x5F8/0x58C/3  ...` (sizes in hex).

Usage:
  standin.py --list LIST --unit game/map.c --c C.o --orig ORIG.o --out OUT.o   # build step
  standin.py --list LIST --unit game/map.c --c C.o --orig ORIG.o --check       # checks only, -v for words
  standin.py --c C.o --orig ORIG.o --function NAME --check                    # any function (survey)
  standin.py --c C.o --orig ORIG.o --function NAME --whole --check            # survey, whole-function mode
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

    def __init__(self, path, data=None):
        self.path = path
        d = self.data = bytes(data) if data is not None else open(path, "rb").read()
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


def init_place(c, o, fc, fo):
    """A linked effect module compiles its entry points (and what else follows its `.init` pragma)
    into .init, which module_init.lcf puts first in the module's one code section; dtk's split object
    has that code at the start of its single .text. So our .init+X is the original's .text+X, when the
    original has no .init of its own and the offsets agree (check_order compares the rest of the run)."""
    return (c.sec_name(fc.shndx) == ".init" and o.sec_name(fo.shndx) == ".text"
            and not any(s["name"] == ".init" for s in o.secs) and fc.value == fo.value)


def splice(c, o, name, max_words, verbose=False):
    """Check one function; return (file offset, new bytes, changed word count)."""
    fc, fo = c.func(name), o.func(name)
    sc, so = c.sec_name(fc.shndx), o.sec_name(fo.shndx)
    if sc != so and not init_place(c, o, fc, fo):
        raise StandinError(f"{name}: section {sc} in our object, {so} in the original"
                           + (f" (our .init+0x{fc.value:X}, the original's .text+0x{fo.value:X})"
                              if (sc, so) == (".init", ".text") else ""))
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


# ---------------------------------------------------------------------------
# Whole-function mode: the original's code (words and relocations) replaces ours
# ---------------------------------------------------------------------------

SHT_NOBITS = 8
POOL_PREFIXES = ("lbl_", "@", "gap_", "jumptable_", "...")


class WholeSpec:
    """`whole:<original size>/<our C's size>/<jump tables>` in the list (sizes in hex)."""

    def __init__(self, orig_size, c_size, tables):
        self.orig_size, self.c_size, self.tables = orig_size, c_size, tables

    def __str__(self):
        return f"whole:0x{self.orig_size:X}/0x{self.c_size:X}/{self.tables}"


def parse_mode(tok):
    """The list's third column: N (splice, at most N words) or whole:ORIG/C/TABLES."""
    if tok.isdigit():
        return int(tok)
    if tok.startswith("whole:"):
        parts = tok[6:].split("/")
        if len(parts) == 3 and parts[2].isdigit():
            try:
                return WholeSpec(int(parts[0], 16), int(parts[1], 16), int(parts[2]))
            except ValueError:
                pass
    return None


class RawElf:
    """Section-level ELF32 rewriter: section bodies as bytearrays, headers as lists; serialize() lays the
    file out again (bodies in their old file order, each at its alignment, then the header table)."""

    def __init__(self, data):
        self.ehdr = bytearray(data[:0x34])
        shoff = struct.unpack(">I", data[0x20:0x24])[0]
        shentsize, shnum = struct.unpack(">HH", data[0x2E:0x32])
        self.sh, self.body = [], []
        for i in range(shnum):
            h = list(struct.unpack(">10I", data[shoff + i * shentsize:shoff + i * shentsize + 40]))
            self.sh.append(h)
            self.body.append(None if h[1] == SHT_NOBITS else bytearray(data[h[4]:h[4] + h[5]]))

    def serialize(self):
        out = bytearray(self.ehdr)
        for i in sorted(range(1, len(self.sh)), key=lambda i: self.sh[i][4]):
            h = self.sh[i]
            al = max(h[8], 1)
            if self.body[i] is None:
                h[4] = len(out)
                continue
            out += b"\0" * (-len(out) % al)
            h[4], h[5] = len(out), len(self.body[i])
            out += self.body[i]
        out += b"\0" * (-len(out) % 4)
        struct.pack_into(">I", out, 0x20, len(out))
        for h in self.sh:
            out += struct.pack(">10I", *h)
        return bytes(out)


def sec_index(e, name):
    hits = [i for i, s in enumerate(e.secs) if s["name"] == name]
    if len(hits) != 1:
        raise StandinError(f"{e.path}: section {name} {'missing' if not hits else 'defined more than once'}")
    return hits[0]


def containing(e, shndx, off):
    """The named object or function of a section that holds offset `off` (None when there is none)."""
    best = None
    for s in e.named[shndx]:
        if s.value <= off < s.value + max(s.size, 1) and (best is None or s.size < best.size):
            best = s
    return best


def jump_tables(e, f, name):
    """The data objects whose relocations point into function f (past its entry): {(section, offset,
    size): [(offset in object, type, target offset in f)]}. Anything else that points inside is refused."""
    found = {}
    end = f.value + f.size
    for sec, lst in e.relocs.items():
        for off, t, si, add in lst:
            s = e.syms[si]
            if s.shndx != f.shndx:
                continue
            tgt = s.value + add
            if not (f.value < tgt < end) or (sec == f.shndx and f.value <= off < end):
                continue
            sname = e.sec_name(sec)
            obj = containing(e, sec, off)
            if sname.startswith((".text", ".init")) or sname in ("extab", "extabindex") or obj is None or t != R_PPC_ADDR32:
                raise StandinError(f"{name}: {e.path}: a reference into the function from {sname}+0x{off:X} "
                                   "that is not a jump table (the whole-function mode replaces only jump tables)")
            found.setdefault((sname, obj.value, obj.size), (sec, obj))
    tables = {}
    for key, (sec, obj) in found.items():
        rows = []
        for off, t, si, add in e.relocs[sec]:
            if obj.value <= off < obj.value + obj.size:
                s = e.syms[si]
                tgt = s.value + add
                if t != R_PPC_ADDR32 or s.shndx != f.shndx or not (f.value <= tgt < end):
                    raise StandinError(f"{name}: {e.path}: jump table {obj.name} has an entry that does not point into the function")
                rows.append((off - obj.value, t, tgt - f.value))
        if len(rows) * 4 != obj.size:
            raise StandinError(f"{name}: {e.path}: jump table {obj.name} is 0x{obj.size:X} bytes with {len(rows)} entries")
        tables[key] = sorted(rows)
    return tables


def masked_section(e, idx, skip):
    """A data section's bytes with relocation fields and the `skip` ranges zeroed, and its relocations
    outside `skip` as [(offset, type, target keys)]."""
    s = e.secs[idx]
    body = bytearray(e.data[s["off"]:s["off"] + s["size"]])
    rels = []
    for off, t, si, add in e.relocs[idx]:
        w, m = word_field(t, off, 0)
        v = struct.unpack(">I", body[w:w + 4])[0] & ~m & 0xFFFFFFFF
        struct.pack_into(">I", body, w, v)
        if not any(a <= off < b for a, b in skip):
            rels.append((off, t, e.target(si, add)))
    for a, b in skip:
        body[a:b] = b"\0" * (b - a)
    return body, sorted(rels, key=lambda r: (r[0], r[1]))


def compare_data(c, o, sname, skip, name):
    """A data section the original's code addresses must be the original's in our object (apart from
    the function's own jump tables): same bytes, same relocations. The original may end in a zero
    tail below 32 bytes (the gap dtk gives to the next unit's alignment)."""
    ic, io = sec_index(c, sname), sec_index(o, sname)
    a, b = c.secs[ic], o.secs[io]
    if a["type"] == SHT_NOBITS or b["type"] == SHT_NOBITS:
        ok = a["type"] == b["type"] and 0 <= b["size"] - a["size"] < 32
    else:
        ba, ra = masked_section(c, ic, skip)
        bb, rb = masked_section(o, io, skip)
        n = len(ba)
        ok = (len(bb) >= n and len(bb) - n < 32 and ba == bb[:n] and not any(bb[n:])
              and len(ra) == len(rb) and all(x[:2] == y[:2] and same_target(x[2], y[2]) for x, y in zip(ra, rb)))
    if not ok:
        raise StandinError(f"{name}: {sname} differs between our object and the original (the original's code "
                           "addresses it, so its layout must be the original's)")


def our_targets(c, fc):
    """{(data section, offset): (symbol index, addend)} as our C's function refers to them."""
    out = {}
    for off, t, si, add in c.relocs[fc.shndx]:
        s = c.syms[si]
        if fc.value <= off < fc.value + fc.size and 0 < s.shndx < SHN_ABS and s.shndx != fc.shndx:
            out.setdefault((c.sec_name(s.shndx), s.value + add), (si, add))
    return out


def map_target(c, o, fc, fo, si, add, name, prefer):
    """An original relocation target as (our symbol index, addend); `prefer` is our_targets()."""
    s = o.syms[si]
    tgt = s.value + add

    def by_name(nm):
        hits = [i for i, t in enumerate(c.syms) if t.name == nm and t.type != STT_SECTION
                and (t.shndx == SHN_UNDEF or t.bind != STB_LOCAL)]
        if len(hits) != 1:
            raise StandinError(f"{name}: the original refers to {nm}, which our object "
                               f"{'lacks' if not hits else 'defines more than once'}")
        return hits[0]

    if s.shndx == SHN_UNDEF:
        return by_name(s.name), add
    if s.shndx >= SHN_ABS:
        raise StandinError(f"{name}: an absolute relocation target in the original is not supported")
    if s.shndx == fo.shndx:
        if fo.value <= tgt < fo.value + fo.size:
            return c.syms.index(fc), tgt - fo.value
        f = containing(o, s.shndx, tgt)
        if f is None or f.type != 2:
            raise StandinError(f"{name}: the original refers to .text+0x{tgt:X}, outside any function")
        i = by_name(f.name)
        if c.syms[i].shndx != fc.shndx:
            raise StandinError(f"{name}: {f.name} is not in our {c.sec_name(fc.shndx)}")
        return i, tgt - f.value
    sname = o.sec_name(s.shndx)
    ci = sec_index(c, sname)
    if s.name and s.type != STT_SECTION and s.bind != STB_LOCAL and not s.name.startswith(POOL_PREFIXES):
        i = by_name(s.name)
        if c.syms[i].shndx != ci or c.syms[i].value != s.value:
            raise StandinError(f"{name}: {s.name} is not at {sname}+0x{s.value:X} in our object")
        return i, add
    obj_o, obj_c = containing(o, s.shndx, tgt), containing(c, ci, tgt)
    if (sname, tgt) in prefer:
        # the symbol our own C uses for this address: MWCC's pool base `...rodata.0` keeps the whole
        # pool alive at link time, a pool entry `@N` only itself (the rest would be dead-stripped)
        return prefer[(sname, tgt)]
    if obj_c is not None:
        if obj_o is None or (obj_o.value, obj_o.size) != (obj_c.value, obj_c.size):
            raise StandinError(f"{name}: the object at {sname}+0x{tgt:X} differs between our object and the original")
        return c.syms.index(obj_c), tgt - obj_c.value
    sect = [i for i, t in enumerate(c.syms) if t.type == STT_SECTION and t.shndx == ci]
    if len(sect) != 1:
        raise StandinError(f"{name}: our object has no section symbol for {sname}")
    return sect[0], tgt


def calls(e, f):
    """The function's calls (REL24 targets by name) as a multiset."""
    out = collections.Counter()
    for off, t, si, add in e.relocs[f.shndx]:
        if f.value <= off < f.value + f.size and t == R_PPC_REL24:
            out[(e.syms[si].name, add)] += 1
    return out


def whole(c, o, name, spec, verbose=False):
    """Replace function `name` of object c by the original's code; return the new object bytes."""
    fc, fo = c.func(name), o.func(name)
    if c.sec_name(fc.shndx) != o.sec_name(fo.shndx):
        raise StandinError(f"{name}: section {c.sec_name(fc.shndx)} in our object, {o.sec_name(fo.shndx)} in the original")
    if spec is not None:
        if fo.size != spec.orig_size:
            raise StandinError(f"{name}: the original is 0x{fo.size:X} bytes, the list expects 0x{spec.orig_size:X} "
                               "(the split object is not the one the list was written for)")
        if fc.size != spec.c_size:
            raise StandinError(f"{name}: our C is 0x{fc.size:X} bytes, the list says 0x{spec.c_size:X} "
                               "(the C changed: check it and update the line, or splice it if the sizes now agree)")
    if fc.size == fo.size:
        raise StandinError(f"{name}: our C and the original have the same size: use the splice mode")
    if fo.size & 3 or fc.size & 3 or not fo.size:
        raise StandinError(f"{name}: odd function size")
    ts, start, end = fc.shndx, fc.value, fc.value + fc.size
    ostart, oend = fo.value, fo.value + fo.size
    delta = fo.size - fc.size
    for s in c.syms:
        if s.shndx == ts and start < s.value < end and s.type != STT_SECTION:
            raise StandinError(f"{name}: our object has a symbol inside the function ({s.name})")
    if extab_entry(c, fc) is not None or extab_entry(o, fo) is not None:
        raise StandinError(f"{name}: has an exception-table entry (not implemented in the whole-function mode)")
    if calls(c, fc) != calls(o, fo):
        raise StandinError(f"{name}: our C calls {sorted(calls(c, fc).items())}, the original "
                           f"{sorted(calls(o, fo).items())}")

    # its jump tables: the same objects (section, offset, size) in both
    tc, to = jump_tables(c, fc, name), jump_tables(o, fo, name)
    if set(tc) != set(to):
        raise StandinError(f"{name}: jump tables {sorted(tc)} in our object, {sorted(to)} in the original")
    if spec is not None and len(tc) != spec.tables:
        raise StandinError(f"{name}: {len(tc)} jump tables, the list expects {spec.tables}")
    skip = collections.defaultdict(list)
    for sname, off, size in tc:
        skip[sname].append((off, off + size))

    # the original's relocations, mapped; the data they address must be laid out as the original's
    inner = [r for r in o.relocs[fo.shndx] if ostart <= r[0] < oend]
    mapped = []
    seen = set()
    prefer = our_targets(c, fc)
    for off, t, si, add in inner:
        word_field(t, off, ostart)  # refuses unsupported types
        s = o.syms[si]
        if 0 < s.shndx < SHN_ABS and s.shndx != fo.shndx:
            sname = o.sec_name(s.shndx)
            if sname not in seen:
                compare_data(c, o, sname, skip.get(sname, []), name)
                seen.add(sname)
        ci, cadd = map_target(c, o, fc, fo, si, add, name, prefer)
        mapped.append((start + off - ostart, t, ci, cadd))

    raw = RawElf(c.data)
    ob = o.secs[fo.shndx]["off"]
    raw.body[ts][start:end] = o.data[ob + ostart:ob + oend]

    # symbols: later ones in .text move, the function takes the original's size
    symi = [i for i, s in enumerate(c.secs) if s["type"] == SHT_SYMTAB][0]
    fidx = c.syms.index(fc)
    newval = {}
    for i, s in enumerate(c.syms):
        v, sz = s.value, s.size
        if s.shndx == ts and s.type != STT_SECTION and v >= end:
            v += delta
        if i == fidx:
            sz = fo.size
        newval[i] = v
        if (v, sz) != (s.value, s.size):
            struct.pack_into(">II", raw.body[symi], i * 16 + 4, v, sz)

    tab_secs = {}
    for (sname, off, size), rows in to.items():
        si = sec_index(c, sname)
        tab_secs.setdefault(si, []).append((off, size, rows))
        oi = sec_index(o, sname)
        so = o.secs[oi]["off"]
        raw.body[si][off:off + size] = o.data[so + off:so + off + size]

    for ri, h in enumerate(raw.sh):
        if h[1] != SHT_RELA:
            continue
        target = h[7]
        rows = []
        for k in range(len(raw.body[ri]) // 12):
            off, info, add = struct.unpack(">IIi", raw.body[ri][k * 12:k * 12 + 12])
            sym, t = info >> 8, info & 0xFF
            if target == ts:
                if start <= off < end:
                    continue
                if off >= end:
                    off += delta
            if any(a <= off < a + n for a, n, _ in tab_secs.get(target, [])):
                continue
            s = c.syms[sym]
            if s.shndx == ts:
                old = s.value + add
                if start < old < end:
                    raise StandinError(f"{name}: internal error: a reference into the function survived")
                add = (old + delta if old >= end else old) - newval[sym]
            rows.append((off, sym, t, add))
        if target == ts:
            rows += [(off, ci, t, cadd) for off, t, ci, cadd in mapped]
        for a, n, trows in tab_secs.get(target, []):
            rows += [(a + r_off, fidx, t, tgt) for r_off, t, tgt in trows]
        if target == ts or target in tab_secs:
            rows.sort(key=lambda r: r[0])
        raw.body[ri] = bytearray(b"".join(struct.pack(">IIi", off, (sym << 8) | t, add) for off, sym, t, add in rows))
    raw.sh[ts][5] = len(raw.body[ts])
    data = raw.serialize()

    # self-check: the result splices against the original with no word left to change, every other
    # function and data section is ours, moved
    out = Elf(f"{name} (result)", data)
    _, _, n = splice(out, o, name, None)
    if n:
        raise StandinError(f"{name}: internal error: the result differs from the original in {n} words")
    def moved(sym, add):
        s = c.syms[sym]
        old = s.value + add
        return sym, (old + delta if s.shndx == ts and old >= end else old)

    for s in c.syms:
        if s.type == 2 and s.shndx == ts and s.name != name:
            t2 = out.func(s.name)
            a = c.data[c.secs[ts]["off"] + s.value:c.secs[ts]["off"] + s.value + s.size]
            b = out.data[out.secs[ts]["off"] + t2.value:out.secs[ts]["off"] + t2.value + t2.size]
            ra = [(x[0] - s.value, x[1]) + moved(x[2], x[3])
                  for x in c.relocs[ts] if s.value <= x[0] < s.value + s.size]
            rb = [(x[0] - t2.value, x[1], x[2], out.syms[x[2]].value + x[3])
                  for x in out.relocs[ts] if t2.value <= x[0] < t2.value + t2.size]
            if t2.value != newval[c.syms.index(s)] or a != b or sorted(ra) != sorted(rb):
                raise StandinError(f"{name}: internal error: {s.name} changed")
    # relocations outside .text and the jump tables keep their targets (moved with the code)
    for i, sec in enumerate(c.secs):
        if i != ts and i in c.relocs:
            spans = [(a, a + n) for a, n, _ in tab_secs.get(i, [])]
            ra = sorted((x[0], x[1]) + moved(x[2], x[3]) for x in c.relocs[i] if not any(p <= x[0] < q for p, q in spans))
            rb = sorted((x[0], x[1], x[2], out.syms[x[2]].value + x[3]) for x in out.relocs[i]
                        if not any(p <= x[0] < q for p, q in spans))
            if ra != rb:
                raise StandinError(f"{name}: internal error: the relocations of {sec['name']} changed")
    for i, sec in enumerate(c.secs):
        if i != ts and sec["type"] not in (SHT_RELA, SHT_SYMTAB, SHT_NOBITS) and i not in tab_secs:
            if c.data[sec["off"]:sec["off"] + sec["size"]] != out.data[out.secs[i]["off"]:out.secs[i]["off"] + out.secs[i]["size"]]:
                raise StandinError(f"{name}: internal error: section {sec['name']} changed")
    if verbose:
        print(f"{name}: whole function, 0x{fc.size:X} -> 0x{fo.size:X} bytes ({delta:+#x}), "
              f"{len(inner)} relocations, {len(to)} jump tables ({', '.join(f'{k[0]}+0x{k[1]:X}' for k in sorted(to))})")
    return data


def check_order(e, o):
    """The unit's code layout must be the original's: in every code section, the functions both
    objects define come in the same order at the same offsets, once our own extra functions are taken
    out (uncalled statics and weak copies the linker strips; a kept one fails the SHA-1 check). objdiff
    pairs functions by name and cannot see a definition-order difference (SL308's battle.c).
    A linked effect module keeps its entry points in our .init, which module_init.lcf places in
    front of .text, while dtk's split object has one .text: there our .init and .text are compared
    as one run, .text after .init plus at most 31 bytes of alignment."""
    init = [i for i, s in enumerate(e.secs) if s["name"] == ".init"]
    merge_init = len(init) == 1 and not any(s["name"] == ".init" for s in o.secs)
    for i, sec in enumerate(e.secs):
        if not sec["name"].startswith((".text", ".init")):
            continue
        if merge_init and sec["name"] == ".init":
            continue
        oi = [k for k, s in enumerate(o.secs) if s["name"] == sec["name"]]
        if len(oi) != 1:
            continue
        ours = sorted((s for s in e.named[i] if s.type == 2), key=lambda s: s.value)
        theirs = {s.name: s for s in o.named[oi[0]] if s.type == 2}
        if merge_init and sec["name"] == ".text":
            head = sorted((s for s in e.named[init[0]] if s.type == 2), key=lambda s: s.value)
            first = next((s for s in ours if s.name in theirs), None)
            lead = sum(s.size for s in ours if first and s.value < first.value)  # our extra functions before it
            base = theirs[first.name].value - (first.value - lead) if first else e.secs[init[0]]["size"]
            if not 0 <= base - e.secs[init[0]]["size"] < 32:
                raise StandinError(f".text: our .text starts at +0x{base:X} of the original's, after a .init of "
                                   f"0x{e.secs[init[0]]['size']:X} bytes: the function order or a size differs")
            ours = head + [Sym(s.name, s.value + base, s.size, s.bind, s.type, s.shndx) for s in ours]
        mine = {s.name for s in ours}
        missing = sorted(set(theirs) - mine)
        if missing:
            raise StandinError(f"{sec['name']}: the original defines {', '.join(missing)}, our object does not")
        extra = 0
        for s in ours:
            if s.name not in theirs:
                extra += s.size
                continue
            want = theirs[s.name].value
            if s.value - extra != want:
                raise StandinError(
                    f"{sec['name']}: {s.name} is at +0x{s.value - extra:X} (without our extra functions), the original "
                    f"has it at +0x{want:X}: the function order or a size differs from here on")


def read_list(path):
    entries = []
    for n, line in enumerate(open(path, encoding="utf-8"), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split(None, 3)
        mode = parse_mode(parts[2]) if len(parts) >= 3 else None
        if mode is None:
            raise StandinError(f"{path}:{n}: expected '<unit> <function> <words> <reason>' "
                               "or '<unit> <function> whole:<original size>/<C size>/<jump tables> <reason>'")
        entries.append((parts[0], parts[1], mode))
    return entries


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", help="stand-in list (config/GYFEA4/standins.txt)")
    ap.add_argument("--unit", help="unit source path as written in the list (game/map.c)")
    ap.add_argument("--function", action="append", help="check this function (without --list)")
    ap.add_argument("--whole", action="store_true", help="with --function: check the whole-function mode")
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
            funcs = [(f, m) for u, f, m in read_list(args.list) if u == args.unit]
            if not funcs:
                raise StandinError(f"{args.list}: no entry for {args.unit}")
        elif args.function:
            funcs = [(f, WholeSpec(0, 0, 0) if args.whole else None) for f in args.function]
        else:
            raise StandinError("give --list and --unit, or --function")
        verbose = args.verbose or args.check
        c, o = Elf(args.c), Elf(args.orig)
        data = bytearray(c.data)
        # splices first (they keep the layout), then each whole function on the result so far
        for name, mode in funcs:
            if not isinstance(mode, WholeSpec):
                off, new, n = splice(c, o, name, mode, verbose)
                data[off:off + len(new)] = new
        for name, mode in funcs:
            if isinstance(mode, WholeSpec):
                cur = Elf(args.c, data)
                data = bytearray(whole(cur, o, name, mode if mode.orig_size else None, verbose))
        if args.list:
            check_order(Elf(args.out or args.c, data), o)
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
