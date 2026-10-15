#!/usr/bin/env python3
"""Data section checker: compares the data of our compiled objects with the original split objects.

equiv_check.py compares functions; this tool compares everything else a unit defines. Units that are
not linked into the DOL never had their data checked (objdiff's data percentage is useless for it:
pool and symbol naming differ even for byte-identical units), and a zero placeholder table broke
battles on the PC port once (`effect.c`, battle command menu).

For each unit of report.json it reads build/GYFEA4/obj/<unit>.o (original, split by dtk) and
build/GYFEA4/src/<unit>.o (ours) and compares, per section:

  .data .rodata .sdata .sdata2 .ctors .dtors extab extabindex   bytes and relocations
  .bss .sbss .sbss2                                              sizes

Relocations are compared by target: the same address (names resolved through
config/GYFEA4/symbols.txt, `lbl_80123456` style names carry their address), the same external name, or,
for anonymous targets (`@415` pool entries, statics), the same position or the same contents.

Algorithm per section: first the two byte streams are compared in place (trailing alignment padding
is tolerated). If that fails, every sized symbol of ours is searched in the original stream (same
name or address, same offset, or anywhere by content), so a pool that is only laid out in a different
order is reported as REORDER, not DIFF. What remains is reported:

  DIFF       one of our objects has no counterpart in the original (wrong or placeholder contents,
             wrong relocation target); the nearest original candidate is shown
  ORIG-ONLY  original bytes that no object of ours covers (missing object / table too small)
  SIZE       a section's size differs by more than the other findings explain (data sections: our
             objects without a counterpart minus the ORIG-ONLY bytes, plus alignment padding; a zero
             tail of the original below 32 bytes is the linker's gap before the next unit), or the
             .bss/.sbss size differs beyond the original's gaps. It catches what the content search
             cannot: a missing or extra small zero template (pool entries pair by content and short
             zero runs pass as padding; effect.c's .rodata was once 8 bytes short and came out clean)
  REORDER    everything is present but laid out differently (pool or object order, naming)

Usage (after `ninja`, from the repo root):
  python tools/data_check.py                    # all main.dol units
  python tools/data_check.py --unit unit_800C204C   # regex on the unit name
  python tools/data_check.py --no-detail        # summary only
  python tools/data_check.py --section .data    # only these sections (repeatable)
  python tools/data_check.py --modules          # also the effect REL modules
  python tools/data_check.py -v                 # list REORDER blobs and clean units too
Exit code 0 when no unit has DIFF, ORIG-ONLY or SIZE findings. Python standard library only.
"""
import argparse
import collections
import json
import os
import re
import struct
import sys

# the ELF reader is shared with equiv_check.py
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from equiv_check import Elf, STT_SECTION, STT_FILE, R_PPC_ADDR32  # noqa: E402

DATA_SECS = (".data", ".rodata", ".sdata", ".sdata2", ".ctors", ".dtors", "extab", "extabindex")
BSS_SECS = (".bss", ".sbss", ".sbss2")
R_WIDTH = {1: 4, 2: 4, 3: 2, 4: 2, 5: 2, 6: 2, 7: 2, 10: 4, 11: 2}  # ELF PPC reloc type -> patched bytes
PAD_TOL = 8  # trailing bytes of alignment padding tolerated in section/object sizes

ADDR_NAME_RE = re.compile(r"(?:lbl|fn|jumptable|gap_\d+|sym|data|@\d+_\w*?)_([0-9A-Fa-f]{8})(?:_\w+)?$")
SYMTXT_RE = re.compile(r"^(\S+)\s*=\s*(\.?\w+):0x([0-9A-Fa-f]+);\s*//\s*(.*)$")


def load_symbols(path):
    """symbols.txt -> {name: address}"""
    m = {}
    try:
        for line in open(path, encoding="utf-8", errors="replace"):
            r = SYMTXT_RE.match(line.strip())
            if r:
                m[r.group(1)] = int(r.group(3), 16)
    except OSError:
        pass
    return m


class Side:
    """One object file with the helpers the comparison needs."""

    def __init__(self, path, symmap, label):
        self.label = label
        self.e = Elf(path)
        self.symmap = symmap
        e = self.e
        self.sec = {}  # name -> index (first)
        for i, s in enumerate(e.secs):
            self.sec.setdefault(s["name"], i)
        self.masked = {}
        # defined, sized data symbols per section index, one per offset (largest size)
        self.defs = collections.defaultdict(dict)
        for s in e.syms:
            if not s.shndx or s.shndx >= 0xFF00 or s.type in (STT_SECTION, STT_FILE) or not s.name:
                continue
            cur = self.defs[s.shndx].get(s.value)
            if cur is None or s.size > cur.size:
                self.defs[s.shndx][s.value] = s

    def bytes_masked(self, idx):
        """Section bytes with the relocation slots zeroed."""
        m = self.masked.get(idx)
        if m is None:
            m = bytearray(self.e.sec_bytes(idx))
            if self.e.secs[idx]["name"] == "extabindex":
                # entries are (function, function size, extab): the size follows the code, which
                # equiv_check.py judges
                for k in range(4, len(m) - 3, 12):
                    m[k:k + 4] = bytes(4)
            for off, (t, si, add) in self.e.relocs.get(idx, {}).items():
                w = R_WIDTH.get(t, 4)
                for k in range(off, min(off + w, len(m))):
                    m[k] = 0
            self.masked[idx] = bytes(m)
            m = self.masked[idx]
        return m

    def addr_of_name(self, name):
        a = self.symmap.get(name)
        if a is not None:
            return a
        r = ADDR_NAME_RE.search(name)
        if r:
            return int(r.group(1), 16)
        return None

    def target(self, symidx, addend):
        """Describe a relocation target: dict(addr, name, loc=(secname, off), ext)."""
        s = self.e.syms[symidx]
        t = dict(name=s.name, addend=addend, addr=None, loc=None, ext=False, sym=s)
        if s.type == STT_SECTION and s.shndx and s.shndx < 0xFF00:
            t["loc"] = (s.shndx, s.value + addend)
            return t
        if not s.shndx:
            t["ext"] = True
            a = self.addr_of_name(s.name)
            if a is not None:
                t["addr"] = a + addend
            return t
        if s.shndx < 0xFF00:
            t["loc"] = (s.shndx, s.value + addend)
        a = self.addr_of_name(s.name)
        if a is not None:
            t["addr"] = a + addend
        return t

    def sym_cover(self, shndx, off):
        """The sized symbol of a section that covers off, or None."""
        d = self.defs.get(shndx)
        if not d:
            return None
        best = None
        for v, s in d.items():
            if v <= off and (off < v + s.size or (s.size == 0 and v == off)):
                if best is None or v > best.value:
                    best = s
        return best


class Checker:
    def __init__(self, T, C, nonmatch=()):
        self.T, self.C = T, C  # T = original (target), C = ours
        self.nonmatch = set(nonmatch)  # functions below 100%: their switch labels may sit elsewhere
        self.cache = {}

    def locate_in(self, side, tg):
        """(secname, off) of a target inside this object's data or text, or None."""
        if tg["loc"] is not None:
            shndx, off = tg["loc"]
            return side.e.secs[shndx]["name"], off
        return None

    def target_bytes(self, side, tg, n):
        loc = self.locate_in(side, tg)
        if not loc:
            return None
        secname, off = loc
        idx = side.sec.get(secname)
        if idx is None or side.e.secs[idx]["type"] == 8:
            return None
        if secname == ".text":
            return None
        b = side.bytes_masked(idx)
        return b[off:off + n]

    def reloc_eq(self, ot, ct, otg_n=None):
        """Original reloc tuple ot=(type, symidx, add) vs ours ct. Returns True/False."""
        T, C = self.T, self.C
        key = (ot, ct)
        if key in self.cache:
            return self.cache[key]
        if ot[0] != ct[0]:
            self.cache[key] = False
            return False
        a = T.target(ot[1], ot[2])
        b = C.target(ct[1], ct[2])
        r = self._eq_targets(a, b)
        self.cache[key] = r
        return r

    def _eq_targets(self, a, b):
        T, C = self.T, self.C
        if a["addr"] is not None and b["addr"] is not None:
            if a["addr"] == b["addr"]:
                return True
            # different addresses: may still be the same pool content (handled below)
        if a["ext"] and b["ext"]:
            return a["name"] == b["name"] and a["addend"] == b["addend"]
        la, lb = self.locate_in(T, a), self.locate_in(C, b)
        if (la and lb and la[0] == ".text" and lb[0] == ".text" and (a["addend"] or b["addend"])
                and (a["name"] in self.nonmatch or b["name"] in self.nonmatch)):
            # switch jump table: a label inside a function. Where the labels sit depends on the
            # compiled code, which equiv_check.py judges; here only "points into code" counts.
            return True
        if la and lb:
            if la == lb:
                return True
            if la[0] != lb[0]:
                return False
            if la[0] == ".text":
                # statics / renamed functions: same size and same bytes after masking relocations
                fa = T.sym_cover(T.sec[".text"], la[1])
                fb = C.sym_cover(C.sec[".text"], lb[1])
                if fa and fb and fa.size == fb.size and fa.value == la[1] and fb.value == lb[1]:
                    return T.bytes_masked(T.sec[".text"])[fa.value:fa.value + fa.size] == \
                        C.bytes_masked(C.sec[".text"])[fb.value:fb.value + fb.size]
                return False
            # content of our (finer) target symbol at both places
            s = C.sym_cover(C.sec[lb[0]], lb[1])
            n = 4
            if s is not None and s.size:
                n = max(1, s.value + s.size - lb[1])
            n = min(n, 64)
            bt = self.target_bytes(T, a, n)
            bc = self.target_bytes(C, b, n)
            return bt is not None and bt == bc and len(bt) == n
        # one side local, the other an external address inside this unit's own range: unresolved
        return False


def blob_check(ck, osec, csec, o_off, c_off, n):
    """Compare n bytes of the original section at o_off with ours at c_off, relocations by target.
    Returns None when equal, else a (kind, offset-within-blob, detail) tuple."""
    T, C = ck.T, ck.C
    ob = T.bytes_masked(osec)[o_off:o_off + n]
    cb = C.bytes_masked(csec)[c_off:c_off + n]
    if len(ob) < n or len(cb) < n:
        return ("size", min(len(ob), len(cb)), "short")
    orl = {off - o_off: v for off, v in T.e.relocs.get(osec, {}).items() if o_off <= off < o_off + n}
    crl = {off - c_off: v for off, v in C.e.relocs.get(csec, {}).items() if c_off <= off < c_off + n}
    # dtk reads packed colours such as 0x10801020 as pointers: an original relocation whose target
    # address equals the constant we wrote is the same value
    lone = [i for i in orl if i not in crl and orl[i][0] == R_PPC_ADDR32]
    if lone:
        craw = None
        cbm = bytearray(cb)
        for i in lone:
            tg = T.target(orl[i][1], orl[i][2])
            if tg["addr"] is None or c_off + i + 4 > len(C.e.sec_bytes(csec)):
                continue
            craw = C.e.sec_bytes(csec)
            if struct.unpack(">I", craw[c_off + i:c_off + i + 4])[0] == (tg["addr"] & 0xFFFFFFFF):
                cbm[i:i + 4] = bytes(4)
                del orl[i]
        cb = bytes(cbm)
    if ob != cb:
        i = next(i for i in range(n) if ob[i] != cb[i])
        return ("bytes", i, "")
    if set(orl) != set(crl):
        i = min(set(orl) ^ set(crl))
        return ("reloc-set", i, "original has %s, ours has %s" % (
            fmt_reloc(T, orl[i]) if i in orl else "none", fmt_reloc(C, crl[i]) if i in crl else "none"))
    for off in sorted(orl):
        if not ck.reloc_eq(orl[off], crl[off]):
            return ("reloc", off, "original %s, ours %s" % (fmt_reloc(T, orl[off]), fmt_reloc(C, crl[off])))
    return None


def fmt_reloc(side, r):
    t, si, add = r
    s = side.e.syms[si]
    nm = s.name or ("<%s>" % side.e.secs[s.shndx]["name"] if s.shndx and s.shndx < 0xFF00 else "?")
    if s.type == STT_SECTION and s.shndx and s.shndx < 0xFF00:
        nm = "%s+0x%X" % (side.e.secs[s.shndx]["name"], s.value)
    return "%s%s" % (nm, ("+0x%X" % add) if add else "")


def sym_blobs(side, idx):
    """Sized symbols of a section as [(off, size, name)], largest per offset, non-overlapping by order."""
    d = side.defs.get(idx, {})
    out = []
    for v in sorted(d):
        s = d[v]
        if s.size:
            out.append((v, s.size, s.name))
    return out


def is_zero(b):
    return not any(b)


def fmt_bytes(b, n=16):
    return " ".join("%02X" % x for x in b[:n]) + (" ..." if len(b) > n else "")


class Findings:
    def __init__(self):
        self.items = []  # (severity, section, text)
        self.counts = collections.Counter()
        self.checked = 0

    def add(self, sev, sec, text):
        self.items.append((sev, sec, text))
        self.counts[sev] += 1


def section_size_check(T, C, ti, ci, secname, fnd, explained=0, n_extra=0, n_orig=0):
    """Section sizes: the content search pairs anonymous pool entries by contents and tolerates short zero
    runs as padding, so a pool that lacks a small zero template (or has one too many) can pass it (effect.c's
    .rodata was 8 bytes short and came out clean). `explained` is the size difference the other findings
    account for (our objects without a counterpart minus the reported ORIG-ONLY bytes: dead-stripped strings
    and stand-ins make ours longer); what is left beyond alignment padding is a SIZE finding."""
    tsz = T.e.secs[ti]["size"]
    csz = C.e.secs[ci]["size"]
    if tsz == csz:
        return
    al = max(4, T.e.secs[ti].get("align", 4) or 4, C.e.secs[ci].get("align", 4) or 4)
    if not explained and not n_extra and not n_orig:
        side, idx, n = (T, ti, csz) if tsz > csz else (C, ci, tsz)
        tail = side.bytes_masked(idx)[n:]
        has_rel = any(off >= n for off in side.e.relocs.get(idx, {}))
        # a zero tail of the original split object below 32 bytes is the linker's alignment gap before the next
        # unit (it depends on absolute addresses: linked units show 8-0xB bytes), so only a missing zero object
        # at the very end of a section goes unseen
        if is_zero(tail) and not has_rel and len(tail) < (32 if side is T else al):
            return
        # every object is paired (in place or reordered): only alignment of the section end may differ
        if (tsz + al - 1) // al == (csz + al - 1) // al:
            return
        fnd.add("SIZE", secname, "section size 0x%X (original) vs 0x%X (ours): ours is 0x%X bytes %s although every object pairs up" % (
            tsz, csz, abs(tsz - csz), "shorter" if csz < tsz else "longer"))
        return
    left = (csz - tsz) - explained
    # each unpaired object (either side) can carry up to al-1 bytes of alignment padding of its own
    if abs(left) < al + (al - 1) * (n_extra + n_orig):
        return
    fnd.add("SIZE", secname, "section size 0x%X (original) vs 0x%X (ours): ours is 0x%X bytes %s%s" % (
        tsz, csz, abs(tsz - csz), "shorter" if csz < tsz else "longer",
        (", 0x%X bytes %s than the other findings explain" % (abs(left), "shorter" if left < 0 else "longer")) if explained or n_extra or n_orig else ""))


def check_data_section(ck, secname, fnd, verbose):
    T, C = ck.T, ck.C
    ti, ci = T.sec.get(secname), C.sec.get(secname)
    if ti is None and ci is None:
        return
    tsz = T.e.secs[ti]["size"] if ti is not None else 0
    csz = C.e.secs[ci]["size"] if ci is not None else 0
    if ti is None or tsz == 0:
        if csz:
            # dead-stripped by the original link (assert strings, unused tables) or a stand-in
            fnd.add("EXTRA", secname, "we define %d bytes (%d objects), the original object has none" % (csz, len(sym_blobs(C, ci))))
        return
    if ci is None or csz == 0:
        fnd.add("ORIG-ONLY", secname, "the original has 0x%X bytes, we define none" % tsz)
        return
    fnd.checked += len(sym_blobs(C, ci)) or 1
    # 1) in place
    n = min(tsz, csz)
    r = blob_check(ck, ti, ci, 0, 0, n)
    if r is None:
        tail_o = T.bytes_masked(ti)[n:]
        tail_c = C.bytes_masked(ci)[n:]
        if (not tail_o or (is_zero(tail_o) and len(tail_o) < PAD_TOL + 1)) and (not tail_c or (is_zero(tail_c) and len(tail_c) < PAD_TOL + 1)):
            if tsz != csz and verbose:
                fnd.add("info", secname, "identical; size 0x%X vs 0x%X (alignment padding)" % (tsz, csz))
            section_size_check(T, C, ti, ci, secname, fnd)
            return
    # 2) blob search
    ob = T.bytes_masked(ti)
    covered = bytearray(tsz)
    cblobs = sym_blobs(C, ci)
    tdefs = T.defs.get(ti, {})
    t_by_addr = {}
    for v, s in tdefs.items():
        a = T.addr_of_name(s.name)
        if a is not None:
            t_by_addr[a] = s
    t_by_name = {s.name: s for s in tdefs.values()}
    missing = []
    extra_list = []
    reordered = []
    matched_at = {}
    pending_zero = []
    o_relocs = sorted(T.e.relocs.get(ti, {}))
    c_relocs = C.e.relocs.get(ci, {})

    def has_rel(off, sz):
        return any(off <= o < off + sz for o in c_relocs)

    def candidates(off, sz, nm):
        cands = []
        s = t_by_name.get(nm)
        a = C.addr_of_name(nm)
        if s is None and a is not None:
            s = t_by_addr.get(a)
        if s is None and a is not None:
            # inside a coarser original symbol (dtk sizes unnamed data up to the next symbol)
            for v, ts in tdefs.items():
                ta = T.addr_of_name(ts.name)
                if ta is not None and ta <= a < ta + max(ts.size, 1):
                    cands.append(v + (a - ta))
        if s is not None:
            cands.append(s.value)
        if off not in cands:
            cands.append(off)
        return [p for p in cands if 0 <= p and p + sz <= tsz]

    def accept(off, sz, nm, found):
        for k in range(found, found + sz):
            covered[k] = 1
        if found != off:
            reordered.append((off, sz, nm, found))

    def is_jt(off, sz):
        """A switch table: every entry is a code label (a function address plus an offset)."""
        rs = [c_relocs[o] for o in c_relocs if off <= o < off + sz]
        return bool(rs) and all(C.e.syms[r[1]].shndx == C.e.text for r in rs) and             sum(1 for r in rs if r[2] or C.e.syms[r[1]].type == STT_SECTION) * 4 >= len(rs) * 3

    def ok(p, off, sz):
        if any(covered[p:p + sz]):
            return False
        if is_jt(off, sz):  # switch tables only pair with an original object of the same size
            ts = tdefs.get(p)
            if ts is None or ts.size != sz:
                return False
        return blob_check(ck, ti, ci, p, off, sz) is None

    todo = []
    # pass 1: same name / address / offset
    for off, sz, nm in cblobs:
        cands = candidates(off, sz, nm)
        cb = C.bytes_masked(ci)[off:off + sz]
        zero = is_zero(cb) and not has_rel(off, sz)
        if zero:
            todo.append((off, sz, nm, cands, True))
            continue
        found = next((p for p in cands if ok(p, off, sz)), None)
        if found is None:
            todo.append((off, sz, nm, cands, False))
        else:
            accept(off, sz, nm, found)
    # pass 2: anywhere by content (relocation-bearing blobs by their relocation slots)
    zeros = []
    for off, sz, nm, cands, zero in sorted(todo, key=lambda t: -t[1]):  # longest first: "obj" also sits inside "pobj"
        if zero:
            zeros.append((off, sz, nm, cands))
            continue
        cb = C.bytes_masked(ci)[off:off + sz]
        found = None
        crel = sorted(o - off for o in c_relocs if off <= o < off + sz)
        if crel:
            # relocation-bearing tables (switch tables especially) look alike: prefer an original
            # object of exactly this size
            for v, ts in sorted(tdefs.items()):
                if ts.size == sz and v + sz <= tsz and ok(v, off, sz):
                    found = v
                    break
        jt = is_jt(off, sz)
        if found is not None or jt:
            pass  # switch tables only pair with an original object of the same size
        elif crel:
            for orl in o_relocs:
                p = orl - crel[0]
                if p >= 0 and p + sz <= tsz and ok(p, off, sz):
                    found = p
                    break
        else:
            start = 0
            for _ in range(256):
                p = ob.find(cb, start)
                if p < 0:
                    break
                start = p + 1
                if ok(p, off, sz):
                    found = p
                    break
        if found is None:
            missing.append((off, sz, nm, cands))
        else:
            accept(off, sz, nm, found)
    # pass 3: zero blobs, by candidate position, then any uncovered zero run
    for off, sz, nm, cands in zeros:
        found = next((p for p in cands if ok(p, off, sz)), None)
        p = 0
        while found is None and p + sz <= tsz:
            if ok(p, off, sz):
                found = p
            p += 4
        if found is None:
            missing.append((off, sz, nm, cands))
        else:
            accept(off, sz, nm, found)
    # report misses with the nearest candidate
    for off, sz, nm, cands in missing:
        msg = "%s +0x%X size 0x%X" % (nm, off, sz)
        cb = C.bytes_masked(ci)[off:off + sz]
        shown = False
        for p in cands:
            tsym = T.sym_cover(ti, p)
            rr = blob_check(ck, ti, ci, p, off, min(sz, max(0, tsz - p)) or sz)
            where = "original %s +0x%X" % (tsym.name if tsym else "?", p)
            if rr is None:
                continue
            kind, at, detail = rr
            if kind == "bytes":
                o = ob[p + (at // 4) * 4:p + (at // 4) * 4 + 16]
                c = cb[(at // 4) * 4:(at // 4) * 4 + 16]
                msg += "\n      vs %s: bytes differ at +0x%X: original %s | ours %s" % (where, at, fmt_bytes(o), fmt_bytes(c))
            elif kind in ("reloc", "reloc-set"):
                msg += "\n      vs %s: relocation at +0x%X: %s" % (where, at, detail)
            else:
                msg += "\n      vs %s: %s" % (where, kind)
            shown = True
            break
        if not shown:
            msg += "\n      no original object with these contents (nearest candidates: none)"
        if is_zero(cb):
            msg += "\n      ours is all zero"
        extra_list.append((msg, cb))
    # original bytes that nothing of ours covers
    p = 0
    left = []
    while p < tsz:
        if covered[p]:
            p += 1
            continue
        q = p
        while q < tsz and not covered[q]:
            q += 1
        left.append((p, q))
        p = q
    orig_only_bytes = 0
    n_orig = 0
    for p, q in left:
        chunk = ob[p:q]
        has_rel = any(p <= off < q for off in T.e.relocs.get(ti, {}))
        if is_zero(chunk) and not has_rel and (q - p) <= PAD_TOL:
            continue
        if is_zero(chunk) and not has_rel and not missing and q == tsz and q - p < 32:
            continue
        orig_only_bytes += q - p
        n_orig += 1
        s = T.sym_cover(ti, p)
        names = []
        for v in sorted(tdefs):
            if p <= v < q:
                names.append(tdefs[v].name)
        fnd.add("ORIG-ONLY", secname, "original 0x%X..0x%X (%d bytes%s) %s%s: %s" % (
            p, q, q - p, ", all zero" if is_zero(chunk) and not has_rel else "",
            ("in " + s.name) if s else "", (" (symbols: %s)" % ", ".join(names[:4])) if names else "",
            fmt_bytes(chunk)))
    # ours objects without a counterpart: DIFF when the original has uncovered bytes (something is
    # wrong or a placeholder), EXTRA when the original is fully accounted for (dead-stripped or
    # stand-in objects that the linker drops)
    orig_left = any(not (is_zero(ob[p:q]) and not any(p <= off < q for off in T.e.relocs.get(ti, {})) and (q - p) <= PAD_TOL)
                    for p, q in left)
    for msg, cb in extra_list:
        fnd.add("DIFF" if orig_left else "EXTRA", secname, msg)
    if not missing and not left and reordered:
        fnd.add("REORDER", secname, "%d of %d objects are laid out differently (all contents present)" % (len(reordered), len(cblobs)))
        if verbose:
            for off, sz, nm, p in reordered[:20]:
                fnd.add("info", secname, "  %s ours +0x%X, original +0x%X (size 0x%X)" % (nm, off, p, sz))
    elif reordered and verbose:
        fnd.add("info", secname, "%d objects at a different offset" % len(reordered))
    extra_bytes = sum(len(cb) for msg, cb in extra_list)
    section_size_check(T, C, ti, ci, secname, fnd, extra_bytes - orig_only_bytes, len(extra_list), n_orig)


def check_bss(ck, secname, fnd, verbose):
    """.bss/.sbss hold no bytes: compare objects by address (names through symbols.txt) and by size."""
    T, C = ck.T, ck.C
    ti, ci = T.sec.get(secname), C.sec.get(secname)
    tsz = T.e.secs[ti]["size"] if ti is not None else 0
    csz = C.e.secs[ci]["size"] if ci is not None else 0
    if not tsz and not csz:
        return
    cb = sym_blobs(C, ci) if ci is not None else []
    fnd.checked += len(cb) or 1
    osyms = []  # (addr, size, name, offset) of the original's real objects (not dtk gap fillers)
    if ti is not None:
        for v, sy in sorted(T.defs.get(ti, {}).items()):
            if sy.size and not sy.name.startswith("gap_"):
                osyms.append((T.addr_of_name(sy.name), sy.size, sy.name, v))
    ogaps = sum(sy.size for sy in T.defs.get(ti, {}).values() if sy.name.startswith("gap_")) if ti is not None else 0
    # The linker lays .bss out itself and drops unused statics, so our offsets only roughly follow the
    # original's. An original object counts as present when one of ours has its address (names through
    # symbols.txt), covers some of its offset range, or has the same size.
    covered = set()
    unaddr = []
    for off, sz, nm in cb:
        a = C.addr_of_name(nm)
        if a is None:
            unaddr.append((off, sz, nm))
            continue
        host = next((i for i, o in enumerate(osyms) if o[0] is not None and o[0] <= a < o[0] + o[1]), None)
        if host is None:
            if verbose:
                fnd.add("info", secname, "%s (0x%X bytes) is not an object of the original (gap or dead-stripped)" % (nm, sz))
            continue
        oa, osz, onm, ov = osyms[host]
        end = oa + osz
        covered.add(host)
        while a + sz > end + PAD_TOL:  # one object of ours may span several (dtk splits arrays at symbols)
            nxt = next((i for i, o in enumerate(osyms) if o[0] is not None and end <= o[0] <= end + PAD_TOL), None)
            if nxt is None:
                fnd.add("DIFF", secname, "%s: ours 0x%X bytes at 0x%X, the original objects end at 0x%X" % (nm, sz, a, end))
                break
            covered.add(nxt)
            end = osyms[nxt][0] + osyms[nxt][1]
    for i, (oa, osz, onm, ov) in enumerate(osyms):
        if i not in covered and any(off < ov + osz and ov < off + sz for off, sz, nm in cb):
            covered.add(i)
    left = [(i, o) for i, o in enumerate(osyms) if i not in covered]
    ua = list(unaddr)
    still = []
    for i, (oa, osz, onm, ov) in left:
        m = next((u for u in ua if abs(u[1] - osz) < PAD_TOL), None)
        if m is not None:
            ua.remove(m)
        else:
            still.append((oa, osz, onm))
    for oa, osz, onm in still:
        fnd.add("ORIG-ONLY", secname, "original object %s (0x%X bytes%s) has no counterpart" % (onm, osz, (" at 0x%X" % oa) if oa is not None else ""))
    if ua and verbose:
        for off, sz, nm in ua:
            fnd.add("info", secname, "%s (0x%X bytes) has no original counterpart (dead-stripped static?)" % (nm, sz))
    if tsz != csz:
        if csz - tsz >= PAD_TOL:
            fnd.add("EXTRA", secname, "ours is 0x%X bytes larger than the original section (0x%X vs 0x%X)" % (csz - tsz, csz, tsz))
        elif tsz - csz > ogaps + 32 and not still:
            fnd.add("SIZE", secname, "ours is 0x%X bytes smaller than the original (0x%X vs 0x%X), original gaps total 0x%X, %d objects" % (tsz - csz, csz, tsz, ogaps, len(osyms)))


def check_unit(name, tp, cp, symmap, only_secs, verbose, nonmatch=()):
    fnd = Findings()
    try:
        T = Side(tp, symmap, "orig")
        C = Side(cp, symmap, "ours")
    except Exception as ex:  # noqa: BLE001
        fnd.add("ERROR", "-", "cannot read objects: %s" % ex)
        return fnd
    ck = Checker(T, C, nonmatch)
    for s in DATA_SECS:
        if only_secs and s not in only_secs:
            continue
        check_data_section(ck, s, fnd, verbose)
    for s in BSS_SECS:
        if only_secs and s not in only_secs:
            continue
        check_bss(ck, s, fnd, verbose)
    return fnd


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default="build/GYFEA4", help="build dir (default build/GYFEA4)")
    ap.add_argument("--symbols", default="config/GYFEA4/symbols.txt")
    ap.add_argument("--unit", help="regex on the unit name (e.g. unit_800C204C)")
    ap.add_argument("--section", action="append", help="only this section (repeatable)")
    ap.add_argument("--modules", action="store_true", help="also the effect REL modules")
    ap.add_argument("--no-detail", action="store_true", help="summary table only")
    ap.add_argument("--extra", action="store_true", help="list EXTRA objects (ours, no original counterpart)")
    ap.add_argument("-v", "--verbose", action="store_true", help="also list REORDER blobs and padding notes")
    args = ap.parse_args()

    rep = json.load(open(os.path.join(args.build, "report.json")))
    symmap = load_symbols(args.symbols)
    unit_re = re.compile(args.unit) if args.unit else None
    only = set(args.section) if args.section else None
    rows = []
    bad = False
    for u in rep["units"]:
        nm = u["name"]
        if not nm.startswith("main/") and not args.modules:
            continue
        if unit_re and not unit_re.search(nm):
            continue
        rel = nm.split("/", 1)[1]
        tp = os.path.join(args.build, "obj", rel + ".o")
        cp = os.path.join(args.build, "src", rel + ".o")
        if not nm.startswith("main/"):  # REL module: <mod>/effect/<mod>; its symbols are not in symbols.txt
            mod = nm.split("/", 1)[0]
            tp = os.path.join(args.build, mod, "obj", rel + ".o")
            cp = os.path.join(args.build, "src", rel + ".o")
        if not os.path.exists(tp):
            continue
        if not os.path.exists(cp):
            rows.append((nm, None, "no compiled object (not built from C)"))
            continue
        nonmatch = [f["name"] for f in u.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100]
        fnd = check_unit(nm, tp, cp, symmap, only, args.verbose, nonmatch)
        rows.append((nm, fnd, None))
        sev = fnd.counts
        if sev["DIFF"] or sev["ORIG-ONLY"] or sev["SIZE"] or sev["ERROR"]:
            bad = True
        if args.no_detail:
            continue
        shown = [(s, sec, t) for s, sec, t in fnd.items
                 if (s != "info" or args.verbose) and (s != "EXTRA" or args.extra or args.verbose)]
        if shown:
            print("%s" % nm)
            for s, sec, t in shown:
                print("  %-9s %-9s %s" % (s, sec, t))
    print()
    print("%-34s %8s %5s %9s %5s %7s %5s" % ("unit", "checked", "DIFF", "ORIG-ONLY", "SIZE", "REORDER", "EXTRA"))
    tot = collections.Counter()
    for nm, fnd, note in rows:
        if fnd is None:
            print("%-34s %s" % (nm[5:], note))
            continue
        c = fnd.counts
        tot.update(c)
        tot["checked"] += fnd.checked
        status = "" if (c["DIFF"] or c["ORIG-ONLY"] or c["SIZE"] or c["ERROR"]) else ("  (reordered)" if c["REORDER"] else "  clean")
        if c["DIFF"] or c["ORIG-ONLY"] or c["SIZE"] or c["REORDER"] or c["EXTRA"] or c["ERROR"] or args.verbose:
            print("%-34s %8d %5d %9d %5d %7d %5d%s" % (nm[5:] if nm.startswith("main/") else nm, fnd.checked, c["DIFF"], c["ORIG-ONLY"], c["SIZE"], c["REORDER"], c["EXTRA"], status))
    print("%-34s %8d %5d %9d %5d %7d %5d" % ("TOTAL", tot["checked"], tot["DIFF"], tot["ORIG-ONLY"], tot["SIZE"], tot["REORDER"], tot["EXTRA"]))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
