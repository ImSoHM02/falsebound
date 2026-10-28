#!/usr/bin/env python3
"""Equivalence smoke test for functions that do not match exactly.

objdiff only proves exact matches. This tool compares the original (split object in
build/GYFEA4/obj/) with our compiled object (build/GYFEA4/src/) per function, ignoring register
numbers, stack offsets and instruction order, and reports behaviour-level differences:

  1. ordered list of call targets (bl / tail b / indirect calls), counts per target
  2. referenced globals and data (by name, or by content for pool/anonymous data; no offsets)
  3. constants: immediates, shifts/rotates/masks, float/double values resolved from the pools
  4. rough shape: conditional branches, loops, load/store widths, compare kinds, size

Usage (after `ninja`, from the repo root):
  python tools/equiv_check.py                      # every <100% function of game/, sound/ and effect module units
  python tools/equiv_check.py --unit card_menu # unit filter (regex, matched against the unit name)
  python tools/equiv_check.py --function cmenu_build_text_page  # function filter (regex)
  python tools/equiv_check.py --matched            # include 100% functions too (they must all be OK)
  python tools/equiv_check.py -v                   # also list OK functions, soft notes and info
  python tools/equiv_check.py --strict             # soft notes count as WARN

Statuses: WARN = a hard difference (call set or a call to another target, data referenced, a constant,
float pool value, shift/mask idiom, field offset that the other side cannot explain, store width);
NOTE = only soft differences (call order, occurrence counts, narrowing masks u8/u16, signedness of
shifts and compares, branch/loop counts, switch tables, size); OK = nothing. Rodata content that differs
(data stand-ins) is "info", shown only with -v. MISSING = the function is not in our object yet.
`addi K` + displacement D is treated as equal to displacement K+D, and a plain constant that dtk read
as a pointer into code (a packed colour) is converted back to the constant. --notes lists NOTE
functions, --strict makes soft notes WARN, --tsv FILE writes one row per function.
Python standard library only; reads ELF directly (no objdump needed).
"""
import argparse
import bisect
import collections
import json
import os
import re
import struct
import sys

# ----------------------------------------------------------------------------- ELF reading

R_PPC_ADDR32, R_PPC_ADDR16, R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA = 1, 3, 4, 5, 6
R_PPC_REL24, R_PPC_REL14, R_PPC_EMB_SDA21 = 10, 11, 109

SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8
STT_SECTION, STT_FILE, STT_FUNC = 3, 4, 2


class Sym:
    __slots__ = ("name", "value", "size", "bind", "type", "shndx", "idx")

    def __init__(self, name, value, size, bind, typ, shndx, idx):
        self.name, self.value, self.size = name, value, size
        self.bind, self.type, self.shndx, self.idx = bind, typ, shndx, idx


SAVE_RESTORE_RE = re.compile(r"(_(?:save|rest)[gf]pr_)\d+$")


class Elf:
    def __init__(self, path):
        self.path = path
        d = self.d = open(path, "rb").read()
        shoff = struct.unpack(">I", d[0x20:0x24])[0]
        shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
        secs = []
        for i in range(shnum):
            o = shoff + i * shentsize
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack(">IIIIIIIIII", d[o:o + 40])
            secs.append(dict(name=name, type=typ, flags=flags, off=off, size=size, link=link, info=info, align=align))
        stro = secs[shstrndx]["off"]
        for s in secs:
            e = d.index(b"\0", stro + s["name"])
            s["name"] = d[stro + s["name"]:e].decode()
        self.secs = secs
        self.syms = []
        for s in secs:
            if s["type"] == SHT_SYMTAB:
                so = secs[s["link"]]["off"]
                n = s["size"] // 16
                for i in range(n):
                    nm, val, sz, info, other, shndx = struct.unpack(">IIIBBH", d[s["off"] + i * 16:s["off"] + i * 16 + 16])
                    e = d.index(b"\0", so + nm)
                    self.syms.append(Sym(d[so + nm:e].decode(), val, sz, info >> 4, info & 15, shndx, i))
                break
        self.relocs = collections.defaultdict(dict)  # target section idx -> {offset: (type, symidx, addend)}
        for s in secs:
            if s["type"] == SHT_RELA:
                tgt = s["info"]
                for i in range(s["size"] // 12):
                    off, info, add = struct.unpack(">IIi", d[s["off"] + i * 12:s["off"] + i * 12 + 12])
                    self.relocs[tgt][off] = (info & 0xFF, info >> 8, add)
        self._jt = {}
        self._dptrs = None
        self.names = {s.name for s in self.syms if s.name}
        self.sec_index = {}
        for i, sc in enumerate(secs):
            self.sec_index.setdefault(sc["name"], i)
        self.text = next((i for i, s in enumerate(secs) if s["name"] == ".text"), None)
        # per-section sorted lists of (value, size, sym) for covering lookups
        by = collections.defaultdict(list)
        for s in self.syms:
            if s.shndx and s.shndx < 0xFF00 and s.type not in (STT_SECTION, STT_FILE) and s.name:
                by[s.shndx].append(s)
        self.cover = {}
        for k, lst in by.items():
            lst.sort(key=lambda s: (s.value, -s.size))
            self.cover[k] = (lst, [s.value for s in lst])
        self.funcs = sorted((s for s in self.syms if s.type == STT_FUNC and s.shndx == self.text and s.size > 0),
                            key=lambda s: s.value)
        self.func_by_name = {}
        for f in self.funcs:
            self.func_by_name.setdefault(f.name, f)
        self._fstarts = [f.value for f in self.funcs]

    def sec_bytes(self, idx):
        s = self.secs[idx]
        if s["type"] == SHT_NOBITS:
            return b""
        return self.d[s["off"]:s["off"] + s["size"]]

    def covering(self, shndx, addr):
        """Symbol covering addr in section (size>0), or None."""
        c = self.cover.get(shndx)
        if not c:
            return None
        lst, vals = c
        i = bisect.bisect_right(vals, addr) - 1
        while i >= 0:
            s = lst[i]
            if s.size > 0 and s.value <= addr < s.value + s.size:
                return s
            if s.value + max(s.size, 1) <= addr and addr - s.value > 0x10000:
                break
            i -= 1
            if i < 0 or vals[i] < addr - 0x10000:
                break
        return None

    def data_ptrs_into(self, lo, hi):
        """Addresses in [lo, hi) of .text that data sections point at (switch table targets)."""
        if self._dptrs is None:
            lst = []
            for shndx, rels in self.relocs.items():
                if shndx == self.text:
                    continue
                for off, (t, si, add) in rels.items():
                    if t == R_PPC_ADDR32 and self.syms[si].shndx == self.text:
                        lst.append(self.syms[si].value + add)
            self._dptrs = sorted(set(lst))
        i = bisect.bisect_left(self._dptrs, lo)
        j = bisect.bisect_left(self._dptrs, hi)
        return self._dptrs[i:j]

    def is_jumptable(self, shndx, sym):
        """A data symbol made of pointers into .text (a switch table)."""
        key = (shndx, sym.value, sym.size)
        r = self._jt.get(key)
        if r is None:
            rels = self.relocs.get(shndx, {})
            n = tot = 0
            for off in range(sym.value, sym.value + sym.size, 4):
                tot += 1
                x = rels.get(off)
                if x and x[0] == R_PPC_ADDR32 and self.syms[x[1]].shndx == self.text:
                    n += 1
            r = tot > 0 and n == tot
            self._jt[key] = r
        return r

    def preceding(self, shndx, addr):
        """Nearest sized, named data symbol starting at or before addr (for accesses past a declared size)."""
        c = self.cover.get(shndx)
        if not c:
            return None
        lst, vals = c
        i = bisect.bisect_right(vals, addr) - 1
        while i >= 0:
            if lst[i].size > 0:
                return lst[i]
            i -= 1
        return None

    def func_at(self, addr):
        i = bisect.bisect_right(self._fstarts, addr) - 1
        if i >= 0:
            f = self.funcs[i]
            if f.value <= addr < f.value + f.size:
                return f
        return None

    def is_code(self, shndx):
        """A code section: the current 'text', or another one (a linked effect module's .init holds its
        entry points; the function under check may sit in either, its callees in the other)."""
        return 0 < shndx < 0xFF00 and bool(self.secs[shndx]["flags"] & 4)

    def code_func_at(self, shndx, addr):
        """The function at addr of code section shndx."""
        if shndx == self.text:
            return self.func_at(addr)
        s = self.covering(shndx, addr)
        return s if s is not None and s.type == STT_FUNC else None


# ----------------------------------------------------------------------------- feature extraction

ANON_RE = re.compile(r"^(@\d+|@etb_.*|@eti_.*|\.\.\..*|.*\$\d+|jumptable_.*|gap_.*)$")
TAB = chr(9)
FN_NAME_RE = re.compile(r"^(?:fn|lbl)_([0-9A-Fa-f]{8})$")
STACK_REGS = (1,)
MAGIC_CONV = {0x4330000080000000, 0x4330000000000000}

# op31 extended opcode tables
X_LOAD = {23: ("lwz", 4), 55: ("lwz", 4), 87: ("lbz", 1), 119: ("lbz", 1), 279: ("lhz", 2), 311: ("lhz", 2),
          343: ("lha", 2), 375: ("lha", 2), 535: ("lfs", 4), 567: ("lfs", 4), 631: ("lfd", 8), 599: ("lfd", 8),
          534: ("lwbr", 4), 790: ("lhbr", 2), 20: ("lwarx", 4)}
X_STORE = {151: ("stw", 4), 183: ("stw", 4), 215: ("stb", 1), 247: ("stb", 1), 407: ("sth", 2), 439: ("sth", 2),
           663: ("stfs", 4), 695: ("stfs", 4), 727: ("stfd", 8), 759: ("stfd", 8), 662: ("stwbr", 4),
           918: ("sthbr", 2), 983: ("stfiw", 4), 150: ("stwcx", 4)}
X_LOGIC_A = {28, 60, 124, 444, 412, 316, 476, 284, 24, 536, 792, 824, 954, 922, 26, 922}
X_ARITH_D = {266, 10, 138, 234, 202, 40, 8, 136, 232, 200, 104, 235, 75, 11, 491, 459, 339, 19, 83, 371}
X_OPS = {235: "mullw", 75: "mulhw", 11: "mulhwu", 491: "divw", 459: "divwu", 954: "extsb", 922: "extsh", 26: "cntlzw"}

D_LOAD = {32: ("lwz", 4, 0), 33: ("lwz", 4, 1), 34: ("lbz", 1, 0), 35: ("lbz", 1, 1), 40: ("lhz", 2, 0),
          41: ("lhz", 2, 1), 42: ("lha", 2, 0), 43: ("lha", 2, 1), 48: ("lfs", 4, 0), 49: ("lfs", 4, 1),
          50: ("lfd", 8, 0), 51: ("lfd", 8, 1)}
D_STORE = {36: ("stw", 4, 0), 37: ("stw", 4, 1), 38: ("stb", 1, 0), 39: ("stb", 1, 1), 44: ("sth", 2, 0),
           45: ("sth", 2, 1), 52: ("stfs", 4, 0), 53: ("stfs", 4, 1), 54: ("stfd", 8, 0), 55: ("stfd", 8, 1)}
PS_LOAD = {56, 57}
PS_STORE = {60, 61}


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def s32(x):
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


def rot_mask(mb, me):
    if mb <= me:
        return ((0xFFFFFFFF >> mb) & (0xFFFFFFFF << (31 - me))) & 0xFFFFFFFF
    return (((0xFFFFFFFF >> mb) | (0xFFFFFFFF << (31 - me)))) & 0xFFFFFFFF


class Feat:
    def __init__(self):
        self.calls = []
        self.refs = collections.Counter()
        self.consts = collections.Counter()
        self.offsets = collections.Counter()
        self.stores = collections.Counter()
        self.loads = collections.Counter()
        self.ops = collections.Counter()
        self.cmps = collections.Counter()
        self.conds = collections.Counter()
        self.nbr = 0
        self.nloop = 0
        self.size = 0
        self.ninsn = 0
        self.nswitch = 0
        self.const_pcs = []
        self.const_list = []
        self.fconst_list = []


def fmt_const(k):
    t = k[0]
    if t == "i":
        v = k[1]
        return str(v) if -256 < v < 256 else hex(v & 0xFFFFFFFF)
    if t == "fs":
        return "%sf" % repr(struct.unpack(">f", struct.pack(">I", k[1]))[0])
    if t == "fd":
        return "%sd" % repr(struct.unpack(">d", struct.pack(">Q", k[1]))[0])
    if t == "sl":
        return "<<%d" % k[1]
    if t == "sr":
        return ">>%d" % k[1]
    if t == "sra":
        return "sra %d" % k[1]
    if t == "rl":
        return "rlw(%d,%d,%d)" % k[1:]
    if t == "rlmi":
        return "rlwimi(mask bits %d..%d)" % k[1:]
    if t == "rlnm":
        return "rlwnm(%d,%d)" % k[1:]
    if t == "sgn":
        return "%s %d (signed/unsigned shift)" % (k[1], k[2])
    if t == "mask":
        return "narrowing mask after %s (bit %d)" % (k[1], k[2])
    if t == "mulli":
        return "mulli %d" % k[1]
    return str(k)


def fmt_ref(k):
    t = k[0]
    if t == "ext":
        return k[1]
    if t == "str":
        return "str %r" % k[1]
    if t == "fn":
        return "&" + k[1]
    if t == "g":
        return "global " + k[1]
    if t == "anon":
        return "local %s data" % k[1]
    if t == "ro":
        return "rodata[%s]" % k[1]
    if t == "jt":
        return "switch table of %d cases" % (k[1] // 4)
    return str(k)


class Analyzer:
    def __init__(self, elf, other, ref=None):
        self.e = elf
        self.o = other
        self.ref = ref  # the original (target) object, used as the naming authority for data
        self._layout = {}
        self.rodata_cache = {}

    def same_layout(self, secname):
        r = self._layout.get(secname)
        if r is None:
            i, j = self.e.sec_index.get(secname), self.ref.sec_index.get(secname)
            r = i is not None and j is not None and self.e.secs[i]["size"] == self.ref.secs[j]["size"]
            self._layout[secname] = r
        return r

    # -- addresses -> keys
    def writable(self, shndx):
        return bool(self.e.secs[shndx]["flags"] & 1)

    def sym_addr(self, symidx, addend):
        s = self.e.syms[symidx]
        return s, s.shndx, s.value + addend

    def key_for(self, symidx, addend, readonly_data=None):
        e = self.e
        s, shndx, addr = self.sym_addr(symidx, addend)
        if shndx == 0:
            return ("g", s.name)  # same key as a global the other object defines
        if shndx >= 0xFF00:
            return ("abs", addr)
        if e.is_code(shndx):
            f = e.code_func_at(shndx, addr)
            nm = f.name if f else s.name
            return ("fn", nm if nm in self.o.names and not ANON_RE.match(nm) else "<local fn>")
        sec = e.secs[shndx]
        if not (sec["flags"] & 1):
            data = e.sec_bytes(shndx)
            return self.ro_key(data, addr)
        # Writable data: identify it by the original's symbol at that section offset when our symbol
        # starts inside it (same layout), so a source that splits or renames a target symbol still
        # compares equal. Otherwise fall back to names.
        cov = e.covering(shndx, addr) or e.preceding(shndx, addr)
        ref = self.ref
        if cov is not None and e.is_jumptable(shndx, cov):
            return ("jt", cov.size)
        if cov is not None and not ANON_RE.match(cov.name) and cov.name in self.o.names:
            return ("g", cov.name)
        if ref is not None:
            ri = ref.sec_index.get(sec["name"])
            rc = ref.covering(ri, addr) or ref.preceding(ri, addr) if ri is not None else None
            if rc is not None and (cov is None or rc.value <= cov.value < rc.value + max(rc.size, 1)):
                if not ANON_RE.match(rc.name):
                    return ("g", rc.name)
                return ("anon", sec["name"], 0)
        if cov is None:
            return ("anon", sec["name"], 0)
        if not ANON_RE.match(cov.name) and cov.name in self.o.names:
            return ("g", cov.name)
        return ("anon", sec["name"], 0)

    def ro_key(self, data, addr):
        if addr >= len(data):
            return ("ro", "?")
        end = data.find(b"\0", addr, addr + 512)
        if end > addr + 1 and all(32 <= c < 127 or c in (9, 10, 13) for c in data[addr:end]):
            return ("str", data[addr:end].decode("ascii"))
        return ("ro", data[addr:addr + 8].hex())

    # ------------------------------------------------------------------ per-function analysis
    #
    # The function body is split into basic blocks and a forward dataflow over register values
    # (pool/global addresses and integer constants, joined to "unknown" where paths disagree) gives
    # every block its entry state. A last pass then walks the blocks and records the features.
    # Compilers lay blocks out of order, so a plain linear scan loses the pool-anchor register.

    class Ctx:
        __slots__ = ("F", "events", "accessed", "consts", "over", "cur", "sub")

        def __init__(self):
            self.F = Feat()
            self.events = {}      # creation id -> key, for readonly address events
            self.accessed = set()  # event ids that were used as a base of a load/store/derived address
            self.consts = {}      # (pc, n) -> const key
            self.over = {}        # (pc, n) -> folded const key
            self.cur = 0
            self.sub = 0

    def decode_cfg(self, f):
        """Basic block leaders and successor edges of function f. Returns (leaders sorted, succ dict)."""
        e = self.e
        start, end = f.value, f.value + f.size
        data = e.sec_bytes(e.text)
        rel = e.relocs.get(e.text, {})
        leaders = {start}
        succ = {}  # insn pc (terminating a block) -> list of successor pcs
        for pc in range(start, end, 4):
            w = struct.unpack(">I", data[pc:pc + 4])[0]
            op = w >> 26
            nxt = pc + 4
            if op == 16 and not (w & 1):
                tgt = pc + s16(w & 0xFFFC)
                outs = [tgt]
                if (w >> 21 & 0x14) != 0x14:
                    outs.append(nxt)
                succ[pc] = outs
            elif op == 18 and not (w & 1):
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                tgt = pc + li
                r = rel.get(pc)
                if r and r[0] == R_PPC_REL24:
                    s = e.syms[r[1]]
                    tgt = s.value + r[2] if s.shndx == e.text else None
                succ[pc] = [tgt] if tgt is not None and start <= tgt < end else []
            elif op == 19 and not (w & 1):
                xo = (w >> 1) & 0x3FF
                if xo == 16:  # bclr
                    succ[pc] = [nxt] if (w >> 21 & 0x14) != 0x14 else []
                elif xo == 528:  # bcctr: switch jump or tail call
                    succ[pc] = self.switch_targets(e, rel, pc, start, end) or "switch"
            if pc in succ:
                for t in (succ[pc] if succ[pc] != "switch" else ()):
                    if start <= t < end:
                        leaders.add(t)
                if nxt < end:
                    leaders.add(nxt)
        # switch tables: pointers into this function from data sections
        jt = e.data_ptrs_into(start, end)
        for t in jt:
            leaders.add(t)
        return sorted(leaders), succ, jt

    @staticmethod
    def switch_targets(e, rel, pc, start, end):
        """Targets of the jump table that the switch at pc indexes: the table symbol was addressed
        within the few preceding instructions."""
        for q in range(pc - 4, max(start, pc - 64) - 1, -4):
            r = rel.get(q) or rel.get(q + 2)
            if not r or r[0] not in (R_PPC_ADDR16_LO, R_PPC_ADDR16_HA):
                continue
            s = e.syms[r[1]]
            if s.shndx in (0, e.text) or s.shndx >= 0xFF00:
                continue
            cov = e.covering(s.shndx, s.value + r[2])
            if cov is None or not e.is_jumptable(s.shndx, cov):
                continue
            rels = e.relocs.get(s.shndx, {})
            out = []
            for off in range(cov.value, cov.value + cov.size, 4):
                x = rels.get(off)
                if x:
                    t = e.syms[x[1]].value + x[2]
                    if start <= t < end:
                        out.append(t)
            return sorted(set(out))
        return None

    @staticmethod
    def join(a, b):
        if a is None:
            return list(b), True
        out = a
        changed = False
        for i in range(32):
            x, y = a[i], b[i]
            if x == y or x is None:
                continue
            if y is not None and x[0] == y[0] and x[0] == "a" and x[1:3] == y[1:3]:
                if y[3] is not None and (x[3] is None or y[3] < x[3]):
                    out[i] = x[:3] + (y[3],)
                    changed = True
                continue
            if y is not None and x[0] == y[0] and x[0] == "c" and x[1] == y[1]:
                continue
            out[i] = None
            changed = True
        return out, changed

    def analyze(self, f):
        e = self.e
        start, end = f.value, f.value + f.size
        self._fstart, self._fend = start, end
        leaders, succ, jt = self.decode_cfg(f)
        blocks = []
        for i, a in enumerate(leaders):
            b = leaders[i + 1] if i + 1 < len(leaders) else end
            blocks.append((a, b))
        by_start = {a: (a, b) for a, b in blocks}
        # forward dataflow
        ins = {start: [None] * 32}
        work = [start]
        switch_outs = []
        while work:
            a = work.pop()
            b = by_start[a][1]
            st = list(ins[a])
            ctx = self.Ctx()
            self.run(ctx, a, b, st, start)
            last = b - 4
            s = succ.get(last)
            if s == "switch":
                targets = jt
            elif s is None:
                targets = [b] if b < end else []
            else:
                targets = s
            for t in targets:
                if t not in by_start:
                    continue
                cur, ch = self.join(ins.get(t), st)
                ins[t] = cur
                if ch:
                    work.append(t)
        # recording pass
        ctx = self.Ctx()
        F = ctx.F
        F.size = f.size
        for a, b in blocks:
            st = list(ins[a]) if a in ins else [None] * 32
            self.run(ctx, a, b, st, start)
        F.const_list = []
        for k_id, k in sorted(ctx.consts.items()):
            k = ctx.over.get(k_id, k)
            if k in (("i", 0x43300000), ("sr", 31), ("sgn", "sra", 31), ("sgn", "srw", 31)):
                continue
            F.consts[k] += 1
            F.const_list.append((k, k_id[0]))
        for ev_id, key in ctx.events.items():
            if ev_id not in ctx.accessed:
                F.refs[key] += 1
        F.ninsn = (end - start) // 4
        return F

    def add_const(self, ctx, k):
        cid = (ctx.cur, ctx.sub)
        ctx.sub += 1
        ctx.consts[cid] = k
        return cid

    def run(self, ctx, a, b, state, start):
        """Execute the instructions of one basic block over `state`, recording features in ctx."""
        e = self.e
        F = ctx.F
        data = e.sec_bytes(e.text)
        rel = e.relocs.get(e.text, {})
        for pc in range(a, b, 4):
            ctx.cur = pc - start
            ctx.sub = 0
            self.step(ctx, F, state, data, rel, pc, start)

    def step(self, ctx, F, state, data, rel, pc, start):
        e = self.e
        w = struct.unpack(">I", data[pc:pc + 4])[0]
        op = w >> 26
        rd = (w >> 21) & 31
        ra = (w >> 16) & 31
        rb = (w >> 11) & 31
        r = rel.get(pc) or rel.get(pc + 2)
        rt = r[0] if r else None
        add_const = lambda k: self.add_const(ctx, k)

        def clear(x):
            state[x] = None

        if op == 14 or op == 15:  # addi / addis
            imm = s16(w & 0xFFFF)
            if op == 14 and r and rt in (R_PPC_ADDR16_LO, R_PPC_EMB_SDA21, R_PPC_ADDR16):
                self.addr_event(ctx, state, rd, r[1], r[2])
            elif op == 15 and r and rt in (R_PPC_ADDR16_HA, R_PPC_ADDR16_HI, R_PPC_ADDR16):
                state[rd] = ("p", r[1], r[2], None)  # pending high half
            elif ra == 0:
                v = s32(imm if op == 14 else (imm << 16))
                cid = add_const(("i", v)) if v != 0 else None
                state[rd] = ("c", v, cid)
            elif ra == 1:
                clear(rd)
            else:
                st = state[ra]
                add = imm if op == 14 else imm << 16
                if st and st[0] == "a":
                    if st[3] is not None:
                        ctx.accessed.add(st[3])
                    self.addr_event(ctx, state, rd, st[1], st[2] + add)
                elif st and st[0] == "c":
                    v = s32(st[1] + add)
                    if st[2] is not None and st[2] in ctx.consts:
                        ctx.over[st[2]] = ("i", v)
                        cid = st[2]
                    else:
                        cid = add_const(("i", v))
                    state[rd] = ("c", v, cid)
                else:
                    if add != 0 and ra not in (2, 13):
                        add_const(("i", add))
                    clear(rd)
        elif op in (24, 25, 26, 27, 28, 29):  # ori oris xori xoris andi. andis.
            imm = w & 0xFFFF
            rs, dst = rd, ra
            v = imm << 16 if op in (25, 27, 29) else imm
            if w == 0x60000000:
                pass
            elif op == 27 and imm == 0x8000:
                clear(dst)  # int->float conversion idiom
            elif op in (24, 25) and state[rs] and state[rs][0] == "c":
                nv = s32(state[rs][1] | v)
                if state[rs][2] is not None and state[rs][2] in ctx.consts:
                    ctx.over[state[rs][2]] = ("i", nv)
                    cid = state[rs][2]
                else:
                    cid = add_const(("i", nv))
                state[dst] = ("c", nv, cid)
            else:
                add_const(("i", s32(v)))
                clear(dst)
        elif op == 7:  # mulli
            add_const(("mulli", s16(w & 0xFFFF)))
            clear(rd)
        elif op in (8, 12, 13):  # subfic addic addic.
            v = s16(w & 0xFFFF)
            if v != 0:
                add_const(("i", v))
            clear(rd)
        elif op == 10:  # cmpli
            F.cmps["cmplw"] += 1
            v = w & 0xFFFF
            if v:
                add_const(("i", v))
        elif op == 11:  # cmpi
            F.cmps["cmpw"] += 1
            v = s16(w & 0xFFFF)
            if v:
                add_const(("i", v))
        elif op in (20, 21, 23):  # rlwimi rlwinm rlwnm
            sh, mb, me = rb, (w >> 6) & 31, (w >> 1) & 31
            if op == 21:
                if sh == 0 and mb == 0 and me == 31:
                    pass  # plain move
                elif me == 31 - sh and sh:  # left shift, possibly with a narrowing mask (u8/u16 index)
                    add_const(("sl", sh))
                    if mb:
                        add_const(("mask", "<<%d" % sh, mb))
                elif me == 31 and sh and mb >= 32 - sh:
                    add_const(("sr", 32 - sh))  # right shift, possibly with a narrowing mask
                    add_const(("sgn", "srw", 32 - sh))  # logical (unsigned) right shift
                    if mb > 32 - sh:
                        add_const(("mask", ">>%d" % (32 - sh), mb))
                elif sh == 0:
                    add_const(("i", s32(rot_mask(mb, me))))
                else:
                    add_const(("rl", sh, mb, me))
            elif op == 20:
                add_const(("rlmi", mb, me))  # bit insert; the source rotate varies with codegen
            else:
                add_const(("rlnm", mb, me))
            clear(ra)
        elif op in D_LOAD or op in D_STORE or op in PS_LOAD or op in PS_STORE or op in (46, 47):
            self.mem_d(ctx, F, state, op, w, rd, ra, r, rt)
        elif op == 16:  # bc
            bo, bi = rd, ra
            tgt = pc + s16(w & 0xFFFC)
            if w & 1:
                F.calls.append("<bc-call>")
                self.after_call(state)
                return
            if (bo & 0x14) != 0x14:
                F.nbr += 1
                if tgt <= pc:
                    F.nloop += 1
                if not (bo & 4):
                    F.conds["ctr"] += 1
                else:
                    F.conds[("lt/ge", "gt/le", "eq/ne", "so")[bi & 3]] += 1
            elif tgt <= pc:
                F.nloop += 1
        elif op == 18:  # b / bl
            lk = w & 1
            li = w & 0x03FFFFFC
            if li & 0x02000000:
                li -= 0x04000000
            tgt = pc + li
            if r and rt == R_PPC_REL24:
                s = e.syms[r[1]]
                sh = s.shndx
                tgt_abs = s.value + r[2] if sh == e.text else None
                if sh == e.text and tgt_abs is not None and not lk and self.in_func(tgt_abs):
                    if tgt_abs <= pc:
                        F.nloop += 1
                    return
                F.calls.append(self.callee_name(r[1], r[2]))
                if lk:
                    self.after_call(state)
                return
            if lk:
                f2 = e.func_at(tgt)
                F.calls.append(self.canon_fn(f2.name if f2 else "<unknown 0x%x>" % tgt))
                self.after_call(state)
            elif self.in_func(tgt):
                if tgt <= pc:
                    F.nloop += 1
            else:
                f2 = e.func_at(tgt)
                F.calls.append(self.canon_fn(f2.name if f2 else "<unknown 0x%x>" % tgt))
        elif op == 19:
            xo = (w >> 1) & 0x3FF
            if xo == 16:  # bclr
                bo = rd
                if w & 1:
                    F.calls.append("<indirect>")
                    self.after_call(state)
                elif (bo & 0x14) != 0x14:
                    F.nbr += 1
                    if bo & 4:
                        F.conds[("lt/ge", "gt/le", "eq/ne", "so")[ra & 3]] += 1
            elif xo == 528:  # bcctr
                if w & 1:
                    F.calls.append("<indirect>")
                    self.after_call(state)
                else:
                    F.nswitch += 1
        elif op == 31:
            xo = (w >> 1) & 0x3FF
            xo9 = xo & 0x1FF
            if xo == 0:
                F.cmps["cmpw"] += 1
            elif xo == 32:
                F.cmps["cmplw"] += 1
            elif xo in X_LOAD:
                nm, wd = X_LOAD[xo]
                if ra != 1:
                    F.loads[nm] += 1
                if not nm.startswith("lf"):
                    clear(rd)
                if xo in (55, 119, 311, 375, 567, 631):
                    clear(ra)
            elif xo in X_STORE:
                nm, wd = X_STORE[xo]
                if ra != 1:
                    F.stores[nm] += 1
                if xo in (183, 247, 439, 695, 759):
                    clear(ra)
            elif xo == 444:  # or
                if rd == rb:  # mr ra,rs
                    state[ra] = state[rd]
                else:
                    F.ops["or"] += 1
                    clear(ra)
            elif xo in (28, 316):
                F.ops["and" if xo == 28 else "xor"] += 1
                clear(ra)
            elif xo == 824:  # srawi
                add_const(("sr", rb))
                add_const(("sgn", "sra", rb))  # arithmetic (signed) right shift
                clear(ra)
            elif xo in X_LOGIC_A:
                if xo in X_OPS:
                    F.ops[X_OPS[xo]] += 1
                clear(ra)
            elif xo9 in X_ARITH_D:
                if xo9 in X_OPS:
                    F.ops[X_OPS[xo9]] += 1
                clear(rd)
            else:
                clear(rd)
        elif op in (59, 63):
            xo10 = (w >> 1) & 0x3FF
            xo5 = (w >> 1) & 0x1F
            if op == 63 and xo10 in (0, 32):
                F.cmps["fcmpu" if xo10 == 0 else "fcmpo"] += 1
            elif op == 63 and xo10 in (12, 14, 15, 40, 72, 136, 264, 583, 711, 38, 70, 134):
                nm = {12: "frsp", 14: "fctiw", 15: "fctiwz", 40: "fneg", 72: "fmr", 136: "fnabs",
                      264: "fabs"}.get(xo10)
                if nm and nm != "fmr":
                    F.ops[nm] += 1
            elif xo5 in (18, 20, 21, 22, 23, 24, 25, 26, 28, 29, 30, 31):
                if xo5 == 18:
                    F.ops["fdiv"] += 1
                elif xo5 in (22, 24, 26):
                    F.ops[{22: "fsqrt", 24: "fres", 26: "frsqrte"}[xo5]] += 1
                elif xo5 == 25:
                    F.ops["fmul"] += 1
                elif xo5 in (20, 21):
                    F.ops["fsub" if xo5 == 20 else "fadd"] += 1
                elif xo5 in (28, 29, 30, 31):
                    F.ops["fmul"] += 1
                    F.ops["fsub" if xo5 in (28, 30) else "fadd"] += 1
                elif xo5 == 23:
                    F.ops["fsel"] += 1
        elif op == 4:
            F.ops["ps"] += 1
        # other ops ignored

    def in_func(self, addr):
        return self._fstart <= addr < self._fend

    # -- helpers
    def canon_fn(self, nm):
        return nm if nm in self.o.names and not ANON_RE.match(nm) else "<local fn>"

    def callee_name(self, symidx, addend):
        e = self.e
        s = e.syms[symidx]
        if s.shndx == 0:
            # which callee-saved registers a function saves is register allocation, not behaviour
            m = SAVE_RESTORE_RE.match(s.name)
            return m.group(1) + "*" if m else s.name
        if e.is_code(s.shndx):
            f = e.code_func_at(s.shndx, s.value + addend)
            nm = f.name if f else s.name
            return self.canon_fn(nm)
        return s.name

    def addr_event(self, ctx, state, rd, symidx, addend):
        e = self.e
        s = e.syms[symidx]
        sh = s.shndx
        ev = None
        if addend and ((e.is_code(sh) and (s.value + addend) != (e.code_func_at(sh, s.value + addend) or s).value)
                       or (sh == 0 and s.name.startswith("fn_"))):
            # dtk read a plain constant (a packed colour, say) as a pointer into the middle of code
            m = FN_NAME_RE.match(s.name)
            if m:
                v = s32(int(m.group(1), 16) + addend)
                state[rd] = ("c", v, self.add_const(ctx, ("i", v)))
                return
        if sh == 0 or sh >= 0xFF00 or e.is_code(sh) or self.writable(sh):
            ctx.F.refs[self.key_for(symidx, addend)] += 1
        else:
            ev = (ctx.cur, 0)
            ctx.events[ev] = self.key_for(symidx, addend)
        state[rd] = ("a", symidx, addend, ev)

    def after_call(self, state):
        for r in range(0, 13):
            if r != 1 and r != 2:
                state[r] = None

    def mem_d(self, ctx, F, state, op, w, rd, ra, r, rt):
        e = self.e
        disp = s16(w & 0xFFFF)
        if op in (46, 47):  # lmw / stmw
            if ra != 1:
                (F.stores if op == 47 else F.loads)["mw"] += 1
            if op == 46:
                for q in range(rd, 32):
                    state[q] = None
            return
        if op in PS_LOAD or op in PS_STORE:
            disp = (w & 0xFFF) - 0x1000 if (w & 0x800) else (w & 0xFFF)
            if ra != 1:
                (F.loads if op in PS_LOAD else F.stores)["psq"] += 1
                if ra not in (2, 13):
                    F.offsets[disp] += 1
            if op in (57, 61):
                state[ra] = None
            return
        if op in D_LOAD:
            nm, wd, upd = D_LOAD[op]
            is_load = True
        else:
            nm, wd, upd = D_STORE[op]
            is_load = False
        addr = None
        st = state[ra] if ra != 0 else None
        if r and rt in (R_PPC_ADDR16_LO, R_PPC_EMB_SDA21, R_PPC_ADDR16):
            s = e.syms[r[1]]
            sh = s.shndx
            if sh == 0 or sh >= 0xFF00 or e.is_code(sh) or self.writable(sh):
                F.refs[self.key_for(r[1], r[2])] += 1
            else:
                addr = (r[1], r[2])
        elif st and st[0] == "a":
            if st[3] is not None:
                ctx.accessed.add(st[3])
                addr = (st[1], st[2] + disp)
            else:
                F.offsets[disp] += 1  # field of a writable global; the ref was recorded with the address
        elif ra not in (0, 1, 2, 13):
            F.offsets[disp] += 1
        if ra != 1 and ra not in (2, 13) and not (r and rt == R_PPC_EMB_SDA21):
            (F.loads if is_load else F.stores)[nm] += 1
        if is_load and addr is not None and nm in ("lfs", "lfd"):
            s = e.syms[addr[0]]
            sec = e.sec_bytes(s.shndx)
            a = s.value + addr[1]
            if wd == 4 and a + 4 <= len(sec):
                k = ("fs", struct.unpack(">I", sec[a:a + 4])[0])
                F.consts[k] += 1
                F.fconst_list.append((k, ctx.cur))
            elif wd == 8 and a + 8 <= len(sec):
                v = struct.unpack(">Q", sec[a:a + 8])[0]
                if v not in MAGIC_CONV:
                    F.consts[("fd", v)] += 1
                    F.fconst_list.append((("fd", v), ctx.cur))
        if is_load and not nm.startswith("lf"):  # lf* write an FPR, not a GPR
            state[rd] = None
        if upd:
            state[ra] = None



# ----------------------------------------------------------------------------- comparison

def counter_diff(a, b):
    """Return (only_in_a, only_in_b) as Counters of multiplicities difference."""
    only_a = a - b
    only_b = b - a
    return only_a, only_b


def setdiff(a, b):
    return sorted(set(a) - set(b), key=str), sorted(set(b) - set(a), key=str)


def sym_range(elf, name):
    s = next((x for x in elf.syms if x.name == name and x.shndx and x.shndx < 0xFF00), None)
    return None if s is None else (s.shndx, s.value, s.value + max(s.size, 1))


def reconcile_refs(miss, extra, te, ce, tkeys=(), ckeys=()):
    """Cancel reference differences that are only naming: a target symbol that our source covers with
    a differently split symbol (overlapping range), or extern-vs-local naming of the same data."""
    notes = []
    if te is None or ce is None:
        return miss, extra, notes
    miss, extra = list(miss), list(extra)
    secname = lambda elf, r: elf.secs[r[0]]["name"]
    for m in list(miss):
        if m[0] != "g":
            continue
        rm = sym_range(te, m[1])
        for x in list(extra):
            if x[0] != "g" or m not in miss or x not in extra:
                continue
            rx = sym_range(te, x[1])
            rm2 = rm
            # our (possibly larger) view of the extra symbol
            cx = sym_range(ce, x[1])
            if rm and rx and rm[0] == rx[0]:
                hi = rx[2]
                if cx:
                    hi = max(hi, rx[1] + (cx[2] - cx[1]))
                if rm[1] < hi and rx[1] < rm[2]:
                    miss.remove(m)
                    extra.remove(x)
                    break
    # a missing target symbol lying inside a symbol both sides reference (the target splits it finer
    # than our source does), and the reverse
    def inside(a, other_keys):
        ra = sym_range(te, a[1])
        if not ra:
            return False
        for k in other_keys:
            if k[0] != "g" or k == a:
                continue
            rk = sym_range(te, k[1])
            ck = sym_range(ce, k[1])
            if rk and rk[0] == ra[0]:
                hi = rk[2]
                if ck:
                    hi = max(hi, rk[1] + (ck[2] - ck[1]))
                if rk[1] <= ra[1] < hi:
                    return True
        return False
    miss = [m for m in miss if not (m[0] == "g" and inside(m, ckeys))]
    extra = [x for x in extra if not (x[0] == "g" and inside(x, tkeys))]
    # extern name in ours vs data defined locally in the target (or the reverse)
    for m in list(miss):
        for x in list(extra):
            if m in miss and x in extra and {m[0], x[0]} == {"anon", "ext"}:
                miss.remove(m)
                extra.remove(x)
                notes.append(("s", "data naming differs: target %s, ours %s" % (fmt_ref(m), fmt_ref(x))))
                break
    return miss, extra, [(a, b) for a, b in [(n[0], n[1]) for n in notes]]


def compare(T, C, te=None, ce=None):
    """Return list of (sev, category, message). sev 'H' (hard) or 's' (soft)."""
    out = []
    # 1. calls
    if T.calls != C.calls:
        ta, ca = collections.Counter(T.calls), collections.Counter(C.calls)
        if ta == ca:
            pos = next(i for i, (x, y) in enumerate(zip(T.calls, C.calls)) if x != y)
            out.append(("s", "call-order", "call order differs at position %d: target %s, ours %s" % (
                pos + 1, T.calls[pos], C.calls[pos])))
        else:
            for k, n in sorted((ta - ca).items()):
                out.append(("H", "call", "call missing in ours: %s (target %dx, ours %dx)" % (k, ta[k], ca[k])))
            for k, n in sorted((ca - ta).items()):
                out.append(("H", "call", "extra call in ours: %s (target %dx, ours %dx)" % (k, ta[k], ca[k])))
    # 2. refs
    miss, extra = setdiff(T.refs, C.refs)
    miss, extra, notes = reconcile_refs(miss, extra, te, ce, T.refs, C.refs)
    for sev, msg in notes:
        out.append((sev, "ref", msg))
    for k in miss:
        out.append(("i" if k[0] == "ro" else "s" if k[0] == "jt" else "H", "ref", "reference missing in ours: %s" % fmt_ref(k)))
    for k in extra:
        out.append(("i" if k[0] == "ro" else "s" if k[0] == "jt" else "H", "ref", "extra reference in ours: %s" % fmt_ref(k)))
    # 3. constants. Integer constants and field offsets share one pool: addi 12800 + disp 12 equals disp 12812.
    def nums(F):
        return {k[1] for k in F.consts if k[0] == "i"}, set(F.offsets)

    def explained(x, pa, pb, own_b, own_a):
        """x is present on the other side (constants pa, offsets pb), or folds: addi K + disp D == disp
        K+D, either way round (own_b are our side's offsets)."""
        if x in pa or x in pb:
            return True
        if any(a and (x - a) in pb for a in pa):
            return True
        return any(b and (x + b) in pb for b in own_b) or any(a and (x + a) in pb for a in own_a)

    ta, tb = nums(T)
    ca, cb = nums(C)
    for what, src_a, src_b, pa, pb in (("missing in ours", ta, tb, ca, cb), ("extra in ours", ca, cb, ta, tb)):
        for x in sorted(src_a | src_b):
            if explained(x, pa | {0}, pb | {0}, src_b, src_a):
                continue
            kind = "constant" if x in src_a else "field offset"
            soft = x in (0xFF, 0xFFFF, -1, 0x7F, 0x7FFF, 0xFF00, 0xFFFF0000) and x in src_a
            out.append(("s" if soft else "H", "const" if x in src_a else "offset",
                        "%s %s %s" % (kind, what, fmt_const(("i", x)))))
    # occurrence counts of numeric values (constants + field offsets), skipping idiom-noise values
    NOISE = {0, 1, -1, 0xFF, 0xFFFF}
    tcnt = collections.Counter({k[1]: n for k, n in T.consts.items() if k[0] == "i"})
    tcnt.update(T.offsets)
    ccnt = collections.Counter({k[1]: n for k, n in C.consts.items() if k[0] == "i"})
    ccnt.update(C.offsets)
    diffs = [(v, tcnt[v], ccnt[v]) for v in sorted(set(tcnt) | set(ccnt))
             if v not in NOISE and tcnt[v] != ccnt[v] and tcnt[v] and ccnt[v]]
    if diffs:
        out.append(("s", "count", "occurrences of values differ (value: target/ours): " + ", ".join(
            "%s: %d/%d" % (fmt_const(("i", v)), a, b) for v, a, b in diffs[:10]) + (" ..." if len(diffs) > 10 else "")))
    # bit-field inserts (rlwimi) fold the source shift into their rotate, so shifts are not comparable there
    skip_shift = any(k[0] == "rlmi" for k in list(T.consts) + list(C.consts))
    for k in sorted(set(T.consts) - set(C.consts), key=str):
        if skip_shift and k[0] in ("sl", "sr", "sgn", "mask"):
            continue
        if k[0] != "i":
            out.append(("s" if k[0] in ("mask", "sgn") else "H", "const", "constant missing in ours: %s" % fmt_const(k)))
    for k in sorted(set(C.consts) - set(T.consts), key=str):
        if skip_shift and k[0] in ("sl", "sr", "sgn", "mask"):
            continue
        if k[0] != "i":
            out.append(("s" if k[0] in ("mask", "sgn") else "H", "const", "extra constant in ours: %s" % fmt_const(k)))
    # 4. shape
    for nm in sorted(set(T.stores) | set(C.stores)):
        if (T.stores[nm] == 0) != (C.stores[nm] == 0):
            out.append(("H", "store", "store widths: target %dx %s, ours %dx %s" % (T.stores[nm], nm, C.stores[nm], nm)))
        elif T.stores[nm] != C.stores[nm]:
            out.append(("s", "store-count", "store count %s: target %d, ours %d" % (nm, T.stores[nm], C.stores[nm])))
    for nm in sorted(set(T.loads) | set(C.loads)):
        if (T.loads[nm] == 0) != (C.loads[nm] == 0):
            out.append(("s", "load", "load kinds: target %dx %s, ours %dx %s" % (T.loads[nm], nm, C.loads[nm], nm)))
    for nm in sorted(set(T.cmps) | set(C.cmps)):
        if (T.cmps[nm] == 0) != (C.cmps[nm] == 0):
            out.append(("s", "cmp", "compare kind %s: target %d, ours %d" % (nm, T.cmps[nm], C.cmps[nm])))
    for nm in sorted(set(T.ops) | set(C.ops)):
        if (T.ops[nm] == 0) != (C.ops[nm] == 0):
            out.append(("s", "op", "operation %s: target %d, ours %d" % (nm, T.ops[nm], C.ops[nm])))
    for nm in sorted(set(T.conds) | set(C.conds)):
        tv, cv = T.conds[nm], C.conds[nm]
        if abs(tv - cv) > max(2, 0.3 * max(tv, cv)):
            out.append(("s", "cond", "branch condition class %s: target %d, ours %d" % (nm, tv, cv)))
    for nm, tv, cv in (("conditional branches", T.nbr, C.nbr), ("loops", T.nloop, C.nloop)):
        if abs(tv - cv) > max(2, 0.25 * max(tv, cv)):
            out.append(("s", "shape", "%s: target %d, ours %d" % (nm, tv, cv)))
    if T.nswitch != C.nswitch:
        out.append(("s", "shape", "indirect jumps (switch): target %d, ours %d" % (T.nswitch, C.nswitch)))
    if abs(T.size - C.size) > max(32, 0.30 * T.size):
        out.append(("s", "size", "size: target %d, ours %d" % (T.size, C.size)))
    return out


# ----------------------------------------------------------------------------- driver

def use_section(e, shndx):
    """Make code section shndx the object's 'text' (a linked effect module keeps its entry points, and
    whatever follows its .init pragma, in .init): function lists, lookups and the switch-table caches
    follow it. behav_check.py has the same helper."""
    if e.text == shndx:
        return
    e.text = shndx
    e.funcs = sorted((s for s in e.syms if s.type == STT_FUNC and s.shndx == shndx and s.size > 0),
                     key=lambda s: s.value)
    e.func_by_name = {}
    for f in e.funcs:
        e.func_by_name.setdefault(f.name, f)
    e._fstarts = [f.value for f in e.funcs]
    e._dptrs = None
    e._jt = {}


def code_section_of(e, name):
    """The code section that defines function `name`, or None."""
    s = next((x for x in e.syms if x.name == name and x.type == STT_FUNC and x.size > 0
              and 0 < x.shndx < 0xFF00 and e.secs[x.shndx]["flags"] & 4), None)
    return s.shndx if s is not None else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default="build/GYFEA4", help="build dir (default build/GYFEA4)")
    ap.add_argument("--unit", help="regex on unit name (e.g. card_menu)")
    ap.add_argument("--function", help="regex on function name")
    ap.add_argument("--matched", action="store_true", help="include 100%% functions (must all be OK)")
    ap.add_argument("--only-matched", action="store_true", help="only the 100%% functions (validation of the tool)")
    ap.add_argument("--all-modules", action="store_true", help="include units outside game/ and sound/ (SDK, HSD, runtime)")
    ap.add_argument("--no-modules", action="store_true", help="skip the effect REL modules (unit names like b119/effect/b119, checked by default)")
    ap.add_argument("-v", "--verbose", action="store_true", help="list OK functions and soft notes")
    ap.add_argument("--notes", action="store_true", help="also list functions that only have soft notes")
    ap.add_argument("--strict", action="store_true", help="soft notes make a function WARN")
    ap.add_argument("--tsv", help="also write one row per function (unit, function, percent, status) to this file")
    ap.add_argument("--no-detail", action="store_true", help="only the summary table")
    args = ap.parse_args()

    rep = json.load(open(os.path.join(args.build, "report.json")))
    unit_re = re.compile(args.unit) if args.unit else None
    fn_re = re.compile(args.function) if args.function else None
    total = collections.Counter()
    rows = []
    nosrc_modules = nosrc_functions = 0
    tsv = open(args.tsv, "w", newline="") if args.tsv else None
    for u in rep["units"]:
        nm = u["name"]
        modm = re.fullmatch(r"([bz]\d{3})/(effect/[bz]\d{3})", nm)  # effect REL module: <name>/effect/<name>
        if modm:
            if args.no_modules:
                continue
        elif not args.all_modules and not (nm.startswith("main/game/") or nm.startswith("main/sound/")):
            continue
        if unit_re and not unit_re.search(nm):
            continue
        if modm:
            tp = os.path.join(args.build, modm.group(1), "obj", modm.group(2) + ".o")
            cp = os.path.join(args.build, "src", modm.group(2) + ".o")
        else:
            rel = nm[len("main/"):]
            tp = os.path.join(args.build, "obj", rel + ".o")
            cp = os.path.join(args.build, "src", rel + ".o")
        funcs = [f for f in u.get("functions", []) if (args.matched or args.only_matched) == (f.get("fuzzy_match_percent", 0) >= 100) or (args.matched and not args.only_matched)]
        if fn_re:
            funcs = [f for f in funcs if fn_re.search(f["name"])]
        if not funcs:
            continue
        cnt = collections.Counter()
        if not os.path.exists(cp) or not os.path.exists(tp):
            cnt["NO-SRC"] = len(funcs)
            if modm:
                nosrc_modules += 1  # 233 rows of "no source yet" would drown the table
                nosrc_functions += len(funcs)
            else:
                rows.append((nm, cnt))
            continue
        T, C = Elf(tp), Elf(cp)
        t0, c0 = T.text, C.text
        at, ac = Analyzer(T, C, T), Analyzer(C, T, T)
        header_done = False
        for f in funcs:
            name = f["name"]
            pct = f.get("fuzzy_match_percent", 0)
            # a linked effect module compiles its entry points (and what follows its .init pragma) into
            # .init, where dtk's split object has them in its one .text: read each side's own section
            use_section(T, t0)
            use_section(C, c0)
            for X in (T, C):
                if name not in X.func_by_name:
                    sh = code_section_of(X, name)
                    if sh is not None:
                        use_section(X, sh)
            tf, cf = T.func_by_name.get(name), C.func_by_name.get(name)
            if tf is not None and cf is None:
                # same code placed under a local name (e.g. a static inline copy): match by size (and offset)
                cand = [x for x in C.funcs if x.size == tf.size and x.name not in T.func_by_name]
                cf = cand[0] if len(cand) == 1 else next(
                    (x for x in cand if x.value == tf.value), None)
            if tf is None:
                cnt["NOTARGET"] += 1
                continue
            if cf is None:
                cnt["MISSING"] += 1
                if tsv:
                    tsv.write(TAB.join((nm, name, "%.1f" % pct, "MISSING")) + chr(10))
                if args.verbose:
                    print("%s %s [%.1f%%]: MISSING (no compiled function)" % (nm, name, pct))
                continue
            diffs = compare(at.analyze(tf), ac.analyze(cf), T, C)
            hard = [d for d in diffs if d[0] == "H"]
            soft = [d for d in diffs if d[0] == "s"]
            info = [d for d in diffs if d[0] == "i"]
            warn = bool(hard) or (args.strict and bool(soft))
            status = "WARN" if warn else ("NOTE" if soft else "OK")
            cnt[status] += 1
            if tsv:
                tsv.write(TAB.join((nm, name, "%.1f" % pct, status)) + chr(10))
            if warn or args.verbose or (soft and args.notes):
                if not args.no_detail:
                    print("%s %s [%.1f%%]: %s" % (nm, name, pct, status))
                    for sev, cat, msg in hard + (soft if (args.verbose or args.strict) else []) + (info if args.verbose else []):
                        print("    %s %s" % (sev, msg))
        rows.append((nm, cnt))
        total.update(cnt)
    print()
    print("%-34s %6s %6s %6s %8s %8s" % ("unit", "OK", "NOTE", "WARN", "MISSING", "NO-SRC"))
    for nm, c in rows + [("TOTAL", total)]:
        print("%-34s %6d %6d %6d %8d %8d" % (nm[5:] if nm != "TOTAL" else nm, c["OK"], c["NOTE"], c["WARN"],
                                           c["MISSING"] + c["NOTARGET"], c["NO-SRC"]))
    if nosrc_modules:
        print("effect modules without source yet: %d units, %d functions (not checked)" % (nosrc_modules, nosrc_functions))
    if tsv:
        tsv.close()


if __name__ == "__main__":
    main()
