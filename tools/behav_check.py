#!/usr/bin/env python3
"""Behaviour check of non-matching functions by value provenance (companion of equiv_check.py).

equiv_check.py compares calls, data names, constants and shape as bags; it cannot say *where* a value goes or
*where it comes from*. This tool runs a small symbolic dataflow over each function of the original object and
of ours and compares what the two do with memory and with calls, with register numbers, stack offsets and pool
offsets masked:

  ACC  field accesses: every load/store whose base is a parameter, a global, a call result or a value loaded
       from one of those (one level of pointer chasing per step, three deep), keyed by base provenance plus the
       folded displacement (element pointer + small displacement equals base + large displacement). Catches a
       wrong field offset (also float fields, which equiv_check folds into its constant pool), a wrong array
       element of a struct, and a wrong base (the scratch read instead of the work area at the same
       displacement). Stack and pool accesses are not keys.
  CST  constant stores: at a field both sides store to, the constants stored (ints and pool floats).
       Catches a 0 stored where the original stores a colour, a wrong texture id or stage value.
  VAL  stored values: at a field both sides store to, a constant on one side where the other stores a
       known non-constant value (a load, a parameter, a call result).
  STK  stores into stack locals (a prim's vertex colours): counts per stored value and width, and per frame offset
       when both functions have the same frame layout.
  ARG  call arguments: for each callee, the provenance of r3..r10 / f1..f8 at each call (in order), for the
       registers the call sites set (arity estimated from both sides). Catches a NULL or a literal passed where
       the original passes the previous call's result left in r3, a swapped argument, a wrong constant argument.
       Also the provenance of indirect call targets (mtctr).

Hits are 'H' (hard: likely a behaviour difference) or 's' (soft: likely codegen, shown with -v). A hit is not a
verdict: read the asm (`--function NAME -v` prints both sides' keys). Typical benign hits: a loop that walks a
pointer on one side and indexes on the other ("x" offsets), a value the other side recomputes instead of
loading, an inlined helper.

Usage (after `ninja`, repo root; Python standard library only):
  python tools/behav_check.py                          # every <100% function: game, sound, SDK/HSD, effect modules
  python tools/behav_check.py --unit unit_8002D674 -v  # one unit, with soft hits
  python tools/behav_check.py --function fx_band2_draw --dump   # print both sides' access/store/call keys
  python tools/behav_check.py --no-modules / --only-modules
  python tools/behav_check.py --selftest               # rebuild known historical bugs and check they are flagged
  python tools/behav_check.py --tsv out.tsv            # one row per function
Exit code 0 always (it is a report), except --selftest (1 when a fixture is not flagged).
"""
import argparse
import ast
import collections
import heapq
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import equiv_check as eq  # noqa: E402

Elf = eq.Elf
s16, s32 = eq.s16, eq.s32
R_PPC_ADDR32, R_PPC_ADDR16, R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA = 1, 3, 4, 5, 6
R_PPC_REL24, R_PPC_EMB_SDA21 = 10, 109
ANON_RE = eq.ANON_RE
SAVE_RESTORE_RE = eq.SAVE_RESTORE_RE
MAXDEPTH = 3
TRACE = bool(os.environ.get("BEHAV_TRACE"))  # print every recorded access with its address (debugging the tool)

D_LOAD = {32: (4, 0, 0), 33: (4, 1, 0), 34: (1, 0, 0), 35: (1, 1, 0), 40: (2, 0, 0), 41: (2, 1, 0), 42: (2, 0, 0),
          43: (2, 1, 0), 48: (4, 0, 1), 49: (4, 1, 1), 50: (8, 0, 1), 51: (8, 1, 1)}  # width, update, float
D_STORE = {36: (4, 0, 0), 37: (4, 1, 0), 38: (1, 0, 0), 39: (1, 1, 0), 44: (2, 0, 0), 45: (2, 1, 0),
           52: (4, 0, 1), 53: (4, 1, 1), 54: (8, 0, 1), 55: (8, 1, 1)}
X_LOAD = {23: (4, 0, 0), 55: (4, 1, 0), 87: (1, 0, 0), 119: (1, 1, 0), 279: (2, 0, 0), 311: (2, 1, 0),
          343: (2, 0, 0), 375: (2, 1, 0), 535: (4, 0, 1), 567: (4, 1, 1), 599: (8, 0, 1), 631: (8, 1, 1),
          534: (4, 0, 0), 790: (2, 0, 0), 20: (4, 0, 0)}
X_STORE = {151: (4, 0, 0), 183: (4, 1, 0), 215: (1, 0, 0), 247: (1, 1, 0), 407: (2, 0, 0), 439: (2, 1, 0),
           663: (4, 0, 1), 695: (4, 1, 1), 727: (8, 0, 1), 759: (8, 1, 1), 662: (4, 0, 0), 918: (2, 0, 0),
           983: (4, 0, 1), 150: (4, 0, 0)}
X_WRITE_A = {28, 60, 124, 444, 412, 316, 476, 284, 24, 536, 792, 824, 954, 922, 26, 0x3BA}
POINTERISH = ("P", "G", "R", "L", "S", "RA", "FN")


def is_x(off):
    return isinstance(off, tuple)


def add_off(off, k):
    if off is None:
        return None
    if is_x(off):
        return ("x", None if off[1] is None else off[1] + k)
    return off + k


def is_text(b):
    """Printable ASCII with Shift-JIS double-byte characters (the game's messages and formats such as "%4dＧ")."""
    i, n = 0, len(b)
    while i < n:
        c = b[i]
        if 32 <= c < 127 or c in (9, 10, 13):
            i += 1
        elif (0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC) and i + 1 < n and 0x40 <= b[i + 1] <= 0xFC and b[i + 1] != 0x7F:
            i += 2
        else:
            return False
    return True


PRINTF_RE = re.compile(r"%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|L|z|j|t)?([diouxXcspnfFeEgGaA%])")


def printf_gprs(text):
    """Integer (GPR) arguments a printf-style format reads after it, or None when it holds no conversion."""
    n, seen = 0, False
    for m in PRINTF_RE.finditer(text):
        if m.group(4) == "%":
            continue
        seen = True
        n += (m.group(1) == "*") + (m.group(2) == "*")
        if m.group(4) not in "fFeEgGaA":
            n += 1
    return n if seen or "%" not in text else None


def fmt_off(off):
    if off is None:
        return "?"
    if is_x(off):
        return "[i]" if off[1] is None else "[i]%+#x" % off[1]
    return "%+#x" % off


def fmt_desc(d):
    if d is None:
        return "?"
    k = d[0]
    if k == "P":
        return "arg%d" % d[1]
    if k == "FP":
        return "farg%d" % d[1]
    if k == "R":
        return "ret(%s)" % d[1]
    if k == "FR":
        return "fret(%s)" % d[1]
    if k == "G":
        return d[1]
    if k == "S":
        return "stack"
    if k == "C":
        v = d[1]
        return str(v) if -256 < v < 256 else hex(v & 0xFFFFFFFF)
    if k == "F":
        return repr(d[1])
    if k == "RO":
        return "rodata(%s)" % d[1]
    if k == "FN":
        return "&" + d[1]
    if k == "L":
        return "*(%s%s)" % (fmt_desc(d[1]), fmt_off(d[2]))
    if k == "V":
        return "%s%s" % (fmt_desc(d[1]), fmt_off(d[2]))
    return str(d)


class Fn:
    """Recorded features of one function."""

    def __init__(self):
        self.acc = collections.defaultdict(set)      # (base desc, off) -> {(L/S, width)}
        self.cst = collections.defaultdict(set)      # (base desc, off) -> {(width, value desc)}
        self.val = collections.defaultdict(set)      # (base desc, off) -> {value desc} (known non-const stores)
        self.unk = collections.Counter()             # (base desc, off) -> stores of unknown values
        self.calls = []                              # [(callee, args tuple, fargs tuple, fresh set)]
        self.nunk = 0                                # accesses with an unknown base
        self.unk_kind = collections.Counter()        # the same by kind (L, S)
        self.stk = collections.Counter()             # (width, float, value desc) of narrow/float stack stores
        self.stkw = collections.Counter()            # word stack stores of constants and loaded words (copies)
        self.pool = collections.Counter()            # (width, value) of integers loaded from read-only data
        self.sst = collections.defaultdict(set)      # frame offset -> {(width, const desc / "v" / None)}
        self.frame = 0                               # stack frame size (stwu r1)
        self.slay = set()                            # (frame offset, width) of every stack store
        self.vals = set()                            # every constant the function materialises (int and pool float)


class Analyzer:
    def __init__(self, e, other, ref):
        self.e, self.o, self.ref = e, other, ref
        self.eqa = eq.Analyzer(e, other, ref)
        self.text = e.sec_bytes(e.text)
        self.rel = e.relocs.get(e.text, {})
        self._same = {}

    # ---------------------------------------------------------------- naming
    def same_layout(self, secname):
        r = self._same.get(secname)
        if r is None:
            i, j = self.e.sec_index.get(secname), self.ref.sec_index.get(secname)
            r = i is not None and j is not None and self.e.secs[i]["size"] == self.ref.secs[j]["size"]
            self._same[secname] = r
        return r

    def canon_fn(self, nm):
        return nm if nm in self.o.names and not ANON_RE.match(nm) else "<local fn>"

    def sym_value(self, symidx, addend):
        """Abstract value of the address sym+addend: (prov, off)."""
        e = self.e
        s = e.syms[symidx]
        sh = s.shndx
        if sh == 0:
            m = eq.FN_NAME_RE.match(s.name)
            if m and addend and s.name.startswith("fn_"):
                return ("C", s32(int(m.group(1), 16) + addend)), 0  # packed constant dtk read as a pointer
            return ("G", s.name), addend
        if sh >= 0xFF00:
            return ("C", s32(s.value + addend)), 0
        addr = s.value + addend
        if sh == e.text:
            f = e.func_at(addr)
            if addend and f is not None and addr != f.value:
                m = eq.FN_NAME_RE.match(s.name)
                if m:
                    return ("C", s32(int(m.group(1), 16) + addend)), 0
            return ("FN", self.canon_fn(f.name if f else s.name)), 0
        sec = e.secs[sh]
        if not (sec["flags"] & 1) or sec["name"].startswith((".rodata", ".sdata2")):  # (writable .rodata: the data_type pragma)
            return ("RA", sh), addr  # read-only data (pool): resolved by content
        cov = e.covering(sh, addr) or e.preceding(sh, addr)
        ref = self.ref
        if cov is not None and e.is_jumptable(sh, cov):
            return ("JT",), None  # a switch table: control flow, not data
        st = self.data_string(sh, addr)
        if st is not None:
            return ("STR", st), 0  # a string (assert and report messages live in .data/.sdata): by content
        if cov is not None and not ANON_RE.match(cov.name) and (e is ref or cov.name in ref.names):
            return self.retarget_ref(cov.name, addr - cov.value)
        if ref is not None and e is not ref:
            ri = ref.sec_index.get(sec["name"])
            rc = (ref.covering(ri, addr) or ref.preceding(ri, addr)) if ri is not None else None
            # our local or differently named data: the original's symbol at the same section offset, when the
            # section has the same size or the two symbols do (a matched unit's data sits where the original's does)
            if rc is not None and not ANON_RE.match(rc.name) and (
                    self.same_layout(sec["name"]) or (cov is not None and rc.value <= cov.value
                                                      and cov.value + cov.size <= rc.value + max(rc.size, 1))):
                return ("G", rc.name), addr - rc.value
        if cov is not None and not ANON_RE.match(cov.name):
            return ("G", cov.name), addr - cov.value
        return ("G", "<local %s>" % sec["name"]), None

    def data_string(self, sh, addr):
        """The text at addr when it starts a printable string (4 characters or more), else None."""
        data = self.e.sec_bytes(sh)
        if not data or addr is None or addr < 0 or addr >= len(data) or (addr and data[addr - 1] != 0 and addr % 4):
            return None
        end = data.find(b"\0", addr, addr + 512)
        if end - addr >= 4 and is_text(data[addr:end]):
            return data[addr:end].decode("latin-1")
        return None

    def retarget_ref(self, name, off):
        """A name the original defines: re-cover by the original's layout (it may split the name finer)."""
        ref = self.ref
        if ref is None or off is None:
            return ("G", name), off
        r = eq.sym_range(ref, name)
        if r is None:
            return ("G", name), off
        sh, lo, hi = r
        addr = lo + off
        rc = ref.covering(sh, addr)
        if rc is not None and not ANON_RE.match(rc.name) and rc.name != name:
            return ("G", rc.name), addr - rc.value
        return ("G", name), off

    def extern_value(self, name, off):
        return self.retarget_ref(name, off)

    def ro_desc(self, sh, addr):
        """Canonical description of a read-only address: its content."""
        data = self.e.sec_bytes(sh)
        if addr is None or is_x(addr) or addr >= len(data):
            return ("RO", "?")
        end = data.find(b"\0", addr, addr + 512)
        if end > addr + 1 and is_text(data[addr:end]):
            return ("RO", repr(data[addr:end].decode("latin-1")))
        return ("RO", data[addr:addr + 8].hex())

    def ro_load(self, sh, addr, width, flt):
        """Value read from read-only data (a pool constant, a table entry)."""
        e = self.e
        if addr is None or is_x(addr):
            return None
        rel = e.relocs.get(sh, {}).get(addr)
        if rel and rel[0] == R_PPC_ADDR32 and width == 4:
            return self.sym_value(rel[1], rel[2])
        data = e.sec_bytes(sh)
        if addr < 0 or addr + width > len(data):
            return None
        b = data[addr:addr + width]
        if flt:
            v = struct.unpack(">f", b)[0] if width == 4 else struct.unpack(">d", b)[0]
            return ("F", v), 0
        v = int.from_bytes(b, "big")
        return ("C", s32(v)), 0

    # ---------------------------------------------------------------- descriptors
    def desc(self, v, depth=0):
        """Canonical, object-independent description of an abstract value (prov, off)."""
        if v is None:
            return None
        p, off = v
        k = p[0]
        if k == "RA":
            return self.ro_desc(p[1], off)
        if k in ("C", "F"):
            return p
        if k == "S":
            return ("S",)  # stack frame layouts differ: any stack address is "the stack"
        if k == "CAT":
            return ("CAT",) + tuple(self.desc(x, depth) for x in p[1])
        if k in ("H", "I"):
            return None
        if k == "L":
            bd = ("deep",) if depth >= MAXDEPTH else self.desc((p[1], 0), depth + 1)
            inner = ("L", bd, p[2], p[3])
            return inner if not off else ("V", inner, off)
        if off == 0:
            return p
        return ("V", p, off)

    def base_key(self, v, disp):
        """(base desc, offset) of an access through v + disp, or None (unknown, stack, pool)."""
        if v is None:
            return None
        p, off = v
        if p[0] in ("S", "RA", "C", "F", "FN", "I", "JT", "STR"):
            return None
        off = add_off(off, disp) if off is not None else None
        if p[0] == "G" and off is not None:
            # re-cover a global by the original's layout (our source may define one symbol where the original has
            # several: a struct of tables against separate tables)
            k = off[1] if is_x(off) else off
            if k is not None:
                (gp, nk) = self.retarget_ref(p[1], k)
                if gp != p:
                    return (gp, ("x", nk) if is_x(off) else nk)
        return (self.desc((p, 0)), off)

    # ---------------------------------------------------------------- dataflow
    def analyze(self, f):
        e = self.e
        start, end = f.value, f.value + f.size
        self._fs, self._fe = start, end
        leaders, succ, jt = self.eqa.decode_cfg(f)
        self.eqa._fstart, self.eqa._fend = start, end
        blocks = []
        for i, a in enumerate(leaders):
            b = leaders[i + 1] if i + 1 < len(leaders) else end
            blocks.append((a, b))
        by_start = {a: (a, b) for a, b in blocks}

        def targets_of(a):
            b = by_start[a][1]
            last = b - 4
            s = succ.get(last)
            w_last = struct.unpack(">I", self.text[last:last + 4])[0]
            if s == "switch" or (w_last >> 26 == 19 and (w_last >> 1) & 0x3FF == 528 and not (w_last & 1)):
                ts = self.bounded_switch(last, start, end)
                if ts is None:
                    # a switch whose bound or table was not found: every code address the data points at (a table
                    # that dtk split into several symbols would otherwise lose cases on one side only)
                    ts = sorted((set(jt) | set(s if isinstance(s, list) else ())) - {start})  # (a function-pointer table points at the entry)
            elif s is None:
                ts = [b] if b < end else []
            else:
                ts = s
            return [t for t in ts if t in by_start]

        tmap = {a: targets_of(a) for a in by_start}
        # reverse postorder: the worklist always takes the earliest block in it, so a loop settles (its counters and
        # walked pointers generalised at the header) before the blocks after it see its values; a stack order let
        # a block after a loop keep a first-iteration constant (a counter's 21, a pointer at element 21) as the
        # known part of its indexed values
        post, seen = [], {start}
        stack = [(start, iter(tmap[start]))]
        while stack:
            a, it = stack[-1]
            t = next(it, None)
            if t is None:
                post.append(a)
                stack.pop()
            elif t not in seen:
                seen.add(t)
                stack.append((t, iter(tmap[t])))
        rpo = {a: i for i, a in enumerate(reversed(post))}
        init = self.entry_state()
        ins = {start: init}
        work = [(0, start)]
        queued = {start}
        guard = 0
        decided = {}
        while work and guard < 20000:
            guard += 1
            _, a = heapq.heappop(work)
            queued.discard(a)
            b = by_start[a][1]
            st = self.copy(ins[a])
            self.run(None, a, b, st)
            # a branch on a constant (a never taken alternative: `sel = 0; if (sel == 0) ... else ...`): the edge it
            # takes, decided again at every visit (the last visit sees the loop-generalised state)
            taken = self.const_branch(a, b, ins[a])
            decided.pop(a, None)
            if taken is not None and len(tmap[a]) == 2:
                w_last = struct.unpack(">I", self.text[b - 4:b])[0]
                tgt = b - 4 + s16(w_last & 0xFFFC)
                keep = tgt if taken else b
                if keep in tmap[a]:
                    decided[a] = keep
            for t in tmap[a]:
                cur = ins.get(t)
                if cur is None:
                    ins[t] = self.copy(st)
                elif not self.join(cur, st):
                    continue
                if t not in queued:
                    queued.add(t)
                    heapq.heappush(work, (rpo.get(t, len(rpo)), t))
        # blocks only reachable through the untaken side of a constant branch: their accesses are kept apart
        # (F.dead), so the other function's live copy of them (a load the original hoisted out of the dead
        # alternative) is not reported, and their own are not either
        live, todo = {start}, [start]
        while todo:
            a = todo.pop()
            for t in ([decided[a]] if a in decided else tmap[a]):
                if t not in live:
                    live.add(t)
                    todo.append(t)
        F = Fn()
        F.dead = Fn()
        for a, b in blocks:
            st = self.copy(ins[a]) if a in ins else self.empty_state()
            self.run(F if a in live or a not in seen else F.dead, a, b, st)
        return F

    def const_branch(self, a, b, st_in):
        """Whether the conditional branch ending block [a, b) is taken (True/False) when its condition register is
        a cmpwi/cmplwi of a register holding a constant against an immediate, else None."""
        last = b - 4
        w = struct.unpack(">I", self.text[last:last + 4])[0]
        if w >> 26 != 16 or w & 1:
            return None
        bo, bi = (w >> 21) & 31, (w >> 16) & 31
        if bo & 0x14 == 0x14 or not bo & 4:
            return None  # always taken, or a ctr loop
        field = bi >> 2
        for q in range(last - 4, a - 4, -4):
            x = struct.unpack(">I", self.text[q:q + 4])[0]
            op = x >> 26
            if op in (10, 11):
                if (x >> 23) & 7 != field:
                    continue
                if (x >> 21) & 1:
                    return None
                st = self.copy(st_in)
                self.run(None, a, q, st)
                v = st["g"][(x >> 16) & 31]
                if v is None or v[0][0] != "C":
                    return None
                if op == 11:
                    lhs, rhs = s32(v[0][1]), s16(x & 0xFFFF)
                else:
                    lhs, rhs = v[0][1] & 0xFFFFFFFF, x & 0xFFFF
                bit = (lhs < rhs, lhs > rhs, lhs == rhs, False)[bi & 3]
                return bit == bool(bo & 8)
            # anything else that may write a condition field ends the search
            if op in (13, 28, 29, 19, 59, 63) or (op in (20, 21, 23, 31) and x & 1):
                return None
            if op == 31 and (x >> 1) & 0x3FF in (0, 32, 144, 512):
                return None
        return None

    def bounded_switch(self, pc, start, end):
        """Targets of the switch at the bcctr pc from its own bound and table: `cmplwi rX, N` before it gives the
        entry count N + 1, the table address comes from its lis/addi pair; the entries are read from the data
        relocations whatever symbols dtk cut the table into. None when the pattern is not there (the caller then
        takes every code address the data points at, which joins the states of unrelated switches' cases and lets
        a register one case reuses look reused by the others)."""
        e = self.e
        n = taddr = tsh = None
        for q in range(pc - 4, max(start, pc - 64) - 1, -4):
            w = struct.unpack(">I", self.text[q:q + 4])[0]
            if n is None and w >> 26 == 10 and not (w >> 21 & 1):
                n = (w & 0xFFFF) + 1
            r = self.rel.get(q + 2) or self.rel.get(q)
            if taddr is None and r and r[0] == R_PPC_ADDR16_LO:
                sy = e.syms[r[1]]
                if 0 < sy.shndx < 0xFF00 and sy.shndx != e.text:
                    taddr, tsh = sy.value + r[2], sy.shndx
            if n is not None and taddr is not None:
                break
        if n is None or taddr is None or n > 4096:
            return None
        rels = e.relocs.get(tsh, {})
        out = []
        for i in range(n):
            x = rels.get(taddr + 4 * i)
            if not x or x[0] != R_PPC_ADDR32:
                return None
            sy = e.syms[x[1]]
            t = sy.value + x[2]
            if sy.shndx != e.text or not start <= t < end:
                return None
            out.append(t)
        return sorted(set(out))

    def entry_state(self):
        g = [None] * 32
        fl = [None] * 32
        for i in range(8):
            g[3 + i] = (("P", i), 0)
            fl[1 + i] = (("FP", i), 0)
        g[1] = (("S",), 0)
        return {"g": g, "f": fl, "slots": {}, "ctr": None, "fresh": frozenset()}

    def empty_state(self):
        g = [None] * 32
        g[1] = (("S",), 0)
        return {"g": g, "f": [None] * 32, "slots": {}, "ctr": None, "fresh": frozenset()}

    @staticmethod
    def copy(st):
        return {"g": list(st["g"]), "f": list(st["f"]), "slots": dict(st["slots"]), "ctr": st["ctr"],
                "fresh": st["fresh"]}

    @staticmethod
    def jv(x, y):
        if x == y or x is None:
            return x, False
        if y is None:
            return None, True
        if x[0][0] in ("I", "C") and y[0][0] in ("I", "C"):
            # a loop counter (constants that differ per iteration) becomes a pure index (additive part 0); an index
            # keeps the additive part it enters the loop with, like a walked pointer keeps its offset
            if x[0][0] == "C":
                if y[0][0] == "I":
                    # a block after the loop header: its first visit saw the first iteration's constant (r28 + 20 =
                    # 20), a later one the index already generalised at the header (i + 20); keep the latter
                    return y, True
                return ((("I",), 0), True)
            return x, False
        if x[0] == y[0] and x[0][0] not in ("C", "F"):
            # a pointer walked by a loop: keep the offset it enters the loop with as the known part, so its
            # accesses compare with the indexed form (base + i * size + field)
            if x[1] is not None and not is_x(x[1]):
                if y[1] is not None and is_x(y[1]) and y[1][1] is not None:
                    # a block after the loop header that first saw the first iteration's pointer: the later visit
                    # carries the form already generalised at the header (like an index, see above)
                    return y, True
                return (x[0], ("x", x[1])), True
            return x, False
        # a value loaded through a pointer before a loop and kept in a register: one visit has the pointer's first
        # element (+K), a later one the generalised element ([i]+K); keep the generalised one
        if gen_of(x, y):
            return y, True
        if gen_of(y, x):
            return x, False
        return None, True

    def join(self, cur, st):
        ch = False
        for kind in ("g", "f"):
            a, b = cur[kind], st[kind]
            for i in range(32):
                v, c = self.jv(a[i], b[i])
                if c:
                    a[i] = v
                    ch = True
        sl = cur["slots"]
        for k in list(sl):
            v, c = self.jv(sl[k], st["slots"].get(k))
            if c:
                ch = True
                if v is None:
                    del sl[k]
                else:
                    sl[k] = v
        v, c = self.jv(cur["ctr"], st["ctr"])
        if c:
            cur["ctr"] = v
            ch = True
        fr = cur["fresh"] | st["fresh"]
        if fr != cur["fresh"]:
            cur["fresh"] = fr
            ch = True
        return ch

    def run(self, F, a, b, st):
        self._F = F
        for pc in range(a, b, 4):
            self.step(F, st, pc)

    # ---------------------------------------------------------------- one instruction
    def setg(self, st, r, v):
        st["g"][r] = v
        if v is not None and v[0][0] == "C" and self._F is not None:
            self._F.vals.add(v[0])
        if 3 <= r <= 10:
            st["fresh"] = st["fresh"] | {r}

    def setf(self, st, r, v):
        st["f"][r] = v
        if v is not None and v[0][0] == "F" and self._F is not None:
            self._F.vals.add(v[0])
        if 1 <= r <= 8:
            st["fresh"] = st["fresh"] | {32 + r}

    def call(self, F, st, callee):
        if F is not None:
            F.calls.append((callee, tuple(self.desc(st["g"][r]) for r in range(3, 11)),
                            tuple(self.desc(st["f"][r]) for r in range(1, 9)), st["fresh"]))
        g, fl = st["g"], st["f"]
        for r in [0] + list(range(3, 13)):
            g[r] = None
        for r in range(0, 14):
            fl[r] = None
        g[3] = (("R", callee), 0)
        fl[1] = (("FR", callee), 0)
        st["fresh"] = frozenset()
        st["ctr"] = None

    def callee_name(self, symidx, addend):
        e = self.e
        s = e.syms[symidx]
        if s.shndx == 0:
            m = SAVE_RESTORE_RE.match(s.name)
            return m.group(1) + "*" if m else s.name
        if s.shndx == e.text:
            f = e.func_at(s.value + addend)
            return self.canon_fn(f.name if f else s.name)
        return s.name

    def addv(self, x, y):
        """Sum of two abstract values. An index is ("I",) with its additive constant as the offset (None when
        unknown); a pointer plus an index keeps the pointer with an indexed offset whose known part is the
        pointer's offset plus the index's constant."""
        def cls(v):
            if v is None:
                return "u"  # unknown: may be the pointer itself, so pointer + unknown is unknown
            k = v[0][0]
            if k == "C":
                return "c"
            if k == "I":
                return "i"
            if k == "L":
                return "l"
            if k in POINTERISH:
                return "p"  # (a stack address plus an index: a stack array, handled by access() as the stack)
            return "?"

        def ik(v):
            return 0 if v is None else v[1]

        def plus(p, k):
            off = p[1]
            if off is None or k is None:
                return (p[0], ("x", None))
            if is_x(off):
                return (p[0], ("x", None if off[1] is None else off[1] + k))
            return (p[0], ("x", off + k))

        a, b = cls(x), cls(y)
        if a == "c" and b == "c":
            return (("C", s32(x[0][1] + y[0][1])), 0)
        if a == "c":
            x, y, a, b = y, x, b, a
        if b == "c":
            if a == "i":
                return (("I",), None if ik(x) is None else ik(x) + y[0][1])
            if a in ("p", "l"):
                return (x[0], add_off(x[1], y[0][1]))
            return None
        if a == "i" and b in ("p", "l"):
            x, y, a, b = y, x, b, a
        if a == "p" and b in ("i", "l"):
            return plus(x, ik(y) if b == "i" else 0)
        if a == "l" and b == "i":
            return plus(x, ik(y))
        if a == "i" and b == "i":
            return (("I",), None if ik(x) is None or ik(y) is None else ik(x) + ik(y))
        return None

    def lin(self, v, f):
        """An index value through a linear map f (mulli, slwi): constants map, unknowns start a new index."""
        if v is not None and v[0][0] == "C":
            return (("C", s32(f(v[0][1]))), 0)
        if v is not None and v[0][0] == "I":
            return (("I",), None if v[1] is None else s32(f(v[1])))
        return (("I",), 0)

    def access(self, F, st, base, disp, width, store, flt, rs, update_reg=None):
        """A memory access at base+disp; returns the loaded value for loads."""
        e = self.e
        val = None
        if base is not None and base[0][0] == "S":
            # stack: spill slots by the frame offset; narrow and float stores of known values are counted (struct
            # members of a local, such as a prim's vertex colours, compared by value since frames differ)
            off = base[1]
            v = (st["f"][rs] if flt else st["g"][rs]) if store else None
            if store and F is not None and (flt or width < 4):
                d = self.desc(v)
                if d is not None and d[0] == "C" and width < 4:
                    d = ("C", d[1] & ((1 << (8 * width)) - 1))
                F.stk[(width, bool(flt), d)] += 1
            if store and F is not None and width == 4 and not flt:
                d = self.desc(v)
                if d is not None and d[0] in ("C", "L"):
                    F.stkw[d] += 1
                if v is not None and v[0][0] == "CAT":
                    # a word copy of four bytes stored one by one (`q.v[2].color = q.v[1].color` after byte stores):
                    # counted as the four byte stores the other side may make instead
                    for part in v[0][1]:
                        d = self.desc(part)
                        if d is not None and d[0] == "C":
                            d = ("C", d[1] & 0xFF)
                        F.stk[(1, False, d)] += 1
            if store and F is not None and off is not None and not is_x(off):
                F.slay.add((off + disp, width))
                d = self.desc(v)
                if d is not None and d[0] == "C" and width < 4:
                    d = ("C", d[1] & ((1 << (8 * width)) - 1))
                if flt or width < 4 or (d is not None and d[0] in ("C", "F")):
                    F.sst[off + disp].add((width, d if d is None or d[0] in ("C", "F") else "v"))
            if off is not None and not is_x(off):
                slot = off + disp
                if store:
                    for k in [k for k in st["slots"] if k[0] < slot + width and slot < k[0] + k[2]]:
                        del st["slots"][k]
                    if v is not None:
                        st["slots"][(slot, flt, width)] = v
                        if v[0][0] == "CAT":
                            for i, part in enumerate(v[0][1]):
                                st["slots"][(slot + i, False, 1)] = part
                else:
                    val = st["slots"].get((slot, flt, width))
                    if val is None and width == 4 and not flt:
                        parts = tuple(st["slots"].get((slot + i, False, 1)) for i in range(4))
                        if all(x is not None for x in parts):
                            val = (("CAT", parts), 0)
            elif store:
                # a store into a stack array at an index (stwx, a walked pointer): any slot at or above the array's
                # known start may change (an unknown offset: any slot). Their remembered constants are dropped, so
                # a value reloaded after the loop is not taken for the constant stored before it; other values
                # (spilled pointers, the array's extent unknown) are kept, or every spilled base would be lost
                lo = off[1] + disp if off is not None and off[1] is not None else None
                for k in [k for k in st["slots"] if (lo is None or k[0] + k[2] > lo)
                          and st["slots"][k] is not None and st["slots"][k][0][0] in ("C", "F")]:
                    del st["slots"][k]
            return val
        if base is not None and base[0][0] == "RA":
            off = add_off(base[1], disp)
            if not store:
                v = self.ro_load(base[0][1], off, width, flt)
                if F is not None and not flt and v is not None and v[0][0] == "C":
                    F.pool[(width, v[0][1])] += 1  # an integer read from the pool (a colour template's word)
                return v
            return None
        key = self.base_key(base, disp)
        if F is not None:
            if key is None:
                F.nunk += 1
                F.unk_kind["S" if store else "L"] += 1
            else:
                F.acc[key].add(("S" if store else "L", width))
                if TRACE:
                    print("  trace %s %#x %s %s%s" % (os.path.basename(self.e.path), self._pc, "S" if store else "L",
                                                     fmt_desc(key[0]), fmt_off(key[1])))
                if store:
                    v = st["f"][rs] if flt else st["g"][rs]
                    d = self.desc(v)
                    if d is not None and d[0] in ("C", "F"):
                        if d[0] == "C" and width < 4:
                            d = ("C", d[1] & ((1 << (8 * width)) - 1))
                        F.cst[key].add((width, d))
                    elif d is not None:
                        F.val[key].add(d)
                    else:
                        F.unk[key] += 1
        if not store:
            if base is None:
                return None
            if self.depth(base) >= MAXDEPTH:
                return None
            bp, boff = base[0], add_off(base[1], disp) if base[1] is not None else None
            if key is not None and bp[0] == "G" and key[0] != self.desc((bp, 0)):
                # a global re-covered by the original's layout (the access key already is): name the loaded value by
                # the same symbol, so a table read through a neighbour's address (one base for a block of .data)
                # compares with the original's direct read
                bp, boff = key[0], key[1]
            return (("L", bp, boff, ("f%d" if flt else "%d") % width), 0)
        return None

    def depth(self, v):
        d = 0
        p = v[0] if v is not None else None
        while p is not None and p[0] == "L":
            d += 1
            p = p[1]
        return d

    def step(self, F, st, pc):
        self._pc = pc
        e = self.e
        w = struct.unpack(">I", self.text[pc:pc + 4])[0]
        op = w >> 26
        rd = (w >> 21) & 31
        ra = (w >> 16) & 31
        rb = (w >> 11) & 31
        r = self.rel.get(pc) or self.rel.get(pc + 2)
        rt = r[0] if r else None
        g = st["g"]
        if op in (14, 15):  # addi addis
            imm = s16(w & 0xFFFF)
            if op == 14 and r and rt in (R_PPC_ADDR16_LO, R_PPC_ADDR16, R_PPC_EMB_SDA21):
                self.setg(st, rd, self.sym_value(r[1], r[2]))
            elif op == 15 and r and rt in (R_PPC_ADDR16_HA, R_PPC_ADDR16_HI):
                self.setg(st, rd, (("H",), 0))
            elif ra == 0:
                self.setg(st, rd, (("C", s32(imm if op == 14 else imm << 16)), 0))
            else:
                add = imm if op == 14 else imm << 16
                x = g[ra]
                if x is not None and x[0][0] == "C":
                    self.setg(st, rd, (("C", s32(x[0][1] + add)), 0))
                elif x is not None and x[0][0] not in ("F", "H"):
                    self.setg(st, rd, (x[0], add_off(x[1], add)))
                else:
                    self.setg(st, rd, None)  # an unknown value plus a constant (may be a pointer)
        elif op in (24, 25):  # ori oris
            if w == 0x60000000:
                return
            v = (w & 0xFFFF) << (16 if op == 25 else 0)
            x = g[rd]
            if x is not None and x[0][0] == "C":
                self.setg(st, ra, (("C", s32(x[0][1] | v)), 0))
            else:
                self.setg(st, ra, None)
        elif op == 21:  # rlwinm
            sh, mb, me = rb, (w >> 6) & 31, (w >> 1) & 31
            x = g[rd]
            if x is not None and x[0][0] == "C":
                v = x[0][1] & 0xFFFFFFFF
                v = ((v << sh) | (v >> (32 - sh))) & 0xFFFFFFFF if sh else v
                self.setg(st, ra, (("C", s32(v & eq.rot_mask(mb, me))), 0))
            elif mb == 0 and me == 31 - sh:  # slwi: linear
                self.setg(st, ra, self.lin(x, lambda v: v << sh))
            else:
                self.setg(st, ra, (("I",), 0 if x is None or x[0][0] != "I" or x[1] == 0 else None))
        elif op in (26, 27, 28, 29, 20, 23):
            self.setg(st, ra, (("I",), None))
        elif op == 7:  # mulli: linear
            imm = s16(w & 0xFFFF)
            self.setg(st, rd, self.lin(g[ra], lambda v: v * imm))
        elif op in (8, 12, 13):
            imm = s16(w & 0xFFFF)
            x = g[ra]
            if op == 8:
                self.setg(st, rd, (("C", s32(imm - x[0][1])), 0) if x is not None and x[0][0] == "C" else (("I",), None))
            else:
                self.setg(st, rd, self.addv(x, (("C", imm), 0)) if x is None or x[0][0] in ("C", "I") else (("I",), None))
        elif op in D_LOAD or op in D_STORE:
            store = op in D_STORE
            if op == 37 and rd == 1 and ra == 1 and F is not None:
                F.frame = -s16(w & 0xFFFF)
                return
            width, upd, flt = (D_STORE if store else D_LOAD)[op]
            disp = s16(w & 0xFFFF)
            if r and rt in (R_PPC_ADDR16_LO, R_PPC_ADDR16, R_PPC_EMB_SDA21):
                base = self.sym_value(r[1], r[2])
                disp = 0
            elif ra == 0:
                base = None
            else:
                base = g[ra]
                if base is not None and base[0][0] in ("C", "H", "F", "I"):
                    base = None
            v = self.access(F, st, base, disp, width, store, flt, rd)
            if not store:
                if flt:
                    self.setf(st, rd, v)
                else:
                    self.setg(st, rd, v)
            if upd and ra:
                self.setg(st, ra, None if g[ra] is None else (g[ra][0], add_off(g[ra][1], disp)))
        elif op in (46, 47):  # lmw stmw
            if op == 46:
                for q in range(rd, 32):
                    g[q] = None
            elif ra != 1 and F is not None:
                for q in range(rd, 32):
                    self.access(F, st, g[ra], s16(w & 0xFFFF) + 4 * (q - rd), 4, True, 0, q)
        elif op in (56, 57, 60, 61):  # psq_l psq_st
            disp = (w & 0xFFF) - 0x1000 if (w & 0x800) else (w & 0xFFF)
            store = op >= 60
            base = g[ra] if ra else None
            if base is not None and base[0][0] in ("C", "H", "F", "I"):
                base = None
            if base is not None and base[0][0] not in ("S", "RA"):
                key = self.base_key(base, disp)
                if F is not None and key is not None:
                    F.acc[key].add(("S" if store else "L", "q"))
            if not store:
                self.setf(st, rd, None)
            if op in (57, 61) and ra:
                self.setg(st, ra, None)
        elif op == 16:  # bc
            if w & 1:
                self.call(F, st, "<bc-call>")
        elif op == 18:  # b / bl
            lk = w & 1
            li = w & 0x03FFFFFC
            if li & 0x02000000:
                li -= 0x04000000
            tgt = pc + li
            name = None
            if r and rt == R_PPC_REL24:
                s = e.syms[r[1]]
                if s.shndx == e.text and self._fs <= s.value + r[2] < self._fe and not lk:
                    return
                name = self.callee_name(r[1], r[2])
            else:
                if not lk and self._fs <= tgt < self._fe:
                    return
                f2 = e.func_at(tgt)
                name = self.canon_fn(f2.name if f2 else "<unknown>")
            if name.startswith(("_savegpr", "_restgpr", "_savefpr", "_restfpr")):
                return
            self.call(F, st, name)
        elif op == 19:
            xo = (w >> 1) & 0x3FF
            if xo == 528 and (w & 1):  # bcctrl
                self.call(F, st, "<indirect %s>" % (fmt_desc(self.desc(st["ctr"])) if st["ctr"] else "?"))
            elif xo == 528 and not (w & 1) and (rd & 0x14) == 0x14 and st["ctr"] is not None \
                    and st["ctr"][0][0] != "RA":
                self.call(F, st, "<indirect %s>" % fmt_desc(self.desc(st["ctr"])))  # tail call through ctr
            elif xo == 16 and (w & 1):
                self.call(F, st, "<indirect lr>")
        elif op == 31:
            xo = (w >> 1) & 0x3FF
            if xo in X_LOAD or xo in X_STORE:
                store = xo in X_STORE
                width, upd, flt = (X_STORE if store else X_LOAD)[xo]
                x = g[ra] if ra else (("C", 0), 0)
                y = g[rb]
                base = self.addv(x, y)
                if base is not None and base[0][0] in ("C", "H", "F", "I"):
                    base = None
                v = self.access(F, st, base, 0, width, store, flt, rd)
                if not store:
                    if flt:
                        self.setf(st, rd, v)
                    else:
                        self.setg(st, rd, v)
                if upd and ra:
                    self.setg(st, ra, base)
            elif xo == 444 and rd == rb:  # mr
                self.setg(st, ra, g[rd])
            elif xo == 266:  # add
                self.setg(st, rd, self.addv(g[ra], g[rb]))
            elif xo == 40:  # subf rd = rb - ra
                x, y = g[ra], g[rb]
                if x is not None and x[0][0] == "C" and y is not None:
                    self.setg(st, rd, self.addv(y, (("C", -x[0][1]), 0)))
                else:
                    self.setg(st, rd, (("I",), None))
            elif xo == 467:  # mtspr
                spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
                if spr == 9:
                    st["ctr"] = g[rd]
            elif xo in X_WRITE_A:
                if xo == 24 and g[rd] is not None and g[rb] is not None and g[rb][0][0] == "C":  # slw by a constant
                    n = g[rb][0][1] & 63
                    self.setg(st, ra, self.lin(g[rd], lambda v: v << n) if n < 32 else (("C", 0), 0))
                else:
                    self.setg(st, ra, (("I",), None))
            elif xo in (0, 32, 86, 470, 54, 278, 246, 1014, 598, 854, 982, 306, 566, 4, 144, 210, 242, 595, 659,
                        512, 83, 146):
                if xo == 83:  # mfmsr
                    self.setg(st, rd, None)
            elif xo in (339, 19, 371):  # mfspr mfcr mftb
                self.setg(st, rd, None)
            elif xo & 0x1FF == 235:  # mullw: an index times a variable
                self.setg(st, rd, (("I",), 0))
            else:
                self.setg(st, rd, (("I",), None))
        elif op in (59, 63):
            xo10 = (w >> 1) & 0x3FF
            if op == 63 and xo10 in (0, 32, 64, 38, 70, 134, 711, 583):
                if xo10 == 583:
                    self.setf(st, rd, None)
                return
            if op == 63 and xo10 == 72:  # fmr
                self.setf(st, rd, st["f"][rb])
            else:
                self.setf(st, rd, None)
        elif op == 4:
            self.setf(st, rd, None)
        elif op in (10, 11, 3, 2, 17):
            pass


# ----------------------------------------------------------------------------- callee arity (parameter registers read)

LOGIC_ONE = {824, 954, 922, 26}
ARITH_ONE = {104, 202, 234, 200, 232}


def uses_defs(w):
    """(uses, defs) register sets of one instruction; GPRs 0..31, FPRs 32..63."""
    op = w >> 26
    d = (w >> 21) & 31
    a = (w >> 16) & 31
    b = (w >> 11) & 31
    c = (w >> 6) & 31
    U, D = set(), set()
    if op in (7, 8, 12, 13):
        U.add(a)
        D.add(d)
    elif op in (10, 11):
        U.add(a)
    elif op in (14, 15):
        if a:
            U.add(a)
        D.add(d)
    elif op == 20:
        U.update((d, a))
        D.add(a)
    elif op == 21:
        U.add(d)
        D.add(a)
    elif op == 23:
        U.update((d, b))
        D.add(a)
    elif op in (24, 25, 26, 27, 28, 29):
        U.add(d)
        D.add(a)
    elif op == 31:
        xo = (w >> 1) & 0x3FF
        if xo in (0, 32):
            U.update((a, b))
        elif xo in X_LOAD:
            _, upd, flt = X_LOAD[xo]
            if a:
                U.add(a)
            U.add(b)
            D.add(32 + d if flt else d)
            if upd:
                D.add(a)
        elif xo in X_STORE:
            _, upd, flt = X_STORE[xo]
            U.update((32 + d if flt else d, b))
            if a:
                U.add(a)
            if upd:
                D.add(a)
        elif xo in X_WRITE_A:
            U.add(d)
            if xo not in LOGIC_ONE:
                U.add(b)
            D.add(a)
        elif xo in (467, 144):
            U.add(d)
        elif xo in (339, 19, 83, 371):
            D.add(d)
        elif xo in (86, 470, 54, 278, 246, 1014, 982, 598, 854, 306, 566, 4, 210, 242, 595, 659, 512, 146):
            if xo in (86, 470, 54, 278, 246, 1014, 982):
                if a:
                    U.add(a)
                U.add(b)
        else:
            U.add(a)
            if (xo & 0x1FF) not in ARITH_ONE:
                U.add(b)
            D.add(d)
    elif op in D_LOAD:
        _, upd, flt = D_LOAD[op]
        if a:
            U.add(a)
        D.add(32 + d if flt else d)
        if upd:
            D.add(a)
    elif op in D_STORE:
        _, upd, flt = D_STORE[op]
        U.add(32 + d if flt else d)
        if a:
            U.add(a)
        if upd:
            D.add(a)
    elif op == 46:
        U.add(a)
        D.update(range(d, 32))
    elif op == 47:
        U.update(range(d, 32))
        U.add(a)
    elif op in (56, 57):
        U.add(a)
        D.add(32 + d)
    elif op in (60, 61):
        U.update((32 + d, a))
    elif op in (59, 63):
        xo10 = (w >> 1) & 0x3FF
        xo5 = (w >> 1) & 31
        if op == 63 and xo10 in (0, 32, 64):
            U.update((32 + a, 32 + b))
        elif op == 63 and xo10 in (12, 14, 15, 40, 72, 136, 264):
            U.add(32 + b)
            D.add(32 + d)
        elif op == 63 and xo10 == 583:
            D.add(32 + d)
        elif op == 63 and xo10 == 711:
            U.add(32 + b)
        elif op == 63 and xo10 in (38, 70, 134):
            pass
        elif xo5 in (18, 20, 21):
            U.update((32 + a, 32 + b))
            D.add(32 + d)
        elif xo5 == 25:
            U.update((32 + a, 32 + c))
            D.add(32 + d)
        elif xo5 in (23, 28, 29, 30, 31):
            U.update((32 + a, 32 + b, 32 + c))
            D.add(32 + d)
        elif xo5 in (22, 24, 26):
            U.add(32 + b)
            D.add(32 + d)
    elif op == 4:  # paired singles
        xo10 = (w >> 1) & 0x3FF
        xo6 = (w >> 1) & 0x3F
        xo5 = (w >> 1) & 31
        if xo6 in (6, 38):  # psq_lx psq_lux
            U.update((a, b) if a else (b,))
            D.add(32 + d)
            if xo6 == 38:
                D.add(a)
        elif xo6 in (7, 39):  # psq_stx psq_stux
            U.update((32 + d, b))
            if a:
                U.add(a)
            if xo6 == 39:
                D.add(a)
        elif xo10 in (0, 32, 64, 96):  # ps_cmp*
            U.update((32 + a, 32 + b))
        elif xo10 in (40, 72, 136, 264):  # ps_neg ps_mr ps_nabs ps_abs
            U.add(32 + b)
            D.add(32 + d)
        elif xo10 in (528, 560, 592, 624):  # ps_merge*
            U.update((32 + a, 32 + b))
            D.add(32 + d)
        elif xo10 == 1014:  # dcbz_l
            U.update((a, b) if a else (b,))
        elif xo5 in (18, 20, 21):
            U.update((32 + a, 32 + b))
            D.add(32 + d)
        elif xo5 in (12, 13, 25):
            U.update((32 + a, 32 + c))
            D.add(32 + d)
        elif xo5 == 10:  # ps_sum0: fC only fills the unused second slot (the SDK leaves it undefined)
            U.update((32 + a, 32 + b))
            D.add(32 + d)
        elif xo5 in (11, 14, 15, 23, 28, 29, 30, 31):
            U.update((32 + a, 32 + b, 32 + c))
            D.add(32 + d)
        elif xo5 in (24, 26):
            U.add(32 + b)
            D.add(32 + d)
    return U, D


PARAM_REGS = set(range(3, 11)) | set(range(33, 41))


def callee_of(e, rel, pc, w, fs, fe):
    """Name of the function a b/bl at pc goes to (None for a branch inside the function)."""
    li = w & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    r = rel.get(pc)
    if r and r[0] == R_PPC_REL24:
        s = e.syms[r[1]]
        if s.shndx == e.text:
            t = s.value + r[2]
            if fs <= t < fe and not (w & 1):
                return None
            f = e.func_at(t)
            return f.name if f else s.name
        return s.name
    t = pc + li
    if fs <= t < fe and not (w & 1):
        return None
    f = e.func_at(t)
    return f.name if f else None


def param_reads(e, f, amap):
    """Parameter registers (3..10 GPRs, 33..40 FPRs) f reads before writing them, by a straight scan in address
    order (a call reads the callee's own parameters, by amap). An unused parameter is not read."""
    data = e.sec_bytes(e.text)
    rel = e.relocs.get(e.text, {})
    written, reads = set(), set()
    fs, fe = f.value, f.value + f.size
    for pc in range(fs, fe, 4):
        w = struct.unpack(">I", data[pc:pc + 4])[0]
        if w >> 26 == 18:
            nm = callee_of(e, rel, pc, w, fs, fe)
            if nm is None or nm.startswith(("_savegpr", "_restgpr", "_savefpr", "_restfpr")):
                continue
            regs = amap.get(nm, ())
            if is_varargs(regs):
                regs = ()  # a varargs callee (va_start saves every register): it reads what its call sites set
            for r in regs:
                if r not in written:
                    reads.add(r)
            if w & 1:
                written.update(range(0, 14))
                written.update(range(32, 46))
            continue
        U, D = uses_defs(w)
        for r in U:
            if r in PARAM_REGS and r not in written:
                reads.add(r)
        written |= D
    return tuple(sorted(reads))


def is_varargs(regs):
    return len(regs) == 16


def arity_map(objs, base=None):
    """Callee name -> parameter registers it reads, over the functions of the given (original) objects, to a
    fixpoint."""
    funcs = [(e, f) for e in objs for f in e.funcs]
    amap = dict(base or {})
    for _ in range(8):
        changed = False
        for e, f in funcs:
            a = set(param_reads(e, f, amap))
            old = set(amap.get(f.name, ()))
            if f.name not in amap or not a <= old:
                amap[f.name] = tuple(sorted(a | old))
                changed = True
        if not changed:
            break
    return amap


_GLOBAL_AMAP = {}
ARITY_VERSION = 6


def global_arity(build):
    """Parameter registers of every function of the original main.dol objects (cached in the build dir)."""
    if build in _GLOBAL_AMAP:
        return _GLOBAL_AMAP[build]
    paths = []
    for dp, dn, fn in os.walk(os.path.join(build, "obj")):
        for x in fn:
            if x.endswith(".o"):
                paths.append(os.path.join(dp, x))
    stamp = max((os.path.getmtime(p) for p in paths), default=0)
    cache = os.path.join(build, "behav_arity.json")
    if os.path.exists(cache):
        try:
            j = json.load(open(cache))
            if j.get("stamp") == stamp and j.get("n") == len(paths) and j.get("v") == ARITY_VERSION:
                _GLOBAL_AMAP[build] = {k: tuple(v) for k, v in j["map"].items()}
                return _GLOBAL_AMAP[build]
        except (ValueError, KeyError):
            pass
    amap = arity_map([Elf(p) for p in paths])
    json.dump({"stamp": stamp, "n": len(paths), "v": ARITY_VERSION, "map": amap}, open(cache, "w"))
    _GLOBAL_AMAP[build] = amap
    return amap
# ----------------------------------------------------------------------------- comparison

def x_relaxed(key):
    """Key without the known part of an indexed offset (compares a walked pointer against an index)."""
    b, off = key
    if is_x(off):
        return (b, "x")
    return key


def word_copy(d, wd, fl, other):
    """A narrow or float stack store that the other function makes as part of a word copy: a float constant the
    other side copies from the pool as its bit pattern (a struct template moved by words), a byte of a field
    whose word the other side copies (a colour's four bytes moved by one lwz/stw)."""
    if not other.stkw:
        return False
    if fl and wd == 4 and d[0] == "F":
        bits = s32(struct.unpack(">I", struct.pack(">f", d[1]))[0])
        return ("C", bits) in other.stkw
    if fl and wd == 4 and d[0] == "L" and d[3] == "f4":
        return ("L", d[1], d[2], "4") in other.stkw  # a float field copied by a word (a Vec moved by lwz/stw)
    if not fl and wd in (1, 2) and d[0] == "L" and d[3] == str(wd) and d[2] is not None:
        for j in range(4 - wd + 1):
            if ("L", d[1], add_off(d[2], -j), "4") in other.stkw:
                return True
    return False


def compare(T, C, amap=None):
    out = []
    # ---- field accesses, loads and stores apart
    def kinds(F, k):
        return {x[0] for x in F.acc[k]}

    tb = collections.defaultdict(set)
    cb = collections.defaultdict(set)
    for k in T.acc:
        tb[k[0]].add(k[1])
    for k in C.acc:
        cb[k[0]].add(k[1])
    tk, ck = set(T.acc), set(C.acc)
    only = {}
    for kind in ("L", "S"):
        ts = {k for k in tk if kind in kinds(T, k)}
        cs = {k for k in ck if kind in kinds(C, k)}
        td = {k for k in getattr(T, "dead", Fn()).acc if kind in kinds(T.dead, k)}
        cd = {k for k in getattr(C, "dead", Fn()).acc if kind in kinds(C.dead, k)}
        only[("orig", kind)] = ts - cs - cd
        only[("ours", kind)] = cs - ts - td
    # bases with an exact-offset load (store) on one side only, on both sides: a displacement moved
    moved = collections.defaultdict(set)
    xmoved = collections.defaultdict(set)
    xcommon = collections.Counter(k[0] for k in tk & ck if is_x(k[1]) and k[1][1] is not None)

    def covered(F, b, off, kind):
        """An exact offset that the other side reaches with a wider load/store (bytes copied as one word)."""
        for k2, acc in F.acc.items():
            if k2[0] != b or k2[1] is None or is_x(k2[1]):
                continue
            for knd, wd in acc:
                if knd == kind and wd != "q" and k2[1] <= off < k2[1] + wd and k2[1] != off:
                    return True
        return False

    def xpair(b, kind):
        """Indexed fields that moved pair up one to one at a small distance (the same fields read elsewhere in the
        element); a big or uneven difference is the walk's start split differently between pointer and index."""
        a = sorted(k[1][1] for k in only[("orig", kind)] if k[0] == b and is_x(k[1]) and k[1][1] is not None)
        c = sorted(k[1][1] for k in only[("ours", kind)] if k[0] == b and is_x(k[1]) and k[1][1] is not None)
        return len(a) == len(c) and all(abs(x - y) < 0x400 for x, y in zip(a, c))
    for (side, kind), ks in only.items():
        for b, off in ks:
            if off is not None and not is_x(off):
                moved[(b, kind)].add(side)
            elif off is not None and off[1] is not None:
                xmoved[(b, kind)].add(side)
    def unrolled(mine, other, k, kind):
        """An indexed access that continues a run of the same width and constants which the other side also has,
        only shorter: the same loop unrolled by another factor (ours 8 stores per trip, the original 4)."""
        b, off = k
        if not is_x(off) or off[1] is None:
            return False
        wds = {wd for knd, wd in mine.acc[k] if knd == kind and wd != "q"}
        if len(wds) != 1:
            return False
        wd = next(iter(wds))
        cst = mine.cst.get(k, set())
        cur = off[1]
        for _ in range(64):
            cur -= wd
            k2 = (b, ("x", cur))
            if k2 not in mine.acc or (kind, wd) not in mine.acc[k2] or mine.cst.get(k2, set()) != cst:
                return False
            if k2 in other.acc and (kind, wd) in other.acc[k2]:
                return other.cst.get(k2, set()) == cst
        return False

    for (side, kind), ks in sorted(only.items()):
        mine, other = (T, C) if side == "orig" else (C, T)
        other_bases = cb if side == "orig" else tb
        for k in sorted(ks, key=lambda k: (str(k[0]), str(k[1]))):
            b, off = k
            if unrolled(mine, other, k, kind):
                continue
            what = "%s only %s %s%s (%s)" % (side, "loads" if kind == "L" else "stores", fmt_desc(b), fmt_off(off),
                                            "/".join(sorted("%s%s" % x for x in mine.acc[k])))
            if off is None or is_x(off):
                # an indexed access: hard only when the other side never accesses that base that way at all
                # (another base read in a loop: the scratch instead of the work area)
                rb = relax(b)
                seen = any(kind in kinds(other, k2) for k2 in other.acc if relax(k2[0]) == rb)
                # a field of an indexed element moved: both sides have indexed accesses of this kind on the base
                # that the other lacks, and other indexed accesses on the base agree (the walk itself is the same)
                anchored = off is not None and off[1] is not None and xmoved.get((b, kind)) == {"orig", "ours"} \
                    and xcommon.get(b, 0) >= 1 and xpair(b, kind)
                # (when the other side has accesses of this kind it could not place, it may be one of those)
                sev = "H" if (not seen and b[0] != "deep" and not other.unk_kind[kind]) or anchored else "s"
                out.append((sev, "ACC", what + ("; the other side never %s that base" % (
                    "loads from" if kind == "L" else "stores to") if not seen else
                    "; an indexed field moved (other indexed fields of the base agree)" if anchored else "")))
            elif covered(other, b, off, kind):
                out.append(("s", "ACC", what + "; inside a wider access of the other side (a struct copy)"))
            elif any(is_x(o) or o is None for o in other_bases.get(b, ())):
                out.append(("s", "ACC", what + "; the other side indexes that base"))
            elif k in other.acc and len(moved[(b, kind)]) < 2:
                # the other side touches the field the other way: a store forwarded to a later load, a dead store
                out.append(("s", "ACC", what + "; the other side %s it" % ("stores" if kind == "L" else "loads")))
            else:
                out.append(("H", "ACC", what))
    # ---- constant stores and stored values
    for k in sorted(set(T.cst) | set(C.cst) | (set(T.val) & set(C.val)), key=lambda k: (str(k[0]), str(k[1]))):
        if k not in tk or k not in ck:
            continue
        tc, cc = T.cst.get(k, set()), C.cst.get(k, set())
        tv, cv = T.val.get(k, set()), C.val.get(k, set())
        ex = is_x(k[1]) or k[1] is None
        if tc != cc:
            mt, mc = tc - cc, cc - tc
            # a constant on one side, the other side stores only values it computes (unknown): soft
            sev = "H"
            if (not mc and not cv and C.unk.get(k)) or (not mt and not tv and T.unk.get(k)):
                sev = "s"
            if ex and (not tc or not cc or (tc & cc) or tv or cv or T.unk.get(k) or C.unk.get(k)):
                sev = "s"  # an indexed field: hard only for two disjoint sets of constants and nothing else
            # different-width copies of the same constant (stb 0 vs stw 0 into a padded field) are noise
            if {d for _, d in mt} == {d for _, d in mc}:
                sev = "s"
            out.append((sev, "CST", "constant stores at %s%s: orig {%s} ours {%s}" % (
                fmt_desc(k[0]), fmt_off(k[1]), ", ".join(sorted("%s:%d" % (fmt_desc(d), wd) for wd, d in tc)),
                ", ".join(sorted("%s:%d" % (fmt_desc(d), wd) for wd, d in cc)))))
        elif tv != cv and tv and cv and not (tv & cv):
            # one loaded value each, both from exact fields that the other side never loads: the value is read
            # from another field or another base (the scratch instead of the work area)
            sev = "s"
            if len(tv) == 1 and len(cv) == 1:
                a, b = next(iter(tv)), next(iter(cv))
                if a[0] == "L" and b[0] == "L" and not has_x(a) and not has_x(b) and a[2] is not None                         and b[2] is not None and (a[1], a[2]) not in C.acc and (b[1], b[2]) not in T.acc:
                    sev = "H"
            out.append((sev, "VAL", "stored values at %s%s: orig {%s} ours {%s}" % (
                fmt_desc(k[0]), fmt_off(k[1]), ", ".join(sorted(fmt_desc(d) for d in tv)),
                ", ".join(sorted(fmt_desc(d) for d in cv)))))
    # constant on one side, a known non-constant on the other
    for k in sorted(tk & ck, key=lambda k: (str(k[0]), str(k[1]))):
        tc, cc = T.cst.get(k, set()), C.cst.get(k, set())
        tv, cv = T.val.get(k, set()), C.val.get(k, set())
        if is_x(k[1]) or k[1] is None:
            continue
        if cc and not tc and tv:
            out.append(("H", "VAL", "ours stores constant {%s} at %s%s where orig stores {%s}" % (
                ", ".join(fmt_desc(d) for _, d in cc), fmt_desc(k[0]), fmt_off(k[1]), ", ".join(fmt_desc(d) for d in tv))))
        if tc and not cc and cv:
            out.append(("H", "VAL", "orig stores constant {%s} at %s%s where ours stores {%s}" % (
                ", ".join(fmt_desc(d) for _, d in tc), fmt_desc(k[0]), fmt_off(k[1]), ", ".join(fmt_desc(d) for d in cv))))
    # ---- stores into stack locals (narrow and float members), compared as counts of stored values per width
    for wd, fl in sorted({(k[0], k[1]) for k in list(T.stk) + list(C.stk)}):
        tcnt = collections.Counter({k[2]: n for k, n in T.stk.items() if (k[0], k[1]) == (wd, fl)})
        ccnt = collections.Counter({k[2]: n for k, n in C.stk.items() if (k[0], k[1]) == (wd, fl)})
        up_t = {d: n for d, n in (tcnt - ccnt).items() if d is not None and not word_copy(d, wd, fl, C)}
        up_c = {d: n for d, n in (ccnt - tcnt).items() if d is not None and not word_copy(d, wd, fl, T)}
        if not up_t and not up_c:
            continue
        consts = [d for d in list(up_t) + list(up_c) if d[0] in ("C", "F")]
        same_total = sum(tcnt.values()) == sum(ccnt.values())
        sev = "s"
        if consts and up_t and up_c and same_total and not any(has_x(d) for d in list(up_t) + list(up_c)):
            sev = "H"  # the same number of stores, some of them take another value: a substituted value
        elif any(d[0] in ("C", "F") and d not in (ccnt if d in up_t else tcnt)
                 and not (ccnt if d in up_t else tcnt)[None] for d in consts):
            # a constant the other side never stores there (and it has no store of an unknown value it could be)
            sev = "H" if same_total else "s"
        out.append((sev, "STK", "stack stores (%s%d): orig has more {%s}, ours has more {%s}" % (
            "f" if fl else "", wd, ", ".join("%s x%d" % (fmt_desc(d), n) for d, n in sorted(up_t.items(), key=str)),
            ", ".join("%s x%d" % (fmt_desc(d), n) for d, n in sorted(up_c.items(), key=str)))))
    # ---- stack locals at the same frame offset (only when both frames have one size: the layouts then agree)
    lay = len(T.slay & C.slay) / max(1, len(T.slay | C.slay))
    if T.frame and T.frame == C.frame and lay >= 0.85:
        for off in sorted(set(T.sst) & set(C.sst)):
            tc = {x for x in T.sst[off] if x[1] is not None and x[1] != "v"}
            cc = {x for x in C.sst[off] if x[1] is not None and x[1] != "v"}
            if not tc or not cc or tc == cc or {w for w, _ in T.sst[off]} != {w for w, _ in C.sst[off]}:
                continue
            clean = len(tc) == len(T.sst[off]) and len(cc) == len(C.sst[off])
            # a constant the other function never materialises at all (a register-held or permuted local is noise)
            foreign = any(d not in C.vals for _, d in tc) or any(d not in T.vals for _, d in cc)
            sev = "H" if clean and foreign and not ({d for _, d in tc} & {d for _, d in cc}) else "s"
            # per width: a word stored over a colour that the byte stores then partly overwrite (a GXColor template
            # word plus a byte store of the shade): the word constants alone disjoint and foreign
            for wd in {w for w, _ in tc} & {w for w, _ in cc}:
                a = {d for w, d in tc if w == wd}
                b = {d for w, d in cc if w == wd}
                if clean and not (a & b) and (any(d not in C.vals for d in a) and any(d not in T.vals for d in b)):
                    sev = "H"
            out.append((sev, "STK", "constant stores at sp+%#x (same frame layout): orig {%s} ours {%s}" % (
                off, ", ".join(sorted("%s:%d" % (fmt_desc(d), wd) for wd, d in tc)),
                ", ".join(sorted("%s:%d" % (fmt_desc(d), wd) for wd, d in cc)))))
    # ---- integers read from the pool (struct and colour templates copied by words): a value on one side only
    # that the other side never materialises at all (as an immediate or a pool word of any width)
    tp_, cp_ = set(T.pool), set(C.pool)
    if tp_ != cp_:
        def mats(F, p):
            # every constant the function has: pool integers, immediates, and floats as their bit patterns (a
            # float template copied by words on one side, stored by stfs on the other)
            out = {v for _, v in p} | {d[1] for d in F.vals if d[0] == "C"}
            out |= {s32(struct.unpack(">I", struct.pack(">f", d[1]))[0]) for d in F.vals if d[0] == "F"
                    and abs(d[1]) < 3.4e38}
            return out
        ta, ca = mats(T, tp_), mats(C, cp_)
        mt = sorted(v for w, v in tp_ - cp_ if v not in ca)
        mc = sorted(v for w, v in cp_ - tp_ if v not in ta)
        if mt or mc:
            out.append(("H" if mt and mc else "s", "POOL", "integers read from the pool: orig only {%s}, ours only {%s}"
                        % (", ".join("%#x" % (v & 0xFFFFFFFF) for v in mt), ", ".join("%#x" % (v & 0xFFFFFFFF) for v in mc))))
    # ---- call arguments
    tcalls = collections.defaultdict(list)
    ccalls = collections.defaultdict(list)
    for c in T.calls:
        tcalls[c[0]].append(c)
    for c in C.calls:
        ccalls[c[0]].append(c)
    for callee in sorted(set(tcalls) & set(ccalls)):
        a, b = tcalls[callee], ccalls[callee]
        if callee.startswith("<indirect"):
            continue
        ar = amap.get(callee) if amap is not None else None
        if ar is not None and not is_varargs(ar):
            regs = list(ar)
            known = True
        else:
            # varargs callee: the registers the call sites set; unknown callee: the same, soft only
            known = ar is not None
            regs = sorted({r for c in a + b for r in c[3]})
        if not regs:
            continue

        def val(c, r):
            return c[1][r - 3] if r < 32 else c[2][r - 33]

        def agree(x, y):
            return sum(1 for r in regs if val(x, r) == val(y, r))

        pairs = list(zip(a, b)) if len(a) == len(b) else []
        if len(a) != len(b) or any(agree(x, y) < len(regs) for x, y in pairs):
            # calls of one callee may be reordered, inlined or duplicated: pair greedily by agreement
            rest = list(b)
            pairs = []
            for x in a:
                if not rest:
                    break
                bi = max(range(len(rest)), key=lambda j: agree(x, rest[j]))
                pairs.append((x, rest.pop(bi)))
        sev_base = "H" if known and len(a) == len(b) else "s"
        for n, (x, y) in enumerate(pairs):
            diffs = []
            lim = fmt_limit(x, y) if not (ar is not None and not is_varargs(ar)) else None
            for reg in regs:
                isf = reg >= 32
                if lim is not None and not isf and reg > lim:
                    continue  # past the arguments a printf format reads: a register left over from other code
                dx, dy = val(x, reg), val(y, reg)
                if dx is None or dy is None or dx == dy or fresh_only(x, y, reg):
                    continue
                if isf and dx[0] == "F" and dy[0] == "F" and abs(dx[1] - dy[1]) <= 1e-6 * max(1.0, abs(dx[1])):
                    continue
                sev = sev_base
                if (has_x(dx) or has_x(dy) or "S" in (dx[0], dy[0])) and not other_param(dx, dy):
                    sev = "s"
                diffs.append((sev, "%s%d: orig %s, ours %s" % ("f" if isf else "r", reg - 32 if isf else reg,
                                                                fmt_desc(dx), fmt_desc(dy))))
            if diffs:
                sev = "H" if any(d[0] == "H" for d in diffs) else "s"
                out.append((sev, "ARG", "call %d of %s: %s" % (n + 1, callee, "; ".join(d[1] for d in diffs))))
    # indirect call targets
    ti = collections.Counter(c[0] for c in T.calls if c[0].startswith("<indirect") and "?" not in c[0])
    ci = collections.Counter(c[0] for c in C.calls if c[0].startswith("<indirect") and "?" not in c[0])
    for k in sorted(set(ti) ^ set(ci)):
        out.append(("s", "ARG", "indirect call target only in %s: %s" % ("orig" if k in ti else "ours", k)))
    return out


def fmt_text(d):
    """The text of a string argument description (a .data string or a read-only one), else None."""
    if d is None:
        return None
    if d[0] == "STR":
        return d[1]
    if d[0] == "RO" and isinstance(d[1], str) and d[1][:1] in ("'", '"'):
        try:
            return ast.literal_eval(d[1])
        except (ValueError, SyntaxError):
            return None
    return None


def fmt_limit(x, y):
    """Last GPR a varargs call reads when its last string argument is a printf format the two calls share
    (r3..r10 hold the fixed arguments, then the integers the format converts), else None."""
    for r in range(10, 2, -1):
        tx, ty = fmt_text(x[1][r - 3]), fmt_text(y[1][r - 3])
        if tx is None and ty is None:
            continue
        if tx != ty:
            return None
        k = printf_gprs(tx)
        return None if k is None else r + k
    return None


def params_of(d, acc):
    """The parameters a descriptor is built on."""
    if isinstance(d, tuple):
        if len(d) == 2 and d[0] in ("P", "FP") and isinstance(d[1], int):
            acc.add(d)
        else:
            for z in d:
                params_of(z, acc)
    return acc


def swap_params(d, m):
    if isinstance(d, tuple):
        if len(d) == 2 and d[0] in ("P", "FP") and isinstance(d[1], int):
            return m.get(d, d)
        return tuple(swap_params(z, m) for z in d)
    return d


def other_param(dx, dy):
    """The same access path on another parameter (the scratch's field instead of the work area's at the same,
    even indexed, offset): a behaviour difference however the loop is compiled."""
    px, py = params_of(dx, set()), params_of(dy, set())
    if len(px) != 1 or len(py) != 1 or px == py:
        return False
    return swap_params(dx, {next(iter(px)): next(iter(py))}) == dy


def has_x(d):
    """A descriptor that involves an indexed or joined offset (a loop variable): codegen-dependent."""
    if d is None or not isinstance(d, tuple):
        return False
    for z in d:
        if isinstance(z, tuple):
            if z and z[0] == "x" or has_x(z):
                return True
    return False


def gen_of(a, b):
    """b is a with some plain offsets K turned into indexed ones ("x", K) (and nothing else changed)."""
    if a == b:
        return False
    def walk(p, q):
        if isinstance(q, tuple) and len(q) == 2 and q[0] == "x":
            return p == q or (isinstance(p, int) and q[1] == p)
        if isinstance(p, tuple) and isinstance(q, tuple):
            return len(p) == len(q) and all(walk(u, v) for u, v in zip(p, q))
        return p == q
    return walk(a, b)


def relax(d):
    """A descriptor with the known parts of its indexed offsets dropped (they depend on where a loop's pointer or
    index entered the dataflow, which differs with register allocation)."""
    if isinstance(d, tuple):
        if len(d) == 2 and d[0] == "x":
            return ("x", None)
        return tuple(relax(z) for z in d)
    return d


def fresh_only(x, y, reg):
    """Neither call site sets the register itself (both pass on a leftover): differences are not arguments."""
    return reg not in x[3] and reg not in y[3]


# ----------------------------------------------------------------------------- driver

def unit_paths(build, nm):
    modm = re.fullmatch(r"([bz]\d{3})/(effect/[bz]\d{3})", nm)
    if modm:
        return (os.path.join(build, modm.group(1), "obj", modm.group(2) + ".o"),
                os.path.join(build, "src", modm.group(2) + ".o"), True)
    rel = nm[len("main/"):]
    return os.path.join(build, "obj", rel + ".o"), os.path.join(build, "src", rel + ".o"), False


def find_cf(T, C, name):
    tf, cf = T.func_by_name.get(name), C.func_by_name.get(name)
    if tf is not None and cf is None:
        cand = [x for x in C.funcs if x.size == tf.size and x.name not in T.func_by_name]
        cf = cand[0] if len(cand) == 1 else next((x for x in cand if x.value == tf.value), None)
    return tf, cf


def use_section(e, shndx):
    """Make the code section shndx the object's 'text' (linked effect modules keep their entry points and inits in
    .init): function lists, lookups and switch-table caches follow it."""
    if e.text == shndx:
        return
    e.text = shndx
    e.funcs = sorted((s for s in e.syms if s.type == eq.STT_FUNC and s.shndx == shndx and s.size > 0),
                     key=lambda s: s.value)
    e.func_by_name = {}
    for f in e.funcs:
        e.func_by_name.setdefault(f.name, f)
    e._fstarts = [f.value for f in e.funcs]
    e._dptrs = None


def code_section_of(e, name):
    s = next((x for x in e.syms if x.name == name and x.type == eq.STT_FUNC and x.size > 0
              and 0 < x.shndx < 0xFF00 and e.secs[x.shndx]["flags"] & 4), None)
    return s.shndx if s is not None else None


def check_pair(tp, cp, names, build="build/GYFEA4"):
    T, C = Elf(tp), Elf(cp)
    t0, c0 = T.text, C.text
    amap = global_arity(build)
    if "/effect/" in tp.replace("\\", "/"):
        amap = arity_map([T], amap)  # module-local functions
    res = {}
    for name in names:
        use_section(T, t0)
        use_section(C, c0)
        for X in (T, C):
            if name not in X.func_by_name:
                sh = code_section_of(X, name)
                if sh is not None:
                    use_section(X, sh)
        tf, cf = find_cf(T, C, name)
        if tf is None or cf is None:
            res[name] = None
            continue
        at, ac = Analyzer(T, C, T), Analyzer(C, T, T)
        A, B = at.analyze(tf), ac.analyze(cf)
        res[name] = (compare(A, B, amap), A, B)
    return res


def dump(F, side):
    print("  --- %s: %d accesses, %d with unknown base, %d calls" % (side, len(F.acc), F.nunk, len(F.calls)))
    for k in sorted(F.acc, key=lambda k: (str(k[0]), str(k[1]))):
        extra = ""
        if k in F.cst:
            extra += "  const " + ", ".join(sorted("%s:%d" % (fmt_desc(d), w) for w, d in F.cst[k]))
        if k in F.val:
            extra += "  val " + ", ".join(sorted(fmt_desc(d) for d in F.val[k]))
        print("    %-50s %s%s" % (fmt_desc(k[0]) + fmt_off(k[1]), "/".join(sorted("%s%s" % x for x in F.acc[k])), extra))
    for c in F.calls:
        print("    call %s(%s | %s) fresh %s" % (c[0], ", ".join(fmt_desc(d) for d in c[1][:4]),
                                               ", ".join(fmt_desc(d) for d in c[2][:3]),
                                               ",".join(("r%d" % r) if r < 32 else ("f%d" % (r - 32)) for r in sorted(c[3]))))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default="build/GYFEA4")
    ap.add_argument("--unit")
    ap.add_argument("--function")
    ap.add_argument("--matched", action="store_true", help="include 100%% functions (counted, their hits hidden)")
    ap.add_argument("--exact-hits", action="store_true",
                    help="with --matched: show the hits of 100%% functions too (calibrating the tool: an exact "
                         "function cannot differ in behaviour, so any hit there is the tool's own noise)")
    ap.add_argument("--no-modules", action="store_true")
    ap.add_argument("--only-modules", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true", help="also soft hits")
    ap.add_argument("--dump", action="store_true", help="print both sides' keys (use with --function)")
    ap.add_argument("--tsv")
    ap.add_argument("--no-detail", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--keep", action="store_true", help="selftest: keep the temporary objects")
    args = ap.parse_args()
    if args.selftest:
        sys.exit(selftest(args))
    rep = json.load(open(os.path.join(args.build, "report.json")))
    unit_re = re.compile(args.unit) if args.unit else None
    fn_re = re.compile(args.function) if args.function else None
    tot = collections.Counter()
    rows = []
    tsv = open(args.tsv, "w", newline="") if args.tsv else None
    for u in rep["units"]:
        nm = u["name"]
        tp, cp, ismod = unit_paths(args.build, nm)
        if ismod and args.no_modules or not ismod and args.only_modules:
            continue
        if unit_re and not unit_re.search(nm):
            continue
        funcs = [f for f in u.get("functions", []) if args.matched or f.get("fuzzy_match_percent", 0) < 100]
        if fn_re:
            funcs = [f for f in funcs if fn_re.search(f["name"])]
        if not funcs or not os.path.exists(tp) or not os.path.exists(cp):
            continue
        res = check_pair(tp, cp, [f["name"] for f in funcs])
        cnt = collections.Counter()
        for f in funcs:
            r = res.get(f["name"])
            if r is None:
                cnt["MISSING"] += 1
                continue
            diffs, A, B = r
            if f.get("fuzzy_match_percent", 0) >= 100 and not args.exact_hits:
                # an exact function: what remains are names the tool cannot pair (local .sbss/.sdata statics that
                # dtk names lbl_<address> in the original and the linker places in another order than our object)
                diffs = []
            hard = [d for d in diffs if d[0] == "H"]
            soft = [d for d in diffs if d[0] == "s"]
            st = "HIT" if hard else ("SOFT" if soft else "OK")
            cnt[st] += 1
            if tsv:
                tsv.write("\t".join((nm, f["name"], "%.2f" % f.get("fuzzy_match_percent", 0), st,
                                     " | ".join("%s %s" % (d[1], d[2]) for d in hard))) + "\n")
            if (hard or (args.verbose and soft) or args.dump) and not args.no_detail:
                print("%s %s [%.2f%%]: %s" % (nm, f["name"], f.get("fuzzy_match_percent", 0), st))
                for d in hard + (soft if args.verbose else []):
                    print("    %s %s %s" % d)
                if args.dump:
                    dump(A, "orig")
                    dump(B, "ours")
        rows.append((nm, cnt))
        tot.update(cnt)
    if tsv:
        tsv.close()
    print()
    print("%-34s %6s %6s %6s %8s" % ("unit", "OK", "SOFT", "HIT", "MISSING"))
    for nm, c in rows:
        if c["HIT"] or args.verbose:
            print("%-34s %6d %6d %6d %8d" % (nm, c["OK"], c["SOFT"], c["HIT"], c["MISSING"]))
    print("%-34s %6d %6d %6d %8d" % ("TOTAL", tot["OK"], tot["SOFT"], tot["HIT"], tot["MISSING"]))


# ----------------------------------------------------------------------------- selftest

# Historical behaviour bugs that equiv_check missed. Each fixture re-introduces the bug into today's source with a
# text replacement (the old text, taken from the commit before the fix), compiles that unit with its own command
# line from build.ninja into a temporary object and expects a new hard hit of the given category in the function.
# file: the file the replacement applies to (the unit source or an included .inc).
FIXTURES = [
    dict(name="region A radar line offsets read radar_sprite[2] (fixed in 25698d4e)",
         unit="main/game/unit_800060C8", file="src/game/unit_800060C8.c", function="map_radar_update", cat=("ACC",),
         repl=[("hp = g->radar_sprite[1].s.w / 2.0f", "hp = g->radar_sprite[2].s.w / 2.0f"),
               ("g->radar_line_pts[0].y = g->radar_sprite[1].s.h", "g->radar_line_pts[0].y = g->radar_sprite[2].s.h"),
               ("g->radar_line_pts[1].x = g->radar_sprite[1].s.w", "g->radar_line_pts[1].x = g->radar_sprite[2].s.w"),
               ("g->radar_line_pts[1].y = g->radar_sprite[1].s.h", "g->radar_line_pts[1].y = g->radar_sprite[2].s.h")]),
    dict(name="volley trail 2 restarts at the scratch's point instead of the work's disc (fixed in 656996b6)",
         unit="b102/effect/b102", file="src/effect/lib/volley/fx_volley_trail_place_r3.inc",
         function="fx_volley_trail_place_r3", cat=("ACC",),
         repl=[("w->org[i][j] = w->disc[i];", "w->org[i][j] = ((Vec*)((u8*)sc + 0x15C))[i];")]),
    dict(name="band2 draw stores 0 where the original stores w->cb[] (fixed in 1e3ef5b1)",
         unit="b008/effect/b008", file="src/effect/lib/ring/fx_band2_draw.inc", function="fx_band2_draw",
         cat=("CST", "VAL", "STK"),
         repl=[("""                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {""", """                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {""")]),
    dict(name="funnel init: first texture id 0x31 instead of 0x12 (fixed in 860dc186)",
         unit="b162/effect/b162", file="src/effect/lib/funnel/fx_fn_init1_p3.inc", function="fx_fn_init1_p3",
         cat=("ARG",), repl=[("asset_get_image(4, 0, 0x12)", "asset_get_image(4, 0, 0x31)")]),
    dict(name="funnel init: wrong stage colours in the per-row loop (fixed in 860dc186)",
         unit="b162/effect/b162", file="src/effect/lib/funnel/fx_fn_init1_p3.inc", function="fx_fn_init1_p3",
         cat=("CST",), repl=[("""        w->c13c[i] = 0x80;
        w->c13e[i] = 0x60;
        w->c140[i] = 0x60;
        w->c142[i] = 0xFF;
        w->c144[i] = 0x30;
        w->c146[i] = 0x10;""", """        w->c13c[i] = 0x70;
        w->c13e[i] = 0x70;
        w->c140[i] = 0x80;
        w->c142[i] = 0;
        w->c144[i] = 0x40;
        w->c146[i] = 0xFF;""")]),
    dict(name="blur step passes a literal 0 instead of the model slot battle_mon_model_slot leaves in r3 (fixed in b9524d96)",
         unit="b014/effect/b014", file="src/effect/lib/prim/fx_blur_step.inc", function="fx_blur_step",
         cat=("ARG",), repl=[("if (model_capture_simple(battle_mon_model_slot(side, mon), 0) != NULL) {",
                              "battle_mon_model_slot(side, mon);\n        if (model_capture_simple(0, 0) != NULL) {")]),
    dict(name="blur step passes NULL instead of fx_tex_slot_get(3)'s texture (fixed with the PC effect modules)",
         unit="b014/effect/b014", file="src/effect/lib/prim/fx_blur_step.inc", function="fx_blur_step",
         cat=("ARG",), repl=[("efb_tex_capture(fx_tex_slot_get(3), 0, 1);",
                              "fx_tex_slot_get(3);\n        efb_tex_capture(NULL, 0, 1);")]),
    dict(name="orbit64b draw reads its frame counter at +0x30 instead of +0x40 (fixed in c31b0237)",
         unit="b023/effect/b023", file="src/effect/lib/funnel/fx_orbit64b_draw_r1.inc", function="fx_orbit64b_draw_r1",
         cat=("ACC",), repl=[("u8 pad18[0x28];\n    /* 0x040 */ s32 frame;\n    /* 0x044 */ u8 pad44[0x25C4];",
                              "u8 pad18[0x18];\n    /* 0x030 */ s32 frame;\n    /* 0x034 */ u8 pad34[0x25D4];")]),
    dict(name="wave rings16: float vector v34 read at +0x34 instead of +0x78 (fixed in 5d46cba3)",
         unit="z061/effect/z061", file="src/effect/lib/wave/fx_wave_rings16_r1.inc", function="fx_wave_rings16_r1",
         cat=("ACC",), repl=[("u8 pad28[0x78 - 0x28];\n        Vec v34;\n        u8 pad84[0xCC - 0x84];",
                              "u8 pad28[0x34 - 0x28];\n        Vec v34;\n        u8 pad40[0xCC - 0x40];")]),
    # bugs this tool found on its first run (2026-10-21), fixed in the same commit series
    dict(name="clock swarm restarts at the scratch's +4 instead of the work's +0x138 (b019/z010)",
         unit="b019/effect/b019", file="src/effect/lib/b19/fx_b19_swarm_place.inc", function="fx_b19_swarm_place",
         cat=("VAL", "ACC"), repl=[("            w->org[i] = w->start;\n",
                                    "            w->org[i] = *(Vec*)((u8*)s + 4);\n")]),
    dict(name="rings16x2 origins written to the scratch, the draw reads the work area (b048 b082 b099 b100)",
         unit="b048/effect/b048", file="src/effect/lib/ring/fx_rings16x2_place.inc", function="fx_rings16x2_place",
         cat=("ACC",), repl=[("w->org[i]", "((Vec*)((u8*)s + 0x650))[i]", "all")]),
    dict(name="wave init helix colours left at the template's (b020)",
         unit="b020/effect/b020", file="src/effect/lib/wave/fx_wave_init_b.inc", function="fx_wave_init_b",
         cat=("CST",), repl=[("        w->hela_r[e] = 0x75;\n", "        w->hela_r[e] = 0x60;\n"),
                             ("        w->helb_g[e] = 0x20;\n", "        w->helb_g[e] = 0x40;\n")]),
    dict(name="z171 model shells take the screen copy (mode 2) instead of their texture (mode 8)",
         unit="z171/effect/z171", file="src/effect/lib/orb/fx_model8_draw_r3.inc", function="fx_model8_draw_r3",
         cat=("ARG",), repl=[("fx_quad_texture(&q.q, w->tex, 8, 0, 0,", "fx_quad_texture(&q.q, w->tex, 2, 0, 0,")]),
    # bugs found by the soft-hit triage (lane B2, 2026-10-21)
    dict(name="b137 rite helices: origins read from the scratch's +0x48C instead of the work area's (lane B2)",
         unit="b137/effect/b137", file="src/effect/lib/rite/fx_rite_w_draw_b137.inc", function="fx_rite_w_draw_b137",
         cat=("ARG",), repl=[("    /* 0x008 */ u8 pad8[0x484];\n    /* 0x48C */ Vec org_w[12];",
                              "    /* 0x008 */ u8 pad8[0x484];\n    /* 0x48C */ Vec org_w_[12];"),
                             ("    /* 0x000 */ u8 pad0[0x2F50];\n",
                              "    /* 0x000 */ u8 pad0[0x48C];\n    Vec org_w[12];\n    u8 pad51C[0x2A34];\n"),
                             ("math_world_to_view(&w->org_w[i], host->view", "math_world_to_view(&s->org_w[i], host->view")]),
    dict(name="z175 flakes: colour template grey 0x80808080 where the original's is black at half alpha (lane B2)",
         unit="z175/effect/z175", file="src/effect/lib/rkt/fx_rkt_flakes_step.inc", function="fx_rkt_flakes_step",
         cat=("STK",), repl=[("GXColor black = { 0, 0, 0, 0x80 };", "GXColor black = { 0x80, 0x80, 0x80, 0x80 };")]),
    # indexed accesses: these classes show as soft hits only (a loop's pointer and index split differently would
    # give the same keys), so a new soft hit of a merge is worth reading
    dict(name="chain draw layer 1 reads colours 0 and 1 instead of k and k + 1 (b001 family, lane B2)",
         unit="b001/effect/b001", file="src/effect/lib/ring/fx_chain_draw.inc", function="fx_chain_draw",
         cat=("ACC",), soft=True,
         repl=[("                        cr = w->rgb[0][k];\n                        q.v[0].color.r = cr;",
                "                        cr = w->rgb[0][0];\n                        q.v[0].color.r = cr;"),
               ("                        cg = w->rgb[1][k];\n                        q.v[0].color.g = cg;",
                "                        cg = w->rgb[1][0];\n                        q.v[0].color.g = cg;"),
               ("                        cb = w->rgb[2][k];\n                        q.v[0].color.b = cb;",
                "                        cb = w->rgb[2][0];\n                        q.v[0].color.b = cb;")]),
    dict(name="chain draw r1: points read at the scratch's +0x10 where the place body writes +0x20 (b006 b013, lane B2)",
         unit="b006/effect/b006", file="src/effect/lib/ring/fx_chain_draw_r1.inc", function="fx_chain_draw_r1",
         cat=("ARG",), soft=True,
         repl=[("    /* 0x000 */ u8 pad0[0x20];\n    /* 0x020 */ Vec pts[4][8];",
                "    /* 0x000 */ u8 pad0[0x10];\n    /* 0x020 */ Vec pts[4][8];"),
               ("    /* 0x1A0 */ u8 pad1A0[0x180];", "    /* 0x1A0 */ u8 pad1A0[0x190];")]),
    dict(name="z042 water sheet 2: first column's third vertex takes column j + 1's colour instead of j's (lane B2)",
         unit="z042/effect/z042", file="src/effect/z042.c", function="fn_15_2258", cat=("STK",), soft=True,
         repl=[("""                qs.q.v[2].color.r = r0;
                qs.q.v[2].color.g = g0;
                qs.q.v[2].color.b = b0;""", """                qs.q.v[2].color.r = r1;
                qs.q.v[2].color.g = g1;
                qs.q.v[2].color.b = b1;""")]),
    dict(name="z020 shell: the centre fan's vertex 1 takes the centre alpha ramp[r] instead of ramp[r + 1] (lane B2)",
         unit="z020/effect/z020", file="src/effect/z020.c", function="fn_10_3374", cat=("STK",), soft=True,
         repl=[("""            /* the centre fan: its rim vertices (1 to 3) all take the first ring's alpha */
            q.q.v[0].color.r = w->shell_col[0];
            q.q.v[0].color.g = w->shell_col[1];
            q.q.v[0].color.b = w->shell_col[2];
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = w->shell_col[0];
            q.q.v[1].color.g = w->shell_col[1];
            q.q.v[1].color.b = w->shell_col[2];
            q.q.v[1].color.a = w->ramp[r + 1];""", """            q.q.v[0].color.r = w->shell_col[0];
            q.q.v[0].color.g = w->shell_col[1];
            q.q.v[0].color.b = w->shell_col[2];
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = w->shell_col[0];
            q.q.v[1].color.g = w->shell_col[1];
            q.q.v[1].color.b = w->shell_col[2];
            q.q.v[1].color.a = w->ramp[r];""")]),
    dict(name="battle: battle_run_summon gets (side, 0, mon) where the original passes (side, mon, 0) (fixed in 4fba9461)",
         unit="main/game/effect", file="src/game/effect.c", function="battle_turn_step", cat=("ARG",),
         repl=[("if (battle_run_summon(side, mon, 0) != 0) {", "if (battle_run_summon(side, 0, mon) != 0) {")]),
]


def read_ninja():
    txt = open("build.ninja", encoding="utf-8", errors="replace").read()
    return re.sub(r"\$\n\s*", "", txt)


def ninja_cmd(obj):
    """(rule variables, build variables, source) of an object's build line in build.ninja."""
    txt = read_ninja()
    rules = {}
    for m in re.finditer(r"^rule (\S+)\n((?:  .*\n)+)", txt, re.M):
        rules[m.group(1)] = dict(re.findall(r"^  (\w+) = (.*)$", m.group(2), re.M))
    want = os.path.normpath(obj)
    for m in re.finditer(r"^build ([^:\n]+): (\S+) (\S+)[^\n]*\n((?:  .*\n)*)", txt, re.M):
        if os.path.normpath(m.group(1).replace("$:", ":")) != want:
            continue
        return rules.get(m.group(2), {}), dict(re.findall(r"^  (\w+) = (.*)$", m.group(4), re.M)), m.group(3)
    return None


def compile_variant(obj, src, outdir):
    """Compile src with obj's command line into outdir; returns the object path."""
    r = ninja_cmd(obj)
    if r is None:
        raise RuntimeError("no build line for %s" % obj)
    rule, vars_, _ = r
    env = dict(vars_)
    env["in"] = src
    env["basedir"] = os.path.relpath(outdir)
    env["out"] = os.path.join(outdir, os.path.splitext(os.path.basename(src))[0] + ".o")
    env["basefile"] = os.path.splitext(env["out"])[0]
    cmd = rule["command"]
    for _ in range(4):
        cmd = re.sub(r"\$\{?(\w+)\}?", lambda m: env.get(m.group(1), m.group(0)), cmd)
    cmd = cmd.replace("$$", "$")
    if "dtk.exe extab" in cmd:
        cmd = cmd.split(" && ")[0].replace("cmd /c ", "")
    p = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    if p.returncode != 0 or not os.path.exists(env["out"]):
        raise RuntimeError("compile failed: %s\n%s%s" % (cmd, p.stdout[-3000:], p.stderr[-3000:]))
    return env["out"]


def build_fixture(fx, build, tmp):
    """Compile the unit of a fixture with its replacement applied; returns the object path."""
    tp, cp, _ = unit_paths(build, fx["unit"])
    r = ninja_cmd(cp)
    if r is None:
        raise RuntimeError("no build line for %s" % cp)
    usrc = r[2].replace("\\", "/")
    target = fx["file"]
    text = open(target, encoding="utf-8", errors="surrogateescape").read()
    for r in fx["repl"]:
        a, b = r[0], r[1]
        if a not in text:
            raise RuntimeError("replacement text not found in %s (the source changed; update the fixture): %r"
                               % (target, a[:80]))
        text = text.replace(a, b) if len(r) > 2 and r[2] == "all" else text.replace(a, b, 1)
    if os.path.normpath(target) == os.path.normpath(usrc):
        utext = text
    else:
        mut = os.path.join(tmp, os.path.basename(target))
        open(mut, "w", encoding="utf-8", errors="surrogateescape", newline="").write(text)
        utext = open(usrc, encoding="utf-8", errors="surrogateescape").read()
        rel = target.split("src/", 1)[1] if target.startswith("src/") else target
        n = utext.count('"%s"' % rel)
        if n != 1:
            raise RuntimeError("%s does not include \"%s\" exactly once" % (usrc, rel))
        utext = utext.replace('"%s"' % rel, '"%s"' % os.path.abspath(mut).replace("\\", "/"))
    wrap = os.path.join(os.path.dirname(usrc), "_behav_%s" % os.path.basename(usrc))
    open(wrap, "w", encoding="utf-8", errors="surrogateescape", newline="").write(utext)
    try:
        return compile_variant(cp, wrap, tmp)
    finally:
        os.remove(wrap)


def selftest(args):
    build = args.build
    tmp = os.path.relpath(tempfile.mkdtemp(prefix="behav_", dir=build))  # no spaces on the command line
    fails = 0
    for fx in FIXTURES:
        tp, cp, _ = unit_paths(build, fx["unit"])
        fn = fx["function"]
        try:
            if fx.get("fixed_hit"):
                # a bug still present in today's source (found by this tool, reported for the owner of the unit):
                # the hit must show on the current object
                out = cp
            else:
                out = build_fixture(fx, build, tmp)
        except RuntimeError as ex:
            print("FAIL %s\n      %s" % (fx["name"], ex))
            fails += 1
            continue
        rb = check_pair(tp, out, [fn], build).get(fn)
        ra = None if fx.get("fixed_hit") else check_pair(tp, cp, [fn], build).get(fn)
        if rb is None:
            print("FAIL %s: function %s not found" % (fx["name"], fn))
            fails += 1
            continue
        sevs = ("H", "s") if fx.get("soft") else ("H",)
        base = set(d[2] for d in (ra[0] if ra else []) if d[0] in sevs)
        new = [d for d in rb[0] if d[0] in sevs and d[1] in fx["cat"] and d[2] not in base]
        eqs = equiv_status(tp, out, fn)
        if new:
            print("PASS %s%s\n      %s\n      (equiv_check on that object: %s)" % (
                fx["name"], " (soft: indexed, shown with -v; in the known soft list)" if fx.get("soft") else "", "\n      ".join("%s %s" % (d[1], d[2]) for d in new[:3]), eqs))
        else:
            fails += 1
            print("FAIL %s: no new %s hit; hits: %s" % (fx["name"], "/".join(fx["cat"]),
                                                       "; ".join("%s %s %s" % d for d in rb[0][:8])))
    if not args.keep:
        for x in os.listdir(tmp):
            os.remove(os.path.join(tmp, x))
        os.rmdir(tmp)
    else:
        print("objects kept in", tmp)
    print("selftest: %d of %d fixtures flagged" % (len(FIXTURES) - fails, len(FIXTURES)))
    return 1 if fails else 0


def equiv_status(tp, cp, name):
    T, C = Elf(tp), Elf(cp)
    tf, cf = find_cf(T, C, name)
    if tf is None or cf is None:
        return "?"
    d = eq.compare(eq.Analyzer(T, C, T).analyze(tf), eq.Analyzer(C, T, T).analyze(cf), T, C)
    return "WARN" if any(x[0] == "H" for x in d) else ("NOTE" if any(x[0] == "s" for x in d) else "OK")


if __name__ == "__main__":
    main()
