#!/usr/bin/env python3
"""Structural diagnosis of near-miss functions (companion of the allocator diagnoses in build/diag/).

A structural near-miss differs from the original in instruction count, opcodes, blocks, frame or memory order, not
only in register numbers. The allocator batch (build/cw/worker_tools/debugger_batch/t4.py) models register colouring
only and answers "none found" for most of them; this pass says up front *what kind* of difference a function has and
which levers in docs/matching-notes.md (full texts in docs/matching-log.md) / docs/effect-notes.md have fixed that kind before.

Method. Both sides are decoded with defuse_check's decoder (register fields masked; relocated immediates compared by
what they point at, pool loads by the bytes they read; displacements off a base register masked for the alignment
and compared separately, classified by base: stack (r1), pool (an anchor formed from read-only data), field).
Branch offsets are masked. Then:
  1. blocks: basic blocks of both sides (equiv_check's CFG) are paired by token-multiset similarity with an
     order-preserving alignment, then unpaired blocks greedily regardless of order (a moved block);
  2. instructions: inside paired blocks the token sequences are aligned (difflib); a block whose tokens are a
     permutation of the original's is a scheduling block (memory order when loads/stores change their order);
  3. classification: every differing instruction is claimed by the first rule that explains it (frame, calls,
     copies, constants, arithmetic, memory, loops, control flow, inlining, scheduling, displacement); the rest is
     "other". Each finding has evidence (offsets from the function start, ours and orig) and hints: the levers the
     docs list for that kind, quoted with file and line.

Kinds (subkinds in the output):
  frame       size (stwu), saved registers, stack objects by GC/1.3.2 size class (missing/extra object, holes,
              never-read stack stores)
  memory      field re-read vs one load, load/store order, a field accessed on one side only
  constants   li/lis materialised in another block (early/late), re-materialised vs held, division magic
  arithmetic  operand order of commutative ops (with the operand's producer: pool constant, call result, load),
              mulli vs shift, neg vs mulli -1, cntlzw vs xori, signed vs unsigned division, sign/zero extension,
              signed vs unsigned compare, fused multiply-add vs separate
  copies      extra or missing mr/fmr (after a call, before a call, elsewhere)
  loops       loop count, unroll factor, ctr loop, entry guard, induction steps (pointer IV vs counter)
  control     jump table vs compare chain, branch-free (ternary/ECOND) vs branch, block order, returns/shared tail
  calls       call order, call on one side only, argument setup order (float-first vs int-first), result copy
  inlining    a call on one side and a run on the other that resembles the callee's body
  scheduling  the same instruction multiset per block in another order (no memory reorder)
  displacement  pool order only (same bytes, other offsets) or field displacements that differ
  count       only the instruction counts of otherwise equal blocks (fallback)

Usage (after `ninja`, repo root; Python standard library only):
  python tools/struct_diag.py --out DIR                 # every non-exact function, writes DIR/<unit>/<func>/
                                                        # structural.{md,json} and DIR/structural_index.{md,tsv}
  python tools/struct_diag.py --out DIR --only REGEX    # units or functions matching REGEX
  python tools/struct_diag.py --function NAME [--unit RE]   # print one diagnosis, no files
  python tools/struct_diag.py --out DIR --jobs DIR/jobs.json   # use the allocator batch's job list (same
                                                        # representative per effect body group, same folders)
  python tools/struct_diag.py --selftest                # rebuild historical structural near-misses and check
                                                        # that the classifier names the kind and the lever
Incremental: each structural.json keeps the hashes of both sides' masked bytes; unchanged jobs are skipped unless
--force. A full run takes about a minute or two.
"""
import argparse
import collections
import difflib
import hashlib
import json
import os
import re
import struct
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import equiv_check as eq  # noqa: E402
import behav_check as bc  # noqa: E402
import defuse_check as dc  # noqa: E402

SD_VERSION = 3
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# ----------------------------------------------------------------------------------------------- decoding


def _safe_decode(w, _orig=dc.decode):
    i = _orig(w)
    if i is None:
        i = dc.Insn("op%d" % (w >> 26))
    return i


dc.decode = _safe_decode  # an unmodelled word becomes an opaque token instead of stopping the decode


def _ro_section(e, shndx, _orig=dc.ro_section):
    # linked effect modules make .rodata writable (the data_type pragma for colour statics): still the pool
    return _orig(e, shndx) or (0 < shndx < 0xFF00 and e.secs[shndx]["name"] == ".rodata")


dc.ro_section = _ro_section

LOAD_OPS = set(dc.D_LOAD)
STORE_OPS = set(dc.D_STORE)
BRANCHFREE = {"cntlzw", "subfc", "subfe", "adde", "addze", "subfze", "neg", "srawi"}
COMM = {"add", "mullw", "and", "or", "xor", "fadds", "fadd", "fmuls", "fmul"}


def ro_target(e, rr):
    if rr is None:
        return False
    s = e.syms[rr[1]]
    return dc.ro_section(e, s.shndx)


class Side:
    """One side's decoded function with per-row annotations."""

    def __init__(self, e, f, an, amap):
        self.e, self.f = e, f
        F = dc.Func(e, f, an, amap, None)
        self.rows = F.rows
        self.start = f.value
        n = len(self.rows)
        # tokens
        base_kind = {}
        lastdef = {}
        self.prod = []  # per row: {use slot: producer row index or 'E'}
        for i, r in enumerate(self.rows):
            w = r["w"]
            op = w >> 26
            sig = r["sig"]
            r["off"] = r["pc"] - self.start
            if r["ins"].kind in ("call", "tail") and r["rel"] is not None and not r["callee"]:
                # a call through a section symbol plus addend (our objects call a static function in another code
                # section, .init -> .text, that way): name it by the function at that address
                s = e.syms[r["rel"][1]]
                tgt = s.value + r["rel"][2]
                fn = next((x for x in e.syms if x.type == eq.STT_FUNC and x.shndx == s.shndx and x.value == tgt
                           and x.name), None)
                if fn is not None:
                    r["callee"] = fn.name
                    r["sig"] = sig = (sig[0], (sig[1][0], ("fn", fn.name)) if sig[1] else sig[1], sig[2])
            # base kind of a displacement: stack (r1 or an address formed from r1), pool (read-only anchor),
            # data (writable data/bss anchor), field (anything else)
            bk = None
            if r["disp"] is not None:
                ra = (w >> 16) & 31
                if ra == 1:
                    bk = "stack"
                else:
                    bk = base_kind.get(ra, "field")
                    if bk == "stackaddr":
                        bk = "stack"
            r["base"] = bk
            m = 0xFFFFFFFF
            if op == 16:
                m = ~0xFFFC & 0xFFFFFFFF
            elif op == 18 and r["rel"] is None:
                m = ~0x03FFFFFC & 0xFFFFFFFF
            if op in (56, 57, 60, 61) and ((w >> 16) & 31) == 1:
                r["base"] = bk = "stack"     # paired-single save/restore: the offset is frame layout
                m = ~0xFFF & 0xFFFFFFFF
            if sig == ("mr",):
                tok = ("mr" if r["ins"].ops[0][3] == "r" else "fmr",)
            else:
                dk = None
                if r["disp"] is not None and bk == "field":
                    # field displacements and addi steps belong to the instruction; stack, pool and data
                    # displacements are layout and stay masked
                    dk = r["disp"]
                tok = (r["ins"].name, sig[0] & m, sig[1], sig[2], dk)
            r["tok"] = tok
            pr = {}
            for sl, rn in r["uses"]:
                pr[sl] = lastdef.get(rn, "E")
            self.prod.append(pr)
            # update defs / base kinds
            for sl, rn in r["defs"]:
                lastdef[rn] = i
                if rn.startswith("r") and isinstance(sl, int):
                    q = int(rn[1:])
                    if r["ins"].name in ("addis", "addi") and ro_target(e, r["rel"]):
                        base_kind[q] = "pool"
                    elif r["ins"].name in ("addis", "addi") and r["rel"] is not None \
                            and e.syms[r["rel"][1]].shndx != e.text:
                        base_kind[q] = "data"
                    elif r["ins"].name == "addi" and base_kind.get((w >> 16) & 31) in ("pool", "data") \
                            and (w >> 16) & 31:
                        base_kind[q] = base_kind.get((w >> 16) & 31)
                    elif r["ins"].name == "addi" and (w >> 16) & 31 == 1:
                        base_kind[q] = "stackaddr"
                    elif r["tok"] == ("mr",) and r["uses"]:
                        base_kind[q] = base_kind.get(int(r["uses"][0][1][1:]), "field") \
                            if r["uses"][0][1].startswith("r") else "field"
                    else:
                        base_kind[q] = "field"
        # control flow
        an2 = eq.Analyzer(e, e, e)
        leaders, succ, jt = an2.decode_cfg(f)
        self.leaders = [(p - self.start) // 4 for p in leaders]
        self.jt = jt
        self.blocks = []
        L = self.leaders + [n]
        for a, b in zip(L, L[1:]):
            if a < b:
                self.blocks.append((a, b))
        self.block_of = [0] * n
        for bi, (a, b) in enumerate(self.blocks):
            for k in range(a, b):
                self.block_of[k] = bi

    def ptok(self, i):
        """Token used for pairing: the masked token."""
        return self.rows[i]["tok"]

    def src_tok(self, i, sl, depth=0):
        """Token of the instruction that produced the value read in slot sl of row i (through copies)."""
        p = self.prod[i].get(sl, "E")
        if p == "E":
            rn = dict(self.rows[i]["uses"]).get(sl, "?")
            return ("E", rn if rn in dc.FIXED_ENTRY else rn[:1])
        r = self.rows[p]
        if r["tok"][0] in ("mr", "fmr") and r["uses"] and depth < 6:
            return self.src_tok(p, r["uses"][0][0], depth + 1)
        if r["ins"].kind in ("call", "icall"):
            return ("call", r["callee"])
        return r["tok"]

    def pkind(self, i, sl):
        """What produced the value read in slot sl of row i: 'param', 'call', 'load:pool', 'const', ..."""
        p = self.prod[i].get(sl, "E")
        if p == "E":
            return "entry"
        r = self.rows[p]
        nm = r["ins"].name
        if r["ins"].kind in ("call", "icall"):
            return "call"
        op = r["w"] >> 26
        if op in LOAD_OPS:
            return "load:%s" % (r["base"] or "?")
        if nm == "addi" and not (r["w"] >> 16) & 31:
            return "const"
        if nm in ("addis",) and not (r["w"] >> 16) & 31:
            return "const"
        if r["tok"][0] in ("mr", "fmr"):
            return self.pkind(p, r["uses"][0][0]) if r["uses"] else "copy"
        return nm


def fmt_row(S, i):
    """A short readable form of row i: mnemonic, registers, immediate, callee."""
    r = S.rows[i]
    w = r["w"]
    nm = r["ins"].name
    if r["tok"][0] in ("mr", "fmr"):
        nm = r["tok"][0]
    regs = []
    ops = sorted(r["ins"].ops, key=lambda o: "d" not in o[2])   # destination first
    for sh, wd, role, cls in ops:
        v = (w >> sh) & ((1 << wd) - 1)
        regs.append(dc.reg_name(cls, v) if cls != "c" else "cr%d" % v)
    op = w >> 26
    if nm in ("mr", "fmr"):
        regs = [regs[0], regs[1]]
    if op == 16:
        bo, bi = (w >> 21) & 31, (w >> 16) & 31
        if not bo & 4:
            nm = "bdnz" if bo & 2 == 0 else "bdz"
        elif bo & 0x10:
            nm = "b"
        else:
            nm = "b" + (("lt", "gt", "eq", "so") if bo & 8 else ("ge", "le", "ne", "ns"))[bi & 3]
        regs = ["cr%d" % (bi >> 2)] if not bo & 0x10 else []
    if nm == "addi" and not (w >> 16) & 31 and r["rel"] is None:
        nm = "li"
    elif nm == "addis" and not (w >> 16) & 31 and r["rel"] is None:
        nm = "lis"
    extra = ""
    if r["callee"]:
        extra = " " + r["callee"]
    elif op in LOAD_OPS or op in STORE_OPS:
        d = eq.s16(w & 0xFFFF)
        extra = " %s0x%x(%s)" % ("-" if d < 0 else "", abs(d), "r%d" % ((w >> 16) & 31))
        regs = regs[:1]
        if r["rel"] is not None and r["tok"][2] is not None:
            extra += " " + fmt_key(r["tok"][2])
    elif op in (7, 8, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29):
        v = w & 0xFFFF
        if op in (7, 8, 11, 12, 13, 14, 15):
            v = eq.s16(v)
        if r["rel"] is not None and r["tok"][2] is not None:
            extra = " " + fmt_key(r["tok"][2])
        else:
            extra = " %s" % (("0x%x" % v) if v >= 0 else ("-0x%x" % -v))
    elif op in (20, 21, 23):
        extra = " %d,%d,%d" % ((w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31)
    elif op in (16, 18):
        if r["callee"] is None:
            li = (w & 0xFFFC) if op == 16 else (w & 0x03FFFFFC)
            if op == 16 and li & 0x8000:
                li -= 0x10000
            if op == 18 and li & 0x02000000:
                li -= 0x04000000
            extra = " ->+%#x" % (r["off"] + li)
    if regs and extra.startswith(" ") and not r["callee"] and not extra.startswith(" ->"):
        extra = "," + extra[1:]
    return "%s %s%s" % (nm, ",".join(regs), extra)


def fmt_key(k):
    try:
        t, kk = k
        if kk[0] == "val":
            b = kk[1]
            if len(b) == 8 and b != "?":
                f = struct.unpack(">f", bytes.fromhex(b))[0]
                return "=%g" % f
            if len(b) == 16:
                return "=%g" % struct.unpack(">d", bytes.fromhex(b))[0]
            return "=0x%s" % b
        if kk[0] == "roaddr":
            return "@%s" % kk[1]
        return "@%s" % (kk[1] if len(kk) > 1 else kk[0])
    except Exception:
        return "@?"


# ----------------------------------------------------------------------------------------------- alignment


def msim(a, b):
    """Similarity of two token lists as multisets (0..1)."""
    if not a and not b:
        return 1.0
    ca, cb = collections.Counter(a), collections.Counter(b)
    inter = sum((ca & cb).values())
    return 2.0 * inter / (len(a) + len(b))


def align_blocks(T, C):
    """[(tb, cb)] pairs (None on one side for unpaired), plus a set of pairs found out of order."""
    tb = [[T.ptok(k) for k in range(a, b)] for a, b in T.blocks]
    cb = [[C.ptok(k) for k in range(a, b)] for a, b in C.blocks]
    n, m = len(tb), len(cb)
    if n * m > 250000:
        # very big functions: pair by order only
        sim = None
    S = [[0.0] * m for _ in range(n)]
    for i in range(n):
        ci = collections.Counter(tb[i])
        for j in range(m):
            if abs(len(tb[i]) - len(cb[j])) > max(len(tb[i]), len(cb[j])):
                continue
            inter = sum((ci & collections.Counter(cb[j])).values()) if n * m <= 40000 else \
                sum((ci & collections.Counter(cb[j])).values())
            S[i][j] = 2.0 * inter / (len(tb[i]) + len(cb[j])) if (tb[i] or cb[j]) else 1.0
    # order-preserving alignment maximising the summed similarity of pairs with sim >= 0.34
    INF = -1e9
    D = [[0.0] * (m + 1) for _ in range(n + 1)]
    B = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        B[i][0] = 1
    for j in range(1, m + 1):
        B[0][j] = 2
    for i in range(1, n + 1):
        Di, Dp = D[i], D[i - 1]
        for j in range(1, m + 1):
            best, bk = Dp[j], 1
            if Di[j - 1] > best:
                best, bk = Di[j - 1], 2
            s = S[i - 1][j - 1]
            if s >= 0.34:
                v = Dp[j - 1] + s * (len(tb[i - 1]) + len(cb[j - 1]))
                if v > best:
                    best, bk = v, 3
            Di[j] = best
            B[i][j] = bk
    pairs = []
    i, j = n, m
    while i > 0 or j > 0:
        bk = B[i][j]
        if bk == 3:
            pairs.append((i - 1, j - 1)); i -= 1; j -= 1
        elif bk == 1:
            pairs.append((i - 1, None)); i -= 1
        else:
            pairs.append((None, j - 1)); j -= 1
    pairs.reverse()
    # greedy pairing of the rest regardless of order: moved blocks
    ut = [p[0] for p in pairs if p[1] is None]
    uc = [p[1] for p in pairs if p[0] is None]
    moved = set()
    cand = sorted(((S[a][b], a, b) for a in ut for b in uc if S[a][b] >= 0.6 and len(tb[a]) >= 2), reverse=True)
    usedt, usedc = set(), set()
    for s, a, b in cand:
        if a in usedt or b in usedc:
            continue
        usedt.add(a); usedc.add(b)
        moved.add((a, b))
    if moved:
        pairs = [p for p in pairs if not ((p[1] is None and p[0] in usedt) or (p[0] is None and p[1] in usedc))]
        pairs += sorted(moved)
    return pairs, moved


class Diff:
    """Per-instruction alignment result."""

    def __init__(self, T, C):
        self.T, self.C = T, C
        self.pairs, self.moved = align_blocks(T, C)
        self.match = {}     # orig row -> ours row (equal token)
        self.repl = []      # (orig rows, ours rows) replaced chunks
        self.t_only = []    # orig rows with no counterpart
        self.c_only = []    # ours rows with no counterpart
        self.sched_blocks = []   # (tb, cb) blocks equal as multisets, different order
        self.equal_blocks = 0
        for tb, cb in self.pairs:
            if tb is None:
                a, b = C.blocks[cb]
                self.c_only += range(a, b)
                continue
            if cb is None:
                a, b = T.blocks[tb]
                self.t_only += range(a, b)
                continue
            ta, tb_ = T.blocks[tb]
            ca, cb_ = C.blocks[cb]
            tt = [T.ptok(k) for k in range(ta, tb_)]
            ct = [C.ptok(k) for k in range(ca, cb_)]
            if tt == ct:
                self.equal_blocks += 1
                for k in range(len(tt)):
                    self.match[ta + k] = ca + k
                continue
            if collections.Counter(tt) == collections.Counter(ct):
                self.sched_blocks.append((tb, cb))
                # pair the k-th occurrence of each token
                occ = collections.defaultdict(list)
                for k, t in enumerate(ct):
                    occ[t].append(ca + k)
                seen = collections.Counter()
                for k, t in enumerate(tt):
                    self.match[ta + k] = occ[t][seen[t]]
                    seen[t] += 1
                continue
            sm = difflib.SequenceMatcher(None, tt, ct, autojunk=False)
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag == "equal":
                    for k in range(i2 - i1):
                        self.match[ta + i1 + k] = ca + j1 + k
                elif tag == "replace":
                    self.repl.append((list(range(ta + i1, ta + i2)), list(range(ca + j1, ca + j2))))
                    self.t_only += range(ta + i1, ta + i2)
                    self.c_only += range(ca + j1, ca + j2)
                elif tag == "delete":
                    self.t_only += range(ta + i1, ta + i2)
                else:
                    self.c_only += range(ca + j1, ca + j2)
        # second chance: an orig-only and an ours-only row with the same token in different blocks (an
        # instruction moved across a block boundary) are paired as "moved"
        # (inside a paired block first: an instruction issued at another place in the same block is order, not
        # structure)
        bpair = {tb: cb for tb, cb in self.pairs if tb is not None and cb is not None}
        self.inblock = []
        self.cross = []
        usedc = set()
        keep_t = []
        byb = collections.defaultdict(list)
        for k in self.c_only:
            byb[(C.block_of[k], C.ptok(k))].append(k)
        for k in self.t_only:
            cb = bpair.get(T.block_of[k])
            lst = byb.get((cb, T.ptok(k))) if cb is not None else None
            if lst:
                c = lst.pop(0)
                usedc.add(c)
                self.inblock.append((k, c))
            else:
                keep_t.append(k)
        byt = collections.defaultdict(list)
        for k in self.c_only:
            if k not in usedc:
                byt[C.ptok(k)].append(k)
        keep2 = []
        for k in keep_t:
            lst = byt.get(T.ptok(k))
            if lst:
                c = lst.pop(0)
                usedc.add(c)
                self.cross.append((k, c))
            else:
                keep2.append(k)
        self.t_left = keep2
        self.c_left = [k for k in self.c_only if k not in usedc]
        self.left_t, self.left_c = set(self.t_left), set(self.c_left)
        self.t_only_set, self.c_only_set = set(self.t_only), set(self.c_only)


# ----------------------------------------------------------------------------------------------- findings


class Finding:
    def __init__(self, kind, sub, text, words=0, evid=None, hints=None):
        self.kind, self.sub, self.text, self.words = kind, sub, text, words
        self.evid = evid or []
        self.hints = hints if hints is not None else []
        self.order = 0

    def as_json(self):
        return dict(kind=self.kind, sub=self.sub, text=self.text, words=self.words, order=self.order,
                    evidence=self.evid, hints=self.hints)


def is_load(r):
    return (r["w"] >> 26) in LOAD_OPS


def is_store(r):
    return (r["w"] >> 26) in STORE_OPS


def is_const(r):
    nm = r["ins"].name
    return nm in ("addi", "addis") and not (r["w"] >> 16) & 31


def rlw_kind(r):
    """'ext8'/'ext16' for clrlwi masks, 'slwi', 'srwi', or None."""
    if r["ins"].name != "rlwinm":
        return None
    w = r["w"]
    sh, mb, me = (w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31
    if sh == 0 and me == 31 and mb in (16, 24):
        return "ext%d" % (32 - mb)
    if me == 31 - sh and mb == 0:
        return "slwi"
    if sh and mb == 32 - sh and me == 31:
        return "srwi"
    return "rlwinm"


def ev(S, rows, side, lim=6):
    out = []
    for k in rows[:lim]:
        out.append("%s +%#x %s" % (side, S.rows[k]["off"], fmt_row(S, k)))
    if len(rows) > lim:
        out.append("%s ... %d more" % (side, len(rows) - lim))
    return out


def frame_info(S):
    """Frame size, saved registers, stack accesses."""
    rows = S.rows
    size = 0
    for r in rows[:8]:
        w = r["w"]
        if (w >> 26) == 37 and ((w >> 16) & 31) == 1 and ((w >> 21) & 31) == 1:
            size = -eq.s16(w & 0xFFFF)
            break
    saved_g = saved_f = 0
    for r in rows:
        nm = r["callee"] or ""
        m = re.match(r"_savegpr_(\d+)$", nm)
        if m:
            saved_g = max(saved_g, 32 - int(m.group(1)))
        m = re.match(r"_savefpr_(\d+)$", nm)
        if m:
            saved_f = max(saved_f, 32 - int(m.group(1)))
        if r["ins"].name == "stmw" and ((r["w"] >> 16) & 31) == 1:
            saved_g = max(saved_g, 32 - ((r["w"] >> 21) & 31))
    # prologue saves: stores of callee-saved registers into the frame in the first block
    first_end = S.blocks[0][1] if S.blocks else 0
    saves = set()
    for k in range(0, min(first_end, len(rows))):
        r = rows[k]
        w = r["w"]
        op = w >> 26
        if op in (36, 54) and ((w >> 16) & 31) == 1:
            rs = (w >> 21) & 31
            if rs >= 14:
                saves.add(("r" if op == 36 else "f") + str(rs))
                if op == 36:
                    saved_g = max(saved_g, 32 - rs)
                else:
                    saved_f = max(saved_f, 32 - rs)
    acc = collections.defaultdict(lambda: dict(ld=0, st=0, addr=0, width=0, rows=[]))
    for k, r in enumerate(rows):
        w = r["w"]
        op = w >> 26
        if r["base"] == "stack" and op in LOAD_OPS | STORE_OPS:
            d = eq.s16(w & 0xFFFF)
            if d == 0 or d >= size:   # back chain, LR save
                continue
            if op in STORE_OPS and k < first_end and ((w >> 21) & 31) >= 14 and op in (36, 54):
                continue
            if op in LOAD_OPS and op in (32, 50) and ((w >> 21) & 31) >= 14 and k >= len(rows) - 40 \
                    and S.block_of[k] == len(S.blocks) - 1:
                continue
            a = acc[d]
            a["ld" if op in LOAD_OPS else "st"] += 1
            a["width"] = max(a["width"], dc.WIDTH.get(op, 4))
            a["rows"].append(k)
        elif r["ins"].name == "addi" and ((w >> 16) & 31) == 1 and r["rel"] is None and k > 0:
            d = eq.s16(w & 0xFFFF)
            if 0 < d < size:
                acc[d]["addr"] += 1
                acc[d]["rows"].append(k)
    saved_area = saved_g * 4 + saved_f * 8
    top = size - saved_area
    # objects: an address-taken start owns every direct access up to the next address-taken start (its members);
    # direct accesses below the first address-taken object are scalars (spills, conversion slots, locals)
    starts = sorted(d for d in acc if acc[d]["addr"])
    loads = [(d, acc[d]["width"]) for d in acc if acc[d]["ld"]]
    objs = []
    import bisect
    owner = {}
    for d in sorted(acc):
        i = bisect.bisect_right(starts, d) - 1
        if i >= 0 and not acc[d]["addr"]:
            owner[d] = starts[i]
    offs = sorted(d for d in acc if d not in owner)
    for idx, d in enumerate(offs):
        nxt = offs[idx + 1] if idx + 1 < len(offs) else top
        a = acc[d]
        ld, st, rows_ = a["ld"], a["st"], list(a["rows"])
        if a["addr"]:
            for m, o in owner.items():
                if o == d:
                    ld += acc[m]["ld"]
                    st += acc[m]["st"]
                    rows_ += acc[m]["rows"]
            ext = max(nxt - d, 1)
        else:
            ext = max(a["width"], 1)
            # a load anywhere inside the stored range reads it (fctiwz: stfd at d, lwz at d + 4)
            if not ld and any(d <= x < d + ext or x <= d < x + wx for x, wx in loads):
                ld = 1
        objs.append(dict(off=d, size=ext, gap=max(0, nxt - d - ext), ld=ld, st=st, addr=a["addr"], rows=rows_))
    return dict(size=size, saved_g=saved_g, saved_f=saved_f, top=top, objs=objs)


def pow2(n):
    p = 4
    while p < n:
        p *= 2
    return p


def loops_of(S):
    """Back edges: (header row, latch row, ctr loop, self-increments, size)."""
    out = []
    for k, r in enumerate(S.rows):
        w = r["w"]
        op = w >> 26
        if op not in (16, 18) or r["callee"] is not None or r["ins"].kind == "tail":
            continue
        li = (w & 0xFFFC) if op == 16 else (w & 0x03FFFFFC)
        if op == 16 and li & 0x8000:
            li -= 0x10000
        if op == 18 and li & 0x02000000:
            li -= 0x04000000
        if li > 0:
            continue
        h = k + li // 4
        if h < 0:
            continue
        ctr = op == 16 and not (((w >> 21) & 31) & 4)
        incs = []
        for q in range(h, k + 1):
            x = S.rows[q]
            xw = x["w"]
            if x["ins"].name == "addi" and ((xw >> 16) & 31) == ((xw >> 21) & 31) and (xw >> 16) & 31:
                incs.append(eq.s16(xw & 0xFFFF))
            elif (xw >> 26) in (33, 35, 41, 43, 49, 51, 37, 39, 45, 53, 55):   # update forms
                incs.append(eq.s16(xw & 0xFFFF))
        # entry guard: a conditional branch in the block before the header that skips past the latch
        guard = False
        grows = []
        for q in range(max(0, h - 6), h):
            x = S.rows[q]
            xw = x["w"]
            if (xw >> 26) == 16:
                t = q + eq.s16(xw & 0xFFFC) // 4
                if t > k:
                    guard = True
                    grows.append(q)
                    if q > 0 and S.rows[q - 1]["ins"].name in ("cmpi", "cmpli", "cmp", "cmpl"):
                        grows.append(q - 1)
        incrows = [q for q in range(h, k + 1) if S.rows[q]["ins"].name == "addi"
                   and ((S.rows[q]["w"] >> 16) & 31) == ((S.rows[q]["w"] >> 21) & 31) and (S.rows[q]["w"] >> 16) & 31]
        out.append(dict(h=h, latch=k, ctr=ctr, incs=incs, size=k - h + 1, guard=guard, grows=grows, incrows=incrows))
    return out


def call_list(S):
    return [(k, r["callee"] or ("<indirect>" if r["ins"].kind == "icall" else "?")) for k, r in enumerate(S.rows)
            if r["ins"].kind in ("call", "icall") and not SAVEREST.match(r["callee"] or "")]


SAVEREST = re.compile(r"_(save|rest)[gf]pr_\d+$")


ARG_R = {"r%d" % i for i in range(3, 11)}
ARG_F = {"f%d" % i for i in range(1, 9)}


def arg_setup(S, k):
    """Order of the last writes of argument registers before call row k (within its block): list of 'i'/'f'
    tags in issue order, and the argument rows."""
    b0 = S.blocks[S.block_of[k]][0]
    last = {}
    for q in range(b0, k):
        r = S.rows[q]
        if r["ins"].kind in ("call", "icall"):
            last = {}
            continue
        for sl, rn in r["defs"]:
            if rn in ARG_R or rn in ARG_F:
                last[rn] = q
    order = sorted(last.items(), key=lambda kv: kv[1])
    return [("f" if rn in ARG_F else "i") for rn, q in order], [q for rn, q in order]


def callee_body_tokens(objs, name):
    for e, an, amap in objs:
        f = e.func_by_name.get(name)
        if f is None or f.size == 0 or f.size > 4000:
            continue
        try:
            S = Side(e, f, an, amap)
        except Exception:
            return None
        return [r["tok"] for r in S.rows]
    return None


# ----------------------------------------------------------------------------------------------- hints

# (file, heading the search starts at or None). The full lever texts of docs/matching-notes.md moved into
# docs/matching-log.md on 2026-10-30 (subsections "From matching-notes.md, 2026-10-30: L..."); they are searched
# first so the quotes stay the full entries; the digest itself comes last.
DOCS = (("docs/matching-log.md", "## From matching-notes.md, 2026-10-30"), ("docs/effect-notes.md", None),
        ("docs/matching-notes.md", None))
_DOCLINES = {}


def doc_quote(phrase, repo=REPO):
    """(file, line, excerpt) of the first doc line containing phrase."""
    for fn, start in DOCS:
        if fn not in _DOCLINES:
            try:
                lines = open(os.path.join(repo, fn), encoding="utf-8").read().split("\n")
            except OSError:
                lines = []
            if start is not None:
                k = next((i for i, l in enumerate(lines) if l.startswith(start)), len(lines))
                lines = [""] * k + lines[k:]
            _DOCLINES[fn] = lines
        for i, l in enumerate(_DOCLINES[fn]):
            p = l.find(phrase)
            if p >= 0:
                s = max(0, p - 40)
                ex = l[s:p + 260].strip()
                if s > 0:
                    ex = "..." + ex
                if p + 260 < len(l):
                    ex += "..."
                return fn, i + 1, ex
    return None


# kind/sub -> [(lever, doc phrase)]; a phrase that is missing from the docs drops the quote, not the lever
HINTS = {
    "frame/size": [('scratch struct sized from the original frame', 'Scratch struct size'),
                ("map each original stack offset to an object by size class; a hole is the unused end of a real "
                    "object (longer array, FxProjSlot, FxPrim1)", "Stack slot order (GC/1.3.2)"),
                   ("effect bodies: table of hole -> construct", "Every \"hole\" is the unused part of a")],
    "frame/object": [("an object in another size class: the original's array or record is longer/shorter",
                      "Stack slot order (GC/1.3.2)"),
                     ("hole next to a projected point or prim header", "Dead one-vertex prim (tag 0x28)"),
                     ("frame larger than the locals explain: the struct type has more fields",
                      "A frame larger than the locals explain")],
    "frame/write-only": [("a write-only copy survives as an array element", "Write-only copy dropped"),
                         ("element address of a local held / copy stored but never read",
                          "Element address of a local held in a register")],
    "frame/saved": [('a local that becomes a backend temp (read through an int macro into a narrower local)', '`u8 x = (int)expr` makes `x` a backend temp'),
                ('one variable reused for a second job instead of a new local', 'Reuse the parameter as the working variable'),
                ("one more/less value kept in a callee-saved register: named temp versus direct expression",
                     "Named temp versus direct expression"),
                    ("a local initialised before a call lands callee-saved, assigned after it volatile",
                     "a local initialised before a call lands callee-saved")],
    "memory/reread": [('a value the target colours before the backend temps is the field read back', 'is an expression, not a named local:'),
                ("the original reads the field again at each use", "A struct field read again after every store"),
                      ("test the field, then read it again into the local", "Test the field, then read it again"),
                      ("a bit-field tested twice is read twice", "A bit-field tested twice")],
    "memory/oneload": [("the original loads once into a named temp", "Named temp versus direct expression"),
                       ("read the field where it is used, name it afterwards", "Read the field where it is used")],
    "memory/order": [('an explicit narrowing cast in a call argument gives a load an in-block successor', 'An explicit narrowing or same-width cast'),
                ('how the scheduler picks the next instruction', "How MWCC's scheduler picks the next instruction"),
                ('a value computed in one expression instead of two statements', 'computed in one expression'),
                ("statement order of the stores decides registers and schedule",
                      "The order of the stores in a run decides"),
                     ("constants in a run of stores are loaded once, in first-use order",
                      "Constants in a run of stores are loaded once"),
                     ("prim headers: tag before count_m1", "`tag` before `count_m1`"),
                     ("a value computed before a call but stored after the next one",
                      "A value computed before a call but stored after the next one")],
    "memory/indexed": [('test the element through the array, then take the pointer: `(base + i*K) + off`', '`g_sd->arr[i].field` tested first'),
                ("an index written at every use keeps lone `lhax` loads apart; a local index merges them",
                        "Expression versus local, three more cases"),
                       ("pool entry addressed from the work base: index the field, no block pointer",
                        "Pool entry addressed from the work base"),
                       ("walking pointer vs indexed array", "Walking pointer vs indexed array")],
    "memory/field": [("a field accessed on one side only (wrong or extra member access); check behav_check",
                      "**`python tools/behav_check.py`**")],
    "constants/placement": [('a loop-invariant value feeding an int argument is a block local inside the loop', 'A loop-invariant value that also feeds an `int` argument is a block local'),
                ("a constant created in another block: statement order / named local vs expression",
                             "Constants in a run of stores are loaded once"),
                            ("loop bound in its own variable", "Loop bound shares"),
                            ("ternary in the last argument evaluates the others before the branch",
                             "A ternary in the last argument")],
    "constants/remat": [('loop bound in its own variable or written `n * 4 + 1`', 'Loop bound shares'),
                ('prim headers: tag before count_m1', '`tag` before `count_m1`'),
                ("a constant held vs re-materialised: expression versus local",
                         "Expression versus local, three more cases"),
                        ("s32 vs int index: i + K not CSE'd across calls", "is an `s32` (long)")],
    "constants/magic": [("counter divided by a constant: write the index product", "Counter divided by a constant")],
    "arithmetic/operand-order-pool": [("constant multiply: the division form", "Division form"),
                                      ("reciprocal constant vs division keeps source order",
                                       "Pool order follows argument evaluation and the multiply form")],
    "arithmetic/operand-order-call": [("call result held in a named local first", "Commutative multiply with a call result"),
                                      ("call result second in a product", "Call result second in a product")],
    "arithmetic/operand-order": [("heavier operand goes right (multiply, call, ?: outweigh a variable)",
                                  "Operand order of commutative operators is a frontend weight rule"),
                                 ("`+` operand order in effect bodies", "`+`/sum operand order")],
    "arithmetic/reassoc": [('test the element through the array, then take the pointer: `(base + i*K) + off`', '`g_sd->arr[i].field` tested first'),
                ("sums regrouped against the source: write the chain in the original's order",
                            "Reassociation and chain order"),
                           ("a second definition stops substitution", "A second definition stops the frontend")],
    "arithmetic/mul-shift": [("index product vs walking pointer", "Derived induction variables"),
                             ("a stepped counter vs `i * K`", "Counter or induction variable")],
    "arithmetic/neg": [("`-x` vs `x * -1` / `(i * -0x4000) / 32`", "Progress tables `(i * -0x4000) / 32`")],
    "arithmetic/cntlzw": [("`!x`/`== 0` gives cntlzw, `x == NULL` adds neg; int ternary is branch-free",
                           "`!ptr` gives `cntlzw`")],
    "arithmetic/sign": [("signed vs unsigned: `u32` counter or field type, `s32` vs `int`",
                         "Counter divided by a constant"),
                        ("local types are a climb dimension", "Local types are a climb dimension too")],
    "arithmetic/extension": [('reading through an int macro into a narrower local', '`u8 x = (int)expr` makes `x` a backend temp'),
                ("narrow types: `u8` locals, callee's parameter type", "Callee bodies prove argument types"),
                             ("`lo = v & 0xFF` vs `(u8) v`", "`lo = v & 0xFF;` instead of `lo = (u8) v;`"),
                             ("a `u32` temp for a compared byte removes a clrlwi", "`u32` instead of `u8` for a compared"),
                             ("explicit narrowing cast in a call argument", "An explicit narrowing or same-width cast")],
    "arithmetic/compare-sign": [("a byte field compared twice wants a named `u32` temp",
                                 "A byte field compared twice wants a named `u32` temp"),
                                ("constant-first compare", "Compare against a constant")],
    "arithmetic/compare-order": [("a loaded byte kept in a u8 local before the compare", "A loaded byte kept in a `u8` local before the compare"),
                                 ("constant-first compare", "Compare against a constant"),
                                 ("`if (f)` vs `f != 0.0f` fcmpu operand order", "`if (f)` and `f != 0.0f` differ in `fcmpu` operand order")],
    "arithmetic/fma": [("products in named temporaries stay unfused", "products computed into named temporaries stay unfused")],
    "copies/extra-ours": [("a copy that won't coalesce: one variable for both values", "A copy that won't coalesce"),
                          ("`mask |= 1 << hi` vs `mask = 1 << hi`", "`mask |= 1 << hi;` on a mask"),
                          ("result variable with the callee's return type", "`extern const` lets loads move"),
                          ("result through a local of another type", "`mr r0,r3; mr rX,r0` after one call only")],
    "copies/missing-ours": [('`li rA,0; mr rB,rA`: both values are temps (induction products, split variables)', 'Constant CSE only targets temporaries'),
                ("a row offset counted beside i is the compiler's induction variable: write `i * K`", "is the compiler's own induction variable"),
                ('counters as products of the loop counter', 'has its counters written as products of the loop counter'),
                ("call result kept in a local before use", "A call result used as an argument straight away"),
                            ("reuse the parameter as the working variable", "Reuse the parameter as the working variable"),
                            ("an inlined helper's own pointer (`mr r3,rC; mr r5,r3`)", "is an inlined helper's own pointer")],
    "loops/unroll": [("identical statements as a loop MWCC unrolls / a loop the original unrolled",
                      "Unrolled loops and counter roles"),
                     ("loop shapes and trip counts", "Constant trip count 16/32"),
                     ("loop of identical statements", "Loop of identical statements")],
    "loops/count": [("a loop the compiler unrolled fully or a block that is really a loop", "Unrolled loops and counter roles"),
                    ("one-pass loops around a block", "for (m = 0; m < 1; m++)")],
    "loops/iv": [('two pointers walking one table are two loop counters', 'Two pointers walking one table in the target'),
                ("counter vs induction variable", "Counter or induction variable"),
                 ("index the array; let MWCC make the pointer", "Index the array; let MWCC make the pointer"),
                 ("derived induction variables: `y + i * K`", "Derived induction variables"),
                 ("one walking pointer per case", "One walking pointer per `switch` case")],
    "loops/guard": [("entry guard: `u32` vs `s32`/`int` counters", "Loop unrolled by 8 without entry guard"),
                    ("a `u32` counter drops the entry guard", "a `u32` counter drops the entry guard")],
    "loops/ctr": [("ctr loops: trip count known, `i != 20` vs `<`", "`i != 20` unrolls by ten")],
    "control/jumptable": [("switch vs compare chain", "**`switch`.**"),
                          ("small-range switch vs if/else chain", "A conditional branch followed by an unthreaded `b`")],
    "control/branchfree": [("ternary vs if/else (ECOND)", "a ternary assignment (`n = n > 9 ? 9 : n;`"),
                           ("`cond ? &x : 0` vs NULL", "`cond ? &x : 0` (int zero) compiles branch-free"),
                           ("int ternary of constants is branch-free, enum-typed branches", "An int ternary of constants is branchless")],
    "control/block-order": [("`||`/`&&` vs `!=` chains swap the block order", "swaps the block order"),
                            ("branch shapes", "**Branch shapes.**")],
    "control/returns": [("shared epilogue: wrap the body in an `if` instead of returning early",
                         "branches to a shared `li r3,0` epilogue"),
                        ("leftover branches mean a removed test", "Leftover branches mean a removed test")],
    "control/blocks": [("ternary vs if/else (the frontend's ECOND), branch shape follows the arms", 'a ternary assignment (`n = n > 9 ? 9 : n;`'),
                ("branch shapes: `||` chain, `goto` tails, rotated loops", "**Branch shapes.**"),
                       ("leftover branches mean a removed test", "Leftover branches mean a removed test")],
    "calls/args": [("mixed int/float prototypes: the callers show the order (console-only float-first view)",
                    "Mixed int/float prototypes: the callers show the order"),
                   ("argument evaluation order sets temp numbering", "argument evaluation order sets the numbering"),
                   ("ternary in the last argument", "A ternary in the last argument")],
    "calls/order": [("call order: statement order / argument evaluation is right to left",
                     "Arguments are evaluated right to left")],
    "calls/missing": [("a call on one side only: inline helper or a function the original inlined",
                       "**`static inline` helpers.**")],
    "inlining/helper": [("a repeated block that matches another function's body is that function inlined",
                         "A repeated block that matches another function's body is that function inlined"),
                        ("static inline helpers", "**`static inline` helpers.**"),
                        ("sound-driver loops are static inline helpers", "Sound-driver loops are `static inline` helpers")],
    "inlining/run": [("an inlined static helper (fresh `&g_map` mid-function)", "marks an inlined `static` helper"),
                     ("stand-in / dead copy of a stripped function", "**Stand-ins (fakematch policy).**")],
    "scheduling/only": [("type of a conditional expression's arms next to a call", "Try the type of each conditional expression's arms"),
                ("scheduling-only: permuter on small blocks, or a loop-carried tail as an inline helper",
                         "Scheduling-only diff, identical instructions"),
                        ("how the scheduler picks: an extra successor (narrowing cast in an argument)",
                         "How MWCC's scheduler picks the next instruction"),
                        ("explicit narrowing cast in a call argument", "An explicit narrowing or same-width cast")],
    "scheduling/constants": [("constants in a run of stores count down in creation order: move the statement", "In a run of stores, the constants' registers count down"),
                             ("constants of a store run are loaded once in first-use order", "Constants in a run of stores are loaded once"),
                             ("prim headers: tag before count_m1", "`tag` before `count_m1`"),
                             ("a loop-invariant value feeding an int argument is a block local inside the loop", "A loop-invariant value that also feeds an `int` argument is a block local")],
    "scheduling/conversion": [("fctiwz slots swapped: conversions written in the other order", "Two float-to-int conversions whose `fctiwz` temporaries"),
                              ("a conversion whose stack load should come later: its float operand as a named f32", "gets its float operand as a named `f32` first"),
                              ("int-to-float conversion slots are handed out in creation order", "int-to-float conversion slots are handed out in creation order")],
    "scheduling/u8": [("colour bytes: load into u8 locals first, store after", "Colour byte loads in the wrong order")],
    "scheduling/colour": [("writable colour statics (data_type pragma, only with the link)",
                           "Colour load kept behind an earlier field store")],
    "displacement/pool": [("pool order only: data layout / stand-in / template order, not code",
                           "**Pool anchor.**"),
                          ("a unit whose .rodata is shorter shifts every later pool displacement",
                           "A unit whose `.rodata` is shorter than the original's")],
    "displacement/field": [('test the element through the array, then take the pointer', '`g_sd->arr[i].field` tested first'),
                ('pointer to a sub-struct at a non-zero offset', 'Pointer to a sub-struct at a non-zero offset'),
                ("field displacement differs: struct layout or wrong member (behav_check ACC)",
                            "**`python tools/behav_check.py`**")],
    "displacement/rebased": [("test the element through the array, then take the pointer: `(base + i*K) + off`", "`g_sd->arr[i].field` tested first"),
                             ("pointer to a sub-struct at a non-zero offset (codegen temp)", "Pointer to a sub-struct at a non-zero offset"),
                             ("index the field, no block pointer", "Pool entry addressed from the work base"),
                             ("a struct-pointer local the original did not have: `a->monster[mon].field` at each use", "A struct-pointer local `v = &a->monster[i]` that the original did not have"),
                             ("pointer to the global, declared first", "Local pointer to the global, declared first")],
    "displacement/stack": [('two equal-size locals declared in the other order', 'Two equal-size locals declared in the other order'),
                ('fctiwz slots swapped: conversions written in the other order', 'Two float-to-int conversions whose `fctiwz` temporaries'),
                ('a conversion whose stack load should come later: its float operand as a named f32', 'gets its float operand as a named `f32` first'),
                ("stack offsets differ: object sizes or declaration order", "Stack slot order (GC/1.3.2)")],
}

_HINT_CACHE = {}


def hints_for(key, effect=False):
    if key in _HINT_CACHE:
        return _HINT_CACHE[key]
    out = []
    for lever, phrase in HINTS.get(key, []):
        q = doc_quote(phrase)
        out.append(dict(lever=lever, doc=("%s:%d" % (q[0], q[1])) if q else None, quote=q[2] if q else None))
    _HINT_CACHE[key] = out
    return out


# ----------------------------------------------------------------------------------------------- classifier


def diagnose(T, C, objs=None, effect=False):
    """Findings for orig T and ours C."""
    D = Diff(T, C)
    finds = []
    claimed_t, claimed_c = set(), set()

    crossT = {a: b for a, b in D.cross}
    crossC = {b: a for a, b in D.cross}

    def add(kind, sub, text, trows=(), crows=(), extra_ev=None, hkey=None, words=None):
        trows = [k for k in trows]
        crows = [k for k in crows]
        # words: unmatched instructions this finding explains (left over, or moved across blocks: a move counts once)
        if words is None:
            nw = len([k for k in trows if k not in claimed_t and (k in D.left_t or k in crossT)]) + \
                len([k for k in crows if k not in claimed_c and k in D.left_c])
            nw += len([k for k in crows if k not in claimed_c and k in crossC and crossC[k] not in trows])
        else:
            nw = words
        claimed_t.update(trows)
        claimed_c.update(crows)
        e = ev(T, trows, "orig") + ev(C, crows, "ours") + (extra_ev or [])
        finds.append(Finding(kind, sub, text, nw, e, hints_for(hkey or "%s/%s" % (kind, sub), effect)[:5]))

    nT, nC = len(T.rows), len(C.rows)

    # ---- frame
    fT, fC = frame_info(T), frame_info(C)
    if fT["size"] != fC["size"] or (fT["saved_g"], fT["saved_f"]) != (fC["saved_g"], fC["saved_f"]):
        dsz = fT["size"] - fC["size"]
        dg = fT["saved_g"] - fC["saved_g"]
        df = fT["saved_f"] - fC["saved_f"]
        local_t = fT["top"]
        local_c = fC["top"]
        txt = "frame 0x%x in orig, 0x%x in ours (%+d bytes)" % (fT["size"], fC["size"], dsz)
        if dg or df:
            txt += "; callee-saved GPR %d/%d, FPR %d/%d (orig/ours)" % (fT["saved_g"], fC["saved_g"],
                                                                      fT["saved_f"], fC["saved_f"])
        if local_t != local_c:
            txt += "; local area 0x%x vs 0x%x" % (local_t, local_c)
        add("frame", "size", txt, words=0, hkey="frame/size")
        if dg or df:
            add("frame", "saved", "orig keeps %+d GPR / %+d FPR more values in callee-saved registers" % (dg, df),
                words=0, hkey="frame/saved")
    # objects by size class
    oT = [o for o in fT["objs"] if o["addr"] or o["ld"] or o["st"]]
    oC = [o for o in fC["objs"] if o["addr"] or o["ld"] or o["st"]]
    sigT = [(pow2(o["size"]), bool(o["addr"])) for o in oT if o["addr"] or o["size"] > 8]
    sigC = [(pow2(o["size"]), bool(o["addr"])) for o in oC if o["addr"] or o["size"] > 8]
    if sigT != sigC and (oT or oC):
        sm = difflib.SequenceMatcher(None, sigT, sigC, autojunk=False)
        bigT = [o for o in oT if o["addr"] or o["size"] > 8]
        bigC = [o for o in oC if o["addr"] or o["size"] > 8]
        lines = []
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            for o in bigT[i1:i2]:
                lines.append("orig object at sp+%#x, about %#x bytes (class %d)%s" % (
                    o["off"], o["size"], pow2(o["size"]), ", address taken" if o["addr"] else ""))
            for o in bigC[j1:j2]:
                lines.append("ours object at sp+%#x, about %#x bytes (class %d)%s" % (
                    o["off"], o["size"], pow2(o["size"]), ", address taken" if o["addr"] else ""))
        if lines:
            nmiss = sum(i2 - i1 for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")
            nextra = sum(j2 - j1 for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")
            add("frame", "object", "stack objects differ by size class/order: %d orig-only, %d ours-only "
                "(orig missing in ours = a %s object)" % (nmiss, nextra, "bigger" if fT["size"] > fC["size"]
                                                           else "smaller/other"),
                words=0, extra_ev=lines[:8], hkey="frame/object")
    # holes in the original's direct-access area
    holes = [o for o in oT if o["gap"] >= 4 and not o["addr"]]
    holesC = [o for o in oC if o["gap"] >= 4 and not o["addr"]]
    if len(holes) != len(holesC) and fT["size"] != fC["size"]:
        add("frame", "object", "unused stack bytes after direct slots: orig %s; ours %s" % (
            ", ".join("%d at sp+%#x" % (o["gap"], o["off"] + o["size"]) for o in holes[:4]) or "none",
            ", ".join("%d at sp+%#x" % (o["gap"], o["off"] + o["size"]) for o in holesC[:4]) or "none"),
            words=0, hkey="frame/object")
    wT = [o for o in oT if o["st"] and not o["ld"] and not o["addr"]]
    wC = [o for o in oC if o["st"] and not o["ld"] and not o["addr"]]
    if len(wT) != len(wC):
        add("frame", "write-only", "stack stores never read back: orig %d (%s), ours %d (%s)" % (
            len(wT), ", ".join("sp+%#x" % o["off"] for o in wT[:4]), len(wC),
            ", ".join("sp+%#x" % o["off"] for o in wC[:4])),
            [o["rows"][0] for o in wT], [o["rows"][0] for o in wC], hkey="frame/write-only")

    # ---- calls
    cT, cC = call_list(T), call_list(C)
    nmT, nmC = [n for k, n in cT], [n for k, n in cC]
    if collections.Counter(nmT) != collections.Counter(nmC):
        onlyT = collections.Counter(nmT) - collections.Counter(nmC)
        onlyC = collections.Counter(nmC) - collections.Counter(nmT)
        # inlining: a callee on one side whose body resembles a run of the other side's extra instructions
        for side_only, other, other_left, label, okey in ((onlyC, T, D.t_left, "orig", "ours"),
                                                          (onlyT, C, D.c_left, "ours", "orig")):
            for nm, cnt in side_only.items():
                body = callee_body_tokens(objs or [], nm) if objs else None
                sim = 0.0
                if body and other_left:
                    run = [other.ptok(k) for k in other_left]
                    sim = msim(body[2:-3] if len(body) > 8 else body, run)
                rowsx = [k for k, n in (cC if label == "orig" else cT) if n == nm]
                if body and sim >= 0.35:
                    if label == "orig":
                        add("inlining", "helper", "ours calls %s where the original has its body inline "
                            "(%d extra orig instructions, %.0f%% like the callee): inline it (static inline "
                            "helper or written out)" % (nm, len(other_left), 100 * sim), D.t_left, rowsx,
                            hkey="inlining/helper")
                    else:
                        add("inlining", "helper", "the original calls %s where ours has its body inline "
                            "(%.0f%% like the callee): keep the call (not inline)" % (nm, 100 * sim),
                            rowsx, D.c_left, hkey="inlining/helper")
                else:
                    if label == "orig":
                        add("calls", "missing", "ours calls %s %dx more than the original" % (nm, cnt), (), rowsx,
                            hkey="calls/missing")
                    else:
                        add("calls", "missing", "the original calls %s %dx more than ours" % (nm, cnt), rowsx, (),
                            hkey="calls/missing")
    elif nmT != nmC:
        add("calls", "order", "same calls in another order: orig %s / ours %s" % (
            " ".join(nmT[:8]), " ".join(nmC[:8])), [k for k, n in cT], [k for k, n in cC], words=0,
            hkey="calls/order")
    # argument setup order for calls paired by name and occurrence
    occT, occC = collections.defaultdict(list), collections.defaultdict(list)
    for k, n in cT:
        occT[n].append(k)
    for k, n in cC:
        occC[n].append(k)
    argdiff = []
    for n in occT:
        for kt, kc in zip(occT[n], occC.get(n, [])):
            at, rt = arg_setup(T, kt)
            ac, rc = arg_setup(C, kc)
            if sorted(at) == sorted(ac) and at != ac and "f" in at and "i" in at:
                ft = sum(i for i, x in enumerate(at) if x == "f") / max(1, at.count("f"))
                fc = sum(i for i, x in enumerate(ac) if x == "f") / max(1, ac.count("f"))
                argdiff.append((n, kt, kc, "".join(at), "".join(ac), "float-first" if ft < fc else "int-first"))
    if argdiff:
        ff = sum(1 for x in argdiff if x[5] == "float-first")
        txt = "argument setup order differs at %d call(s) (%d: the original sets float arguments earlier = float-first " \
              "evaluation; %d: ints earlier)" % (len(argdiff), ff, len(argdiff) - ff)
        add("calls", "args", txt, words=0, extra_ev=["%s orig +%#x %s / ours +%#x %s" % (
            n, T.rows[kt]["off"], at, C.rows[kc]["off"], ac) for n, kt, kc, at, ac, _ in argdiff[:6]],
            hkey="calls/args")

    # ---- control flow
    jT, jC = len(T.jt), len(C.jt)
    bcT = [k for k, r in enumerate(T.rows) if (r["w"] >> 26) == 16]
    bcC = [k for k, r in enumerate(C.rows) if (r["w"] >> 26) == 16]
    if (jT > 0) != (jC > 0):
        add("control", "jumptable", "jump table in %s only (%s compiles a compare chain): switch vs if/else chain, "
            "or case set/density" % ("orig" if jT else "ours", "ours" if jT else "orig"),
            [k for k in D.t_left if (T.rows[k]["w"] >> 26) in (10, 11, 16)],
            [k for k in D.c_left if (C.rows[k]["w"] >> 26) in (10, 11, 16)], hkey="control/jumptable")
    bfT = sum(1 for r in T.rows if r["ins"].name in BRANCHFREE)
    bfC = sum(1 for r in C.rows if r["ins"].name in BRANCHFREE)
    if len(bcT) != len(bcC) and (bfT - bfC) * (len(bcT) - len(bcC)) < 0:
        side = "orig" if bfT > bfC else "ours"
        add("control", "branchfree", "%s is branch-free where the other side branches (%d vs %d conditional branches, "
            "%d vs %d branch-free ops orig/ours): ternary vs if/else" % (side, len(bcT), len(bcC), bfT, bfC),
            [k for k in D.t_left if T.rows[k]["ins"].name in BRANCHFREE or (T.rows[k]["w"] >> 26) == 16],
            [k for k in D.c_left if C.rows[k]["ins"].name in BRANCHFREE or (C.rows[k]["w"] >> 26) == 16],
            hkey="control/branchfree")
    retT = sum(1 for r in T.rows if r["ins"].kind == "ret")
    retC = sum(1 for r in C.rows if r["ins"].kind == "ret")
    if retT != retC:
        add("control", "returns", "returns: %d in orig, %d in ours (early return vs shared epilogue)" % (retT, retC),
            [k for k, r in enumerate(T.rows) if r["ins"].kind == "ret" and k in D.t_only_set],
            [k for k, r in enumerate(C.rows) if r["ins"].kind == "ret" and k in D.c_only_set], hkey="control/returns")
    if D.moved:
        add("control", "block-order", "%d block(s) laid out in another order (paired out of order)" % len(D.moved),
            words=0, extra_ev=["orig block +%#x ~ ours block +%#x" % (T.rows[T.blocks[a][0]]["off"],
                                                                      C.rows[C.blocks[b][0]]["off"])
                               for a, b in sorted(D.moved)[:6]], hkey="control/block-order")
    if len(T.blocks) != len(C.blocks):
        add("control", "blocks", "basic blocks: %d in orig, %d in ours" % (len(T.blocks), len(C.blocks)),
            [k for k in D.t_left if (T.rows[k]["w"] >> 26) in (16, 18) and T.rows[k]["callee"] is None],
            [k for k in D.c_left if (C.rows[k]["w"] >> 26) in (16, 18) and C.rows[k]["callee"] is None],
            hkey="control/blocks")

    # ---- loops
    lT, lC = loops_of(T), loops_of(C)
    if len(lT) != len(lC):
        add("loops", "count", "loops: %d in orig, %d in ours (a loop unrolled away, or a block that is a loop)" % (
            len(lT), len(lC)), [l["latch"] for l in lT if l["latch"] in D.t_only_set],
            [l["latch"] for l in lC if l["latch"] in D.c_only_set], hkey="loops/count")
    for a, b in zip(lT, lC):
        tag = "loop orig +%#x / ours +%#x" % (T.rows[a["h"]]["off"], C.rows[b["h"]]["off"])
        if a["size"] and b["size"] and (a["size"] >= 1.7 * b["size"] or b["size"] >= 1.7 * a["size"]):
            add("loops", "unroll", "%s: body %d vs %d instructions (unroll factor about %.1fx)" % (
                tag, a["size"], b["size"], a["size"] / float(b["size"])),
                range(a["h"], a["latch"] + 1), range(b["h"], b["latch"] + 1), words=abs(a["size"] - b["size"]),
                hkey="loops/unroll")
        elif a["ctr"] != b["ctr"]:
            add("loops", "ctr", "%s: counted (ctr/bdnz) loop in %s only" % (tag, "orig" if a["ctr"] else "ours"),
                [a["latch"]], [b["latch"]], hkey="loops/ctr")
        if a["guard"] != b["guard"]:
            add("loops", "guard", "%s: entry guard in %s only (u32 vs signed counter, or trip count known)" % (
                tag, "orig" if a["guard"] else "ours"),
                [q for q in a["grows"] if q in D.left_t], [q for q in b["grows"] if q in D.left_c], hkey="loops/guard")
        if len(a["incs"]) != len(b["incs"]) or sorted(a["incs"]) != sorted(b["incs"]):
            add("loops", "iv", "%s: induction steps orig %s, ours %s (pointer IV vs index/counter)" % (
                tag, sorted(a["incs"]), sorted(b["incs"])),
                [q for q in a["incrows"] if q in D.left_t], [q for q in b["incrows"] if q in D.left_c],
                hkey="loops/iv")

    # ---- copies
    cpT = [k for k in D.t_left if T.rows[k]["tok"][0] in ("mr", "fmr")]
    cpC = [k for k in D.c_left if C.rows[k]["tok"][0] in ("mr", "fmr")]

    def after_call(S, k):
        return k > 0 and S.rows[k - 1]["ins"].kind in ("call", "icall") or \
            (S.rows[k]["uses"] and S.prod[k].get(S.rows[k]["uses"][0][0]) != "E"
             and isinstance(S.prod[k].get(S.rows[k]["uses"][0][0]), int)
             and S.rows[S.prod[k][S.rows[k]["uses"][0][0]]]["ins"].kind in ("call", "icall"))
    if cpC:
        nac = sum(1 for k in cpC if after_call(C, k))
        add("copies", "extra-ours", "%d extra mr/fmr in ours (%d copy a call result)" % (len(cpC), nac), (), cpC,
            hkey="copies/extra-ours")
    if cpT:
        nac = sum(1 for k in cpT if after_call(T, k))
        add("copies", "missing-ours", "%d mr/fmr in the original that ours lacks (%d copy a call result)" % (
            len(cpT), nac), cpT, (), hkey="copies/missing-ours")

    # ---- constants
    kT = [k for k in D.t_left if is_const(T.rows[k])]
    kC = [k for k in D.c_left if is_const(C.rows[k])]
    crossk = [(a, b) for a, b in D.cross if is_const(T.rows[a])]
    if crossk:
        early = sum(1 for a, b in crossk if T.block_of[a] < C.block_of[b])
        add("constants", "placement", "%d constant(s) materialised in another block (%d earlier in the original)" % (
            len(crossk), early), [a for a, b in crossk], [b for a, b in crossk], hkey="constants/placement")
    magicT = any(r["ins"].name in ("mulhw", "mulhwu") for r in T.rows)
    magicC = any(r["ins"].name in ("mulhw", "mulhwu") for r in C.rows)
    if magicT != magicC:
        add("constants", "magic", "division by a constant (mulhw magic) in %s only" % ("orig" if magicT else "ours"),
            [k for k in D.t_left if T.rows[k]["ins"].name in ("mulhw", "mulhwu", "addis", "srawi")],
            [k for k in D.c_left if C.rows[k]["ins"].name in ("mulhw", "mulhwu", "addis", "srawi")],
            hkey="constants/magic")
    if kT or kC:
        vt = collections.Counter(T.ptok(k) for k in kT)
        vc = collections.Counter(C.ptok(k) for k in kC)
        add("constants", "remat", "constants loaded a different number of times: orig-only %d, ours-only %d "
            "(held in a register vs re-materialised, or a value written as expression vs local)" % (
                sum(vt.values()), sum(vc.values())), kT, kC, hkey="constants/remat")

    # ---- arithmetic
    def names(S, rows):
        return collections.Counter(S.rows[k]["ins"].name if S.rows[k]["ins"].name != "rlwinm" else
                                   rlw_kind(S.rows[k]) for k in rows if k not in (claimed_t if S is T else claimed_c))
    nt, nc = names(T, D.t_left), names(C, D.c_left)

    def pick(S, rows, nms):
        return [k for k in rows if (S.rows[k]["ins"].name in nms or rlw_kind(S.rows[k]) in nms)]
    pairs = [("mulli", "slwi", "mul-shift", "mulli vs shift (`i * K` vs a walking value / power of two)"),
             ("neg", "mulli", "neg", "neg vs mulli -1"),
             ("cntlzw", "xori", "cntlzw", "cntlzw vs xori (`!x`/`== 0` forms)"),
             ("addze", "srwi", "sign", "srawi/addze (signed division) vs srwi (unsigned)"),
             ("fmadds", "fmuls", "fma", "fused multiply-add vs separate multiply and add")]
    for a, b, sub, txt in pairs:
        if (nt[a] and nc[b]) or (nt[b] and nc[a]):
            add("arithmetic", sub, txt + ": orig %s %d/%d, ours %d/%d" % ("", nt[a], nt[b], nc[a], nc[b]),
                pick(T, D.t_left, (a, b, "srawi") if sub == "sign" else (a, b)),
                pick(C, D.c_left, (a, b, "srawi") if sub == "sign" else (a, b)))
    fma = {"fma29", "fma28", "fma30", "fma31"}
    if sum(nt[x] for x in fma) != sum(nc[x] for x in fma):
        add("arithmetic", "fma", "fused multiply-add count differs: orig %d, ours %d" % (
            sum(nt[x] for x in fma), sum(nc[x] for x in fma)),
            pick(T, D.t_left, fma | {"fmuls", "fadds", "fsubs"}), pick(C, D.c_left, fma | {"fmuls", "fadds", "fsubs"}))
    exts = ("ext8", "ext16", "extsh", "extsb")
    eT = pick(T, D.t_left, exts)
    eC = pick(C, D.c_left, exts)
    if eT or eC:
        add("arithmetic", "extension", "sign/zero extensions: %d orig-only, %d ours-only (%s)" % (
            len(eT), len(eC), ", ".join(sorted(set(rlw_kind(T.rows[k]) or T.rows[k]["ins"].name for k in eT) |
                                               set(rlw_kind(C.rows[k]) or C.rows[k]["ins"].name for k in eC)))),
            eT, eC)
    cmpT = collections.Counter(T.rows[k]["ins"].name for k in D.t_left if T.rows[k]["ins"].name in
                               ("cmp", "cmpl", "cmpi", "cmpli"))
    cmpC = collections.Counter(C.rows[k]["ins"].name for k in D.c_left if C.rows[k]["ins"].name in
                               ("cmp", "cmpl", "cmpi", "cmpli"))
    if (cmpT["cmp"] + cmpT["cmpi"] and cmpC["cmpl"] + cmpC["cmpli"]) or \
            (cmpT["cmpl"] + cmpT["cmpli"] and cmpC["cmp"] + cmpC["cmpi"]):
        add("arithmetic", "compare-sign", "signed vs unsigned compare: orig %s, ours %s" % (dict(cmpT), dict(cmpC)),
            pick(T, D.t_left, ("cmp", "cmpl", "cmpi", "cmpli")), pick(C, D.c_left, ("cmp", "cmpl", "cmpi", "cmpli")))
    # operand order of commutative ops in paired rows (same token): compare producer kinds per operand
    oo = collections.defaultdict(list)
    for kt, kc in D.match.items():
        r = T.rows[kt]
        nm = r["ins"].name
        if nm not in COMM:
            continue
        ints = [sl for sl, rn in r["uses"] if isinstance(sl, int)]
        ints_c = [sl for sl, rn in C.rows[kc]["uses"] if isinstance(sl, int)]
        if len(ints) != 2 or ints != ints_c:
            continue
        pt = [T.pkind(kt, sl) for sl in ints]
        pc = [C.pkind(kc, sl) for sl in ints]
        if pt != pc and pt == pc[::-1]:
            if "call" in pt:
                sub = "operand-order-call"
            elif any(x == "load:pool" for x in pt):
                sub = "operand-order-pool"
            elif nm == "add" and "add" in pt:
                sub = "reassoc"
            else:
                sub = "operand-order"
            oo[sub].append((kt, kc, nm, pt))
    # compares with their operands the other way round (the branch condition is then inverted)
    co = []
    for kt, kc in D.match.items():
        nm = T.rows[kt]["ins"].name
        if nm not in ("cmp", "cmpl", "fcmp0", "fcmp32"):
            continue
        ints = [sl for sl, rn in T.rows[kt]["uses"] if isinstance(sl, int)]
        if len(ints) != 2:
            continue
        pt = [T.pkind(kt, sl) for sl in ints]
        pc = [C.pkind(kc, sl) for sl in ints]
        if pt != pc and pt == pc[::-1]:
            co.append((kt, kc, nm, pt))
    if co:
        add("arithmetic", "compare-order", "%d compare(s) with the operands swapped (orig %s)" % (
            len(co), "; ".join("%s(%s)" % (x[2], ", ".join(x[3])) for x in co[:3])),
            [x[0] for x in co], [x[1] for x in co], words=len(co))
    # dataflow of paired arithmetic: the same instruction computing from other producers (association, an offset
    # added at another step, a base folded in another order)
    swapped = set(x[0] for lst in oo.values() for x in lst) | set(x[0] for x in co)
    # compared per paired block as a multiset of (instruction, producers), so two like instructions issued in the
    # other order (two pointer increments) do not count
    ARN = ("add", "addi", "addis", "subf", "fadds", "fsubs", "mullw", "fmuls", "fmadds", "or")

    def dsig(S, k):
        sl = [x for x, rn in S.rows[k]["uses"] if isinstance(x, int)]
        return (S.rows[k]["tok"], tuple(sorted(map(repr, (S.src_tok(k, x) for x in sl)))))
    dfl = []
    byblk = collections.defaultdict(lambda: ([], []))
    for kt, kc in D.match.items():
        if kt in swapped or T.rows[kt]["ins"].name not in ARN:
            continue
        byblk[T.block_of[kt]][0].append(kt)
        byblk[T.block_of[kt]][1].append(kc)
    for tb, (ts, cs) in byblk.items():
        st = collections.Counter(dsig(T, k) for k in ts)
        sc = collections.Counter(dsig(C, k) for k in cs)
        if st == sc:
            continue
        extra_t = st - sc
        extra_c = sc - st
        for kt, kc in zip(ts, cs):
            a, b = dsig(T, kt), dsig(C, kc)
            if extra_t.get(a, 0) > 0 and extra_c.get(b, 0) > 0:
                extra_t[a] -= 1
                extra_c[b] -= 1
                dfl.append((kt, kc))
    if dfl:
        def pn(S, k):
            out = []
            for sl, rn in S.rows[k]["uses"]:
                if not isinstance(sl, int):
                    continue
                t = S.src_tok(k, sl)
                if t[0] == "E":
                    out.append("entry " + t[1])
                elif t[0] == "call":
                    out.append("call " + str(t[1]))
                else:
                    out.append(t[0] + ("" if len(t) < 5 or t[4] is None else " %#x" % t[4]))
            return "(" + ", ".join(out) + ")"
        add("arithmetic", "reassoc", "%d paired add/multiply instruction(s) compute from other producers (sums or "
            "products associated differently, an offset or base added at another step)" % len(dfl),
            [a for a, b in dfl], [b for a, b in dfl], words=len(dfl),
            extra_ev=["+%#x %s: orig reads %s, ours %s" % (T.rows[a]["off"], T.rows[a]["ins"].name, pn(T, a), pn(C, b))
                      for a, b in dfl[:4]])
        df_words = len(dfl) + len(swapped)
    else:
        df_words = len(swapped)
    for sub, lst in oo.items():
        add("arithmetic", sub, "%d %s operand(s) swapped (orig reads %s)" % (
            len(lst), "/".join(sorted(set(x[2] for x in lst))),
            "; ".join("%s(%s)" % (x[2], ", ".join(x[3])) for x in lst[:3])),
            [x[0] for x in lst], [x[1] for x in lst], words=len(lst))
    # replaced add chains with other producers: reassociation (adds on both sides differ in operands)
    adT = [k for k in D.t_left if T.rows[k]["ins"].name in ("add", "addi") and k not in claimed_t]
    adC = [k for k in D.c_left if C.rows[k]["ins"].name in ("add", "addi") and k not in claimed_c]
    if adT and adC and abs(len(adT) - len(adC)) <= max(len(adT), len(adC)) // 2 + 1 and len(adT) + len(adC) >= 2:
        add("arithmetic", "reassoc", "%d/%d add/addi differ (orig/ours): sums grouped differently, an offset folded "
            "into another add, or a constant added at another point" % (len(adT), len(adC)), adT, adC)

    # ---- memory
    def fieldkey(S, k):
        r = S.rows[k]
        w = r["w"]
        return (r["ins"].name, r["base"], eq.s16(w & 0xFFFF) if r["base"] != "stack" else None)
    ldT = collections.Counter(fieldkey(T, k) for k, r in enumerate(T.rows) if is_load(r) and r["base"] == "field")
    ldC = collections.Counter(fieldkey(C, k) for k, r in enumerate(C.rows) if is_load(r) and r["base"] == "field")
    more_t = [k for k in D.t_left if is_load(T.rows[k]) and T.rows[k]["base"] == "field"
              and ldT[fieldkey(T, k)] > ldC.get(fieldkey(T, k), 0) > 0]
    more_c = [k for k in D.c_left if is_load(C.rows[k]) and C.rows[k]["base"] == "field"
              and ldC[fieldkey(C, k)] > ldT.get(fieldkey(C, k), 0) > 0]
    if more_t:
        add("memory", "reread", "the original loads %d field(s) again where ours keeps the value (%s)" % (
            len(more_t), ", ".join(sorted(set("%s %#x" % (fieldkey(T, k)[0], fieldkey(T, k)[2] or 0) for k in more_t))[:4])),
            more_t, (), hkey="memory/reread")
    if more_c:
        add("memory", "oneload", "ours loads %d field(s) again where the original keeps one load (%s)" % (
            len(more_c), ", ".join(sorted(set("%s %#x" % (fieldkey(C, k)[0], fieldkey(C, k)[2] or 0) for k in more_c))[:4])),
            (), more_c, hkey="memory/oneload")
    # the same access at another displacement in a paired block: a field offset that differs
    bpair = {tb: cb for tb, cb in D.pairs if tb is not None and cb is not None}
    cand = collections.defaultdict(list)
    for k in D.t_left:
        r = T.rows[k]
        if (is_load(r) or is_store(r)) and r["base"] == "field" and k not in claimed_t:
            cand[(bpair.get(T.block_of[k]), r["ins"].name)].append(k)
    fd = []
    for k in D.c_left:
        r = C.rows[k]
        if (is_load(r) or is_store(r)) and r["base"] == "field" and k not in claimed_c:
            lst = cand.get((C.block_of[k], r["ins"].name))
            if lst:
                fd.append((lst.pop(0), k))
    deltas = collections.Counter(T.rows[a]["disp"] - C.rows[b]["disp"] for a, b in fd)
    reb = [(a, b) for a, b in fd if deltas[T.rows[a]["disp"] - C.rows[b]["disp"]] >= 2]
    if reb:
        dd = collections.Counter(T.rows[a]["disp"] - C.rows[b]["disp"] for a, b in reb)
        add("displacement", "rebased", "%d field access(es) whose displacement differs by a constant (%s): one side folds "
            "a member offset into a pointer (a pointer to a sub-struct or element), the other adds it per access" % (
                len(reb), ", ".join("%+#x x%d" % kv for kv in dd.most_common(3))),
            [a for a, b in reb], [b for a, b in reb], hkey="displacement/rebased")
        fd = [x for x in fd if x not in set(reb)]
    if fd:
        add("displacement", "field", "%d load/store(s) at another field displacement in paired blocks (orig %s / ours "
            "%s): another member, struct layout or a pointer to a sub-struct" % (
                len(fd), ",".join("%#x" % T.rows[a]["disp"] for a, b in fd[:4]),
                ",".join("%#x" % C.rows[b]["disp"] for a, b in fd[:4])),
            [a for a, b in fd], [b for a, b in fd], hkey="displacement/field")
    only_t = [k for k in D.t_left if (is_load(T.rows[k]) or is_store(T.rows[k])) and T.rows[k]["base"] == "field"
              and k not in claimed_t]
    only_c = [k for k in D.c_left if (is_load(C.rows[k]) or is_store(C.rows[k])) and C.rows[k]["base"] == "field"
              and k not in claimed_c]
    if only_t or only_c:
        add("memory", "field", "field loads/stores on one side only: %d orig, %d ours (another member, another access "
            "width, or a struct copy word-wise vs byte-wise)" % (len(only_t), len(only_c)), only_t, only_c,
            hkey="memory/field")
    # memory order and scheduling in permuted blocks
    mo, so = [], []
    for tb, cb in D.sched_blocks:
        ta, tz = T.blocks[tb]
        ca, cz = C.blocks[cb]
        memt = [T.ptok(k) for k in range(ta, tz) if is_load(T.rows[k]) or is_store(T.rows[k])
                or T.rows[k]["ins"].kind in ("call", "icall")]
        memc = [C.ptok(k) for k in range(ca, cz) if is_load(C.rows[k]) or is_store(C.rows[k])
                or C.rows[k]["ins"].kind in ("call", "icall")]
        moved_t = [k for k in range(ta, tz) if D.match.get(k) is not None and D.match[k] - ca != k - ta]
        (mo if memt != memc else so).append((tb, cb, moved_t))
    # instructions issued at another place inside a paired block that also differs otherwise
    ib_mem = [(a, b) for a, b in D.inblock if is_load(T.rows[a]) or is_store(T.rows[a])
              or T.rows[a]["ins"].kind in ("call", "icall")]
    ib_oth = [(a, b) for a, b in D.inblock if (a, b) not in set(ib_mem)]
    lbz_order = False
    for tb, cb, mv in mo:
        ta, tz = T.blocks[tb]
        if sum(1 for k in range(ta, tz) if T.rows[k]["ins"].name in ("lbz", "stb")) >= 4:
            lbz_order = True
    if mo or ib_mem:
        rows_t = [k for x in mo for k in x[2]] + [a for a, b in ib_mem]
        rows_c = [D.match[k] for k in rows_t if k in D.match] + [b for a, b in ib_mem]
        add("memory", "order", "load/store order differs: %d block(s) with the same instructions in another order, "
            "%d load/store/call issued at another place in a block that also differs" % (len(mo), len(ib_mem)),
            rows_t, rows_c, words=0, hkey="memory/order")
        finds[-1].order = len(rows_t)
        if lbz_order and effect:
            finds[-1].hints = finds[-1].hints + hints_for("scheduling/u8") + hints_for("scheduling/colour")
    if so or ib_oth:
        pairs_ = [(k, D.match[k]) for x in so for k in x[2] if k in D.match] + list(ib_oth)
        constish = lambda r: (is_const(r) or (r["ins"].name == "rlwinm" and len(r["uses"]) == 1)  # noqa: E731
                              or (r["ins"].name in ("addi", "addis") and r["base"] is None and r["rel"] is not None))
        conv = [p for p in pairs_ if T.rows[p[0]]["ins"].name in ("fctiwz", "fctiw", "frsp")
                or (T.rows[p[0]]["base"] == "stack" and (is_load(T.rows[p[0]]) or is_store(T.rows[p[0]])))]
        cst = [p for p in pairs_ if constish(T.rows[p[0]]) and p not in conv]
        rest = [p for p in pairs_ if p not in conv and p not in cst]
        if cst:
            add("scheduling", "constants", "%d constant/mask instruction(s) issued at another point of a block "
                "(creation order of constants and loop invariants)" % len(cst),
                [a for a, b in cst], [b for a, b in cst], words=0, hkey="scheduling/constants")
            finds[-1].order = len(cst)
        if conv:
            add("scheduling", "conversion", "%d int/float conversion or stack-slot instruction(s) issued in another "
                "order" % len(conv), [a for a, b in conv], [b for a, b in conv], words=0,
                hkey="scheduling/conversion")
            finds[-1].order = len(conv)
        if rest:
            add("scheduling", "only", "%d instruction(s) issued in another order inside a block (%d permuted block(s); "
                "no load/store moved)" % (len(rest), len(so)),
                [a for a, b in rest], [b for a, b in rest], words=0, hkey="scheduling/only")
            finds[-1].order = len(rest)

    # ---- displacements of paired rows
    pool_d, field_d, stack_d = [], [], []
    for kt, kc in D.match.items():
        a, b = T.rows[kt], C.rows[kc]
        if a["disp"] is None or b["disp"] is None or a["disp"] == b["disp"]:
            continue
        bk = a["base"]
        (pool_d if bk in ("pool", "data") else stack_d if bk in ("stack",) else field_d).append((kt, kc))
    if stack_d:
        add("displacement", "stack", "%d stack offset(s) differ in paired instructions (frame layout)" % len(stack_d),
            [x[0] for x in stack_d], [x[1] for x in stack_d], words=0)
    if pool_d:
        add("displacement", "pool", "%d pool displacement(s) differ (same constants elsewhere in the pool: data "
            "layout, not code)" % len(pool_d), [x[0] for x in pool_d], [x[1] for x in pool_d], words=0)

    # ---- cross-block moves of non-constant instructions: scheduling across blocks / code motion
    crossx = [(a, b) for a, b in D.cross if a not in claimed_t]
    if crossx:
        loads = sum(1 for a, b in crossx if is_load(T.rows[a]))
        add("scheduling", "across", "%d instruction(s) placed in another block (%d loads): hoisted/sunk code, "
            "statement placement" % (len(crossx), loads), [a for a, b in crossx], [b for a, b in crossx],
            hkey="memory/order" if loads else "constants/placement")

    # ---- pool and data addressing: an anchor (lis/addi of the section's first object plus displacements) on one
    # side, per-symbol addressing on the other, or pool loads through another base
    def anchorish(S, k):
        r = S.rows[k]
        nm = r["ins"].name
        if nm in ("addi", "addis") and r["rel"] is not None and S.e.syms[r["rel"][1]].shndx != S.e.text:
            return True
        if (is_load(r) or is_store(r)) and (r["base"] in ("pool", "data") or
                                            (r["rel"] is not None and S.e.syms[r["rel"][1]].shndx != S.e.text)):
            return True
        return False
    anT = [k for k in D.t_left if k not in claimed_t and anchorish(T, k)]
    anC = [k for k in D.c_left if k not in claimed_c and anchorish(C, k)]
    if anT or anC:
        aT = sum(1 for k in anT if T.rows[k]["ins"].name in ("addi", "addis"))
        aC = sum(1 for k in anC if C.rows[k]["ins"].name in ("addi", "addis"))
        add("displacement", "anchor", "pool/data addressing differs: %d/%d anchor formations, %d/%d loads or stores "
            "(orig/ours): one anchor plus displacements vs one symbol per object (definition order, extern vs defined, "
            "how many objects of the section the function uses)" % (aT, aC, len(anT) - aT, len(anC) - aC), anT, anC,
            hkey="displacement/pool")
    # ---- stack traffic: callee-saved saves/restores and spills
    def stackish(S, k):
        r = S.rows[k]
        if (r["w"] >> 26) in (46, 47) and ((r["w"] >> 16) & 31) == 1:
            return True
        return r["base"] == "stack" and (is_load(r) or is_store(r) or (r["w"] >> 26) in (56, 57, 60, 61))

    def saveish(S, k):
        r = S.rows[k]
        w = r["w"]
        op = w >> 26
        if op in (56, 57, 60, 61, 46, 47):
            return True
        rs = (w >> 21) & 31
        return op in (36, 32, 54, 50) and rs >= 14 and (S.block_of[k] == 0 or S.block_of[k] == len(S.blocks) - 1)
    svT = [k for k in D.t_left if k not in claimed_t and ((stackish(T, k) and saveish(T, k))
                                                            or SAVEREST.match(T.rows[k]["callee"] or ""))]
    svC = [k for k in D.c_left if k not in claimed_c and ((stackish(C, k) and saveish(C, k))
                                                            or SAVEREST.match(C.rows[k]["callee"] or ""))]
    if svT or svC:
        add("frame", "saved", "callee-saved register saves/restores: %d orig-only, %d ours-only (another number of "
            "values kept across calls)" % (len(svT), len(svC)), svT, svC, hkey="frame/saved")
    spT = [k for k in D.t_left if k not in claimed_t and stackish(T, k)]
    spC = [k for k in D.c_left if k not in claimed_c and stackish(C, k)]
    if spT or spC:
        add("frame", "spill", "stack loads/stores (spills, stack copies, conversion slots): %d orig-only, %d ours-only "
            "(%s has more values live than registers, or keeps a copy in the frame)" % (
                len(spT), len(spC), "ours" if len(spC) > len(spT) else "orig"), spT, spC, hkey="frame/write-only")
    # ---- conditional branches with another condition in paired blocks: inverted test / swapped arms
    brT = [k for k in D.t_left if k not in claimed_t and (T.rows[k]["w"] >> 26) == 16]
    brC = [k for k in D.c_left if k not in claimed_c and (C.rows[k]["w"] >> 26) == 16]
    bpT = collections.defaultdict(list)
    for k in brT:
        bpT[bpair.get(T.block_of[k])].append(k)
    inv = []
    for k in brC:
        lst = bpT.get(C.block_of[k])
        if lst:
            inv.append((lst.pop(0), k))
    if inv:
        add("control", "condition", "%d conditional branch(es) test another condition in paired blocks (inverted test: "
            "`==` vs `!=`, `||` vs `&&` chain, arms swapped, signedness)" % len(inv),
            [a for a, b in inv], [b for a, b in inv], hkey="control/block-order")
    # ---- indexed addressing: x-form loads/stores and the addi/add that build their index on one side
    XN = set(dc.X_LOAD.values()) | set(dc.X_STORE.values())

    def xrows(S, left, claimed):
        out = [k for k in left if k not in claimed and S.rows[k]["ins"].name in XN]
        feed = set()
        for k in out:
            for sl, p in S.prod[k].items():
                if isinstance(p, int) and p in left and S.rows[p]["ins"].name in ("addi", "add", "mulli", "rlwinm"):
                    feed.add(p)
        return out + sorted(feed - set(out) - claimed)
    xT, xC = xrows(T, D.left_t, claimed_t), xrows(C, D.left_c, claimed_c)
    if xT or xC:
        add("memory", "indexed", "indexed (x-form) addressing differs: %d orig-only, %d ours-only rows (an index or "
            "offset folded into a base register vs added at each access)" % (len(xT), len(xC)), xT, xC,
            hkey="memory/indexed")
    # ---- compare idioms: a compare and branch on one side, branch-free arithmetic on the other
    cfT = [k for k in D.t_left if k not in claimed_t and T.rows[k]["ins"].name in ("cmp", "cmpl", "cmpi", "cmpli")]
    cfC = [k for k in D.c_left if k not in claimed_c and C.rows[k]["ins"].name in ("cmp", "cmpl", "cmpi", "cmpli")]
    bfx = BRANCHFREE | {"nor", "and", "subf", "or", "addis"}
    bT = [k for k in D.t_left if k not in claimed_t and T.rows[k]["ins"].name in bfx]
    bC = [k for k in D.c_left if k not in claimed_c and C.rows[k]["ins"].name in bfx]
    if (cfT and bC and len(cfC) < len(cfT)) or (cfC and bT and len(cfT) < len(cfC)):
        add("control", "branchfree", "compare idiom differs: compares orig %d / ours %d, branch-free arithmetic orig "
            "%d / ours %d (`== K` as addis+cmplwi, a ternary vs if/else, `!x` vs `x == 0`)" % (
                len(cfT), len(cfC), len(bT), len(bC)), cfT + bT, cfC + bC, hkey="control/branchfree")
    # ---- remainder
    rt = [k for k in D.t_left if k not in claimed_t]
    rcs = [k for k in D.c_left if k not in claimed_c]
    if rt or rcs:
        nmT = collections.Counter(T.rows[k]["ins"].name for k in rt)
        nmC = collections.Counter(C.rows[k]["ins"].name for k in rcs)
        add("other", "unexplained", "%d orig-only and %d ours-only instructions not classified (orig %s; ours %s)" % (
            len(rt), len(rcs), dict(nmT.most_common(5)), dict(nmC.most_common(5))), rt, rcs, hkey="none")

    # a cross-block move counts once; paired instructions that compute from other producers count too
    struct_words = len(D.t_left) + len(D.c_left) + len(D.cross) + df_words
    # one finding per kind/sub
    merged = collections.OrderedDict()
    for f in finds:
        k = (f.kind, f.sub)
        if k not in merged:
            merged[k] = f
            continue
        g = merged[k]
        g.text += "; " + f.text
        g.words += f.words
        g.order += f.order
        g.evid = (g.evid + f.evid)[:16]
        if not g.hints:
            g.hints = f.hints
    finds = list(merged.values())
    sched_words = sum(len(x[2]) for x in mo + so) + len(D.inblock)
    res = dict(orig_insns=nT, ours_insns=nC, blocks=[len(T.blocks), len(C.blocks)],
               struct_words=struct_words, order_words=sched_words,
               frame=[fT["size"], fC["size"]],
               equal_blocks=D.equal_blocks, paired_blocks=sum(1 for p in D.pairs if None not in p),
               findings=finds)
    kinds = collections.Counter()
    orders = collections.Counter()
    for f in finds:
        kinds["%s/%s" % (f.kind, f.sub)] += max(f.words, 0)
        orders["%s/%s" % (f.kind, f.sub)] += f.order
    # primary kind: most structural words; then most order words; zero-word notes (frame, call arguments, block
    # order, pool) only when nothing else
    prim = [k for k, v in kinds.most_common() if v > 0 and not k.startswith("other/")]
    if not prim:
        prim = [k for k, v in orders.most_common() if v > 0]
    if not prim:
        prim = [("%s/%s" % (f.kind, f.sub)) for f in finds if f.kind != "other" and
                (f.kind, f.sub) not in (("displacement", "pool"), ("displacement", "stack"))]
    if not prim:
        prim = [("%s/%s" % (f.kind, f.sub)) for f in finds if not f.kind == "other"]
    if not prim and finds:
        prim = ["other/unexplained"]
    res["primary"] = prim[0] if prim else ("register-only" if struct_words == 0 and not sched_words else "none")
    res["kinds"] = sorted(set("%s/%s" % (f.kind, f.sub) for f in finds))
    return res


# ----------------------------------------------------------------------------------------------- driver


def masked_hash(e, f):
    b = e.sec_bytes(e.text)[f.value:f.value + f.size]
    words = list(struct.unpack(">%dI" % (len(b) // 4), b))
    rels = e.relocs.get(e.text, {})
    keys = []
    for off in sorted(o for o in rels if f.value <= o < f.value + f.size):
        t, si, add = rels[off]
        k = (off - f.value) // 4
        words[k] &= {10: ~0x03FFFFFC, 11: ~0xFFFC, 109: ~0x1FFFFF}.get(t, ~0xFFFF if t in (3, 4, 5, 6) else ~0)
        keys.append((k, t))
    h = hashlib.sha1(struct.pack(">%dI" % len(words), *words) + repr(keys).encode())
    return h.hexdigest()[:16]


def group_key(e, f):
    """t4.py's grouping key (masked words with every D-form displacement masked, relocation kinds)."""
    b = e.sec_bytes(e.text)[f.value:f.value + f.size]
    words = list(struct.unpack(">%dI" % (len(b) // 4), b))
    rels = e.relocs.get(e.text, {})
    keys = []
    for off in sorted(o for o in rels if f.value <= o < f.value + f.size):
        t, si, add = rels[off]
        k = (off - f.value) // 4
        words[k] &= {10: ~0x03FFFFFC, 11: ~0xFFFC, 109: ~0x1FFFFF}.get(t, ~0xFFFF if t in (3, 4, 5, 6) else ~0)
        s = e.syms[si]
        nm = s.name
        if not nm or re.match(r"^(@\d+|@etb_.*|@eti_.*|\.\.\..*|.*\$\d+|jumptable_.*|gap_.*|lbl_.*|\..*)$", nm) \
                or s.type == 3:
            nm = "~"
        elif s.shndx == e.text:
            nm = "F"
        keys.append((k, t, nm))
    words = [(w & ~0xFFFF) if 32 <= (w >> 26) <= 61 else w for w in words]
    h = hashlib.sha1(struct.pack(">%dI" % len(words), *words) + repr(keys).encode())
    return h.hexdigest()[:16]


class Unit:
    def __init__(self, build, name):
        self.name = name
        self.tp, self.cp, self.ismod = bc.unit_paths(build, name)
        self.T, self.C = eq.Elf(self.tp), eq.Elf(self.cp)
        self.t0, self.c0 = self.T.text, self.C.text

    def funcs(self, name):
        T, C = self.T, self.C
        bc.use_section(T, self.t0)
        bc.use_section(C, self.c0)
        for X in (T, C):
            if name not in X.func_by_name:
                sh = bc.code_section_of(X, name)
                if sh is not None:
                    bc.use_section(X, sh)
        return bc.find_cf(T, C, name)


def run_one(u, name, amap):
    tf, cf = u.funcs(name)
    if tf is None or cf is None:
        return None, None, None
    at, ac = eq.Analyzer(u.T, u.C, u.T), eq.Analyzer(u.C, u.T, u.T)
    T = Side(u.T, tf, at, amap)
    C = Side(u.C, cf, ac, amap)
    objs = [(u.C, ac, amap), (u.T, at, amap)]
    res = diagnose(T, C, objs, effect=u.ismod)
    return res, masked_hash(u.T, tf), masked_hash(u.C, cf)


def md_of(job, res, defuse):
    L = ["# %s %s: structural diagnosis" % (job["unit"], job["func"]), ""]
    L.append("Fuzzy %.2f%%; instructions %d orig / %d ours; blocks %d / %d (%d paired, %d identical); "
             "frame 0x%x / 0x%x; defuse_check %s." % (
                 job.get("fuzzy", 0), res["orig_insns"], res["ours_insns"], res["blocks"][0], res["blocks"][1],
                 res["paired_blocks"], res["equal_blocks"], res["frame"][0], res["frame"][1], defuse or "?"))
    L.append("")
    L.append("**Structural words %d** (instructions with no counterpart; a move across blocks counts once), "
             "order words %d (instructions of permuted blocks). Primary kind: **%s**." % (
                 res["struct_words"], res["order_words"], res["primary"]))
    if len(job.get("instances", [])) > 1:
        L.append("")
        L.append("Instances (same masked body): " + ", ".join("%s %s" % (a, b) for a, b in job["instances"]))
    L.append("")
    if not res["findings"]:
        L.append("No structural difference: the function differs in registers only (see summary.md).")
    for f in res["findings"]:
        if isinstance(f, dict):
            fd = f
        else:
            fd = f.as_json()
        L.append("## %s / %s (%d words)" % (fd["kind"], fd["sub"], fd["words"]))
        L.append("")
        L.append(fd["text"])
        if fd["evidence"]:
            L.append("")
            L.append("```")
            L += fd["evidence"]
            L.append("```")
        for h in fd["hints"]:
            L.append("- lever: %s%s" % (h["lever"], (" (`%s`)" % h["doc"]) if h["doc"] else ""))
            if h["quote"]:
                L.append("  > %s" % h["quote"].replace("\n", " "))
        L.append("")
    return "\n".join(L) + "\n"


def load_report(build):
    return json.load(open(os.path.join(build, "report.json")))


def read_defuse(build):
    path = os.path.join(build, "defuse_sd.tsv")
    if not os.path.exists(path) or os.path.getmtime(path) < os.path.getmtime(os.path.join(build, "report.json")):
        import subprocess
        subprocess.run([sys.executable, os.path.join(REPO, "tools", "defuse_check.py"), "--no-detail", "--tsv", path,
                        "--build", build], cwd=REPO, capture_output=True)
    res = {}
    if os.path.exists(path):
        for l in open(path):
            p = l.rstrip("\n").split("\t")
            if len(p) >= 4:
                res[(p[0], p[1])] = p[3]
    return res


def plan_jobs(build, rep, only, jobs_path):
    """Jobs: dict(unit, func, fuzzy, instances). Grouped by t4's key for effect modules; the allocator batch's
    jobs.json (if given or found) supplies the representatives so both diagnoses share folders."""
    rx = re.compile(only) if only else None
    flist = []
    for u in rep["units"]:
        md = u.get("metadata", {})
        if not md.get("source_path"):
            continue
        for f in u.get("functions", []):
            if f.get("fuzzy_match_percent", 0) >= 100:
                continue
            if rx and not (rx.search(u["name"]) or rx.search(f["name"])):
                continue
            flist.append((u["name"], f["name"], f.get("fuzzy_match_percent", 0), md.get("module_name", "main")))
    t4 = {}
    if jobs_path and os.path.exists(jobs_path):
        for j in json.load(open(jobs_path)):
            for a, b in j.get("instances", [[j["unit"], j["func"]]]):
                t4[(a, b)] = (j["unit"], j["func"])
    return flist, t4


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default="build/GYFEA4")
    ap.add_argument("--out")
    ap.add_argument("--only")
    ap.add_argument("--unit")
    ap.add_argument("--function")
    ap.add_argument("--jobs", help="the allocator batch's jobs.json (default: <out>/jobs.json if present)")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--json", action="store_true", help="with --function: print the JSON")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--no-index", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true", help="selftest: print each fixture's diagnosis")
    ap.add_argument("--fixture", help="selftest: only fixtures whose function matches this regex")
    args = ap.parse_args()
    if args.selftest:
        sys.exit(selftest(args))
    rep = load_report(args.build)
    amap = bc.global_arity(args.build)
    if args.function:
        urx = re.compile(args.unit) if args.unit else None
        for u in rep["units"]:
            if urx and not urx.search(u["name"]):
                continue
            for f in u.get("functions", []):
                if f["name"] != args.function:
                    continue
                un = Unit(args.build, u["name"])
                res, ht, hc = run_one(un, f["name"], amap)
                if res is None:
                    print("%s %s: missing" % (u["name"], f["name"]))
                    continue
                if args.json:
                    print(json.dumps(dict(res, findings=[x.as_json() for x in res["findings"]]), indent=1))
                else:
                    print(md_of(dict(unit=u["name"], func=f["name"], fuzzy=f.get("fuzzy_match_percent", 0)), res,
                                None))
        return
    if not args.out:
        ap.error("--out or --function is required")
    out = args.out
    os.makedirs(out, exist_ok=True)
    jobs_path = args.jobs or os.path.join(out, "jobs.json")
    flist, t4 = plan_jobs(args.build, rep, args.only, jobs_path)
    defuse = read_defuse(args.build)
    t0 = time.time()
    # group effect instances: same t4 representative, else same group key within modules
    units = {}
    groups = collections.OrderedDict()
    for un, fn, fz, mod in flist:
        if un not in units:
            try:
                units[un] = Unit(args.build, un)
            except (OSError, ValueError):
                units[un] = None
        u = units[un]
        if u is None:
            continue
        tf, cf = u.funcs(fn)
        if tf is None or cf is None:
            continue
        if (un, fn) in t4:
            key = ("t4",) + t4[(un, fn)]
        elif mod != "main":
            key = ("g", group_key(u.T, tf) + group_key(u.C, cf))
        else:
            key = ("u", un, fn)
        groups.setdefault(key, []).append((un, fn, fz))
    done = skipped = failed = 0
    rows = []
    for key, inst in groups.items():
        if key[0] == "t4":
            rep_u, rep_f = key[1], key[2]
            fz = next((x[2] for x in inst if (x[0], x[1]) == (rep_u, rep_f)), inst[0][2])
            if not any((x[0], x[1]) == (rep_u, rep_f) for x in inst):
                rep_u, rep_f = inst[0][0], inst[0][1]
        else:
            inst.sort(key=lambda x: (os.path.getsize(units[x[0]].cp), x[0]))
            rep_u, rep_f, fz = inst[0]
        jd = os.path.join(out, rep_u, rep_f)
        sj = os.path.join(jd, "structural.json")
        u = units[rep_u]
        tf, cf = u.funcs(rep_f)
        ht, hc = masked_hash(u.T, tf), masked_hash(u.C, cf)
        job = dict(unit=rep_u, func=rep_f, fuzzy=fz, instances=[[a, b] for a, b, c in inst])
        if not args.force and os.path.exists(sj):
            try:
                old = json.load(open(sj))
                if old.get("v") == SD_VERSION and old.get("hash_tgt") == ht and old.get("hash_ours") == hc:
                    old["instances"] = job["instances"]
                    rows.append(old)
                    skipped += 1
                    continue
            except ValueError:
                pass
        try:
            res, _, _ = run_one(u, rep_f, amap)
        except Exception as ex:  # keep going; a tool bug in one function must not stop the batch
            failed += 1
            res = dict(error="%s: %s" % (type(ex).__name__, ex), primary="error", kinds=[], struct_words=-1,
                       order_words=0, findings=[], orig_insns=0, ours_insns=0, blocks=[0, 0], frame=[0, 0],
                       equal_blocks=0, paired_blocks=0)
        du = defuse.get((rep_u, rep_f), "?")
        rec = dict(v=SD_VERSION, unit=rep_u, func=rep_f, fuzzy=fz, instances=job["instances"], defuse=du,
                   hash_tgt=ht, hash_ours=hc,
                   **{k: v for k, v in res.items() if k != "findings"})
        rec["findings"] = [f.as_json() if not isinstance(f, dict) else f for f in res["findings"]]
        os.makedirs(jd, exist_ok=True)
        json.dump(rec, open(sj, "w"), indent=1)
        if "error" not in res:
            open(os.path.join(jd, "structural.md"), "w", encoding="utf-8").write(md_of(job, res, du))
        rows.append(rec)
        done += 1
    print("struct_diag: %d jobs (%d analysed, %d up to date, %d failed) in %.0f s" % (
        len(rows), done, skipped, failed, time.time() - t0))
    if not args.no_index:
        write_index(out, rows, rep)


# ----------------------------------------------------------------------------------------------- index


def write_index(out, rows, rep):
    rows = [r for r in rows if r.get("primary") != "error"]
    struct = [r for r in rows if r["struct_words"] > 0 or r["order_words"] > 0 or
              any(not k.startswith("displacement/pool") for k in r["kinds"])]
    struct.sort(key=lambda r: (r["struct_words"], r["order_words"], -r.get("fuzzy", 0)))
    # unit -> jobs (count instances in their own units)
    unit_kinds = collections.defaultdict(lambda: collections.Counter())
    unit_n = collections.Counter()
    for r in rows:
        for a, b in r["instances"]:
            unit_n[a] += 1
            for k in r["kinds"]:
                unit_kinds[a][k] += 1
            if not r["kinds"]:
                unit_kinds[a]["register-only"] += 1
    kind_jobs = collections.Counter()
    kind_inst = collections.Counter()
    kind_words = collections.Counter()
    prim_jobs = collections.Counter()
    for r in rows:
        prim_jobs[r["primary"]] += 1
        for f in r["findings"]:
            k = "%s/%s" % (f["kind"], f["sub"])
            kind_words[k] += f["words"]
        for k in r["kinds"]:
            kind_jobs[k] += 1
            kind_inst[k] += len(r["instances"])
    kind_units = collections.Counter()
    for un, kc in unit_kinds.items():
        for k in set(kc):
            kind_units[k] += 1
    structset = set(id(r) for r in struct)
    unit_prim = collections.defaultdict(collections.Counter)
    for r in rows:
        p = r["primary"] if id(r) in structset else "register-only"
        for a, b in r["instances"]:
            unit_prim[a][p] += 1
    plan_with = collections.Counter()
    plan_only = collections.Counter()
    plan_top_with = collections.Counter()
    plan_top_only = collections.Counter()
    plan_inst = collections.Counter()
    for un, pc in unit_prim.items():
        ks = [k for k in pc if k != "register-only"]
        for k in ks:
            plan_with[k] += 1
            plan_inst[k] += pc[k]
        if len(ks) == 1:
            plan_only[ks[0]] += 1
        tops = set(k.split("/")[0] for k in ks)
        for t in tops:
            plan_top_with[t] += 1
        if len(tops) == 1:
            plan_top_only[list(tops)[0]] += 1
    tsv = open(os.path.join(out, "structural_index.tsv"), "w", newline="")
    tsv.write("rank\tunit\tfunction\tfuzzy\tstruct_words\torder_words\tinsns_orig\tinsns_ours\tprimary\tkinds\t"
              "instances\tdefuse\n")
    for i, r in enumerate(struct):
        tsv.write("%d\t%s\t%s\t%.4f\t%d\t%d\t%d\t%d\t%s\t%s\t%d\t%s\n" % (
            i + 1, r["unit"], r["func"], r.get("fuzzy", 0), r["struct_words"], r["order_words"], r["orig_insns"],
            r["ours_insns"], r["primary"], ",".join(r["kinds"]), len(r["instances"]), r.get("defuse", "?")))
    tsv.close()
    L = ["# Structural diagnoses (tools/struct_diag.py)", ""]
    L.append("Generated %s. %d jobs (%d instances); %d with a structural or order difference (the rest differ in "
             "registers or pool offsets only). Ranked by structural words (instructions with no counterpart in the "
             "alignment, a move across blocks once, plus paired instructions that read other producers), then order "
             "words (instructions issued in another order inside a block). Each job's `structural.md` lists the "
             "findings with evidence (offsets from the function start) and the levers the docs give for that kind; "
             "the primary kind is the finding with the most structural words, else the most order words." % (
                 time.strftime("%Y-%m-%d %H:%M"), len(rows), sum(len(r["instances"]) for r in rows), len(struct)))
    L.append("")
    L.append("## Planning view")
    L.append("")
    L.append("Per primary kind: how many units/modules have at least one non-exact function whose primary kind it is "
             "(a lever for it brings them closer), and in how many it is the primary kind of *every* structural "
             "function left (a lever for it leaves only register work there).")
    L.append("")
    L.append("| primary kind | jobs | instances | units/modules with it | units/modules where it is the only one |")
    L.append("|---|---|---|---|---|")
    for k, n in plan_with.most_common():
        L.append("| %s | %d | %d | %d | %d |" % (k, prim_jobs[k], plan_inst[k], n, plan_only[k]))
    L.append("")
    L.append("By top-level kind:")
    L.append("")
    L.append("| kind | units/modules with it as a primary | where it is every primary |")
    L.append("|---|---|---|")
    for k, n in plan_top_with.most_common():
        L.append("| %s | %d | %d |" % (k, n, plan_top_only[k]))
    L.append("")
    L.append("## All findings by kind")
    L.append("")
    L.append("A function usually has several findings; `words` are the structural words a kind explains (frame, "
             "pool, call-argument and order findings explain none by definition).")
    L.append("")
    L.append("| kind | jobs | instances | words | units/modules with it | primary in jobs |")
    L.append("|---|---|---|---|---|---|")
    for k, n in sorted(kind_jobs.items(), key=lambda kv: -kv[1]):
        L.append("| %s | %d | %d | %d | %d | %d |" % (k, n, kind_inst[k], kind_words[k], kind_units[k], prim_jobs[k]))
    L.append("")
    L.append("## Units and modules: what blocks them")
    L.append("")
    L.append("Primary kind of each non-exact function (instances counted in their own unit), units with the fewest "
             "non-exact functions first.")
    L.append("")
    L.append("| unit | non-exact | register-only | primary kinds of the rest |")
    L.append("|---|---|---|---|")
    for un in sorted(unit_n, key=lambda x: (unit_n[x], x)):
        pc = unit_prim[un]
        rest = [(k, v) for k, v in pc.most_common() if k != "register-only"]
        L.append("| %s | %d | %d | %s |" % (un, unit_n[un], pc["register-only"], ", ".join("%s %d" % kv for kv in rest)))
    L.append("")
    L.append("## Functions (fewest structural words first)")
    L.append("")
    L.append("| rank | unit | function | fuzzy | struct | order | primary | kinds | inst |")
    L.append("|---|---|---|---|---|---|---|---|---|")
    for i, r in enumerate(struct):
        L.append("| %d | %s | [%s](%s/%s/structural.md) | %.2f | %d | %d | %s | %s | %d |" % (
            i + 1, r["unit"], r["func"], r["unit"], r["func"], r.get("fuzzy", 0), r["struct_words"], r["order_words"],
            r["primary"], ", ".join(r["kinds"]), len(r["instances"])))
    L.append("")
    L.append("## By primary kind")
    for k, n in prim_jobs.most_common():
        L.append("")
        L.append("### %s (%d)" % (k, n))
        L.append("")
        lst = [r for r in struct if r["primary"] == k][:40]
        L.append(", ".join("[%s %s](%s/%s/structural.md) (%d)" % (r["unit"].split("/")[-1], r["func"], r["unit"],
                                                                  r["func"], r["struct_words"]) for r in lst))
    open(os.path.join(out, "structural_index.md"), "w", encoding="utf-8").write("\n".join(L) + "\n")
    # link column into the allocator index, if present
    idx = os.path.join(out, "index.md")
    if os.path.exists(idx):
        add_struct_column(idx, rows, out)


def add_struct_column(idx, rows, out):
    """Append a 'structural' column (primary kind, words, link) to the allocator index's Functions table."""
    by = {}
    for r in rows:
        for a, b in r["instances"]:
            by[(a, b)] = r
    text = open(idx, encoding="utf-8").read().split("\n")
    outl = []
    cols = None
    for l in text:
        if l.startswith("| ") and " function " in l and " unit " in l and "| structural |" not in l and cols is None:
            hdr = [c.strip() for c in l.strip().strip("|").split("|")]
            cols = (hdr.index("function"), hdr.index("unit"))
            outl.append(l + " structural |")
            continue
        if cols is not None and l.startswith("|---"):
            outl.append(l + "---|")
            continue
        if cols is not None and l.startswith("| "):
            cells = [c.strip() for c in l.strip().strip("|").split("|")]
            r = None
            if len(cells) > max(cols):
                fn = re.sub(r"^\[([^\]]+)\].*$", r"\1", cells[cols[0]])
                r = by.get((cells[cols[1]], fn))
            if r is not None:
                outl.append(l + " [%s %d](%s/%s/structural.md) |" % (r["primary"], r["struct_words"], r["unit"],
                                                                     r["func"]))
            else:
                outl.append(l + "  |")
            continue
        if cols is not None and not l.startswith("|"):
            cols = None
        outl.append(l)
    open(idx, "w", encoding="utf-8").write("\n".join(outl))


# ----------------------------------------------------------------------------------------------- selftest

# Historical structural near-misses: a function's old body (from git) replaces today's, the unit is compiled with
# its own build.ninja line, and the classifier must name the kind (any finding with that kind/sub) and, when
# given, a lever whose quote contains the phrase. Fixtures: tools/struct_diag_fixtures.json (kind, lever as first written; kind_alt, lever_alt, why_alt widened after inspection; holdout never widened).

def func_span(text, name):
    """(start, end) of the definition of function name in C text: from the line holding `name(` with a body
    brace to the matching closing brace."""
    for m in re.finditer(r"(?m)^[^\n;#]*\b%s\s*\(" % re.escape(name), text):
        i = text.find("{", m.end())
        semi = text.find(";", m.end())
        if i < 0 or (0 <= semi < i):
            continue
        depth = 0
        k = i
        while k < len(text):
            c = text[k]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    return m.start(), k + 1
            elif c == "/" and text[k:k + 2] == "//":
                k = text.find("\n", k)
            elif c == "/" and text[k:k + 2] == "/*":
                k = text.find("*/", k) + 1
            elif c == '"' or c == "'":
                q = c
                k += 1
                while k < len(text) and text[k] != q:
                    k += 2 if text[k] == "\\" else 1
            k += 1
    return None




def renamed_symbols():
    """old -> new symbol names from docs/renamed-symbols.md (fixture bodies taken from commits before a rename
    still call the old names)."""
    out = {}
    p = os.path.join(REPO, "docs", "renamed-symbols.md")
    if os.path.exists(p):
        for m in re.finditer(r"^\| `((?:fn|lbl)_[0-9A-F]{8})` \| `([A-Za-z_][A-Za-z0-9_]*)` \|", open(p, encoding="utf-8").read(), re.M):
            out[m.group(1)] = m.group(2)
    return out


def selftest(args):
    import subprocess
    rmap = renamed_symbols()
    rrx = re.compile(r"(?<![A-Za-z0-9_])(" + "|".join(map(re.escape, rmap)) + r")(?![A-Za-z0-9])") if rmap else None
    build = args.build
    fx_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "struct_diag_fixtures.json")
    fixtures = json.load(open(fx_path))
    tmp = os.path.relpath(tempfile.mkdtemp(prefix="sdiag_", dir=build))
    amap = bc.global_arity(build)
    stat = collections.Counter()
    n = 0
    lines = []
    if args.fixture:
        fixtures = [f for f in fixtures if re.search(args.fixture, f["function"])]
    for fx in fixtures:
        n += 1
        fn = fx["function"]
        try:
            old = subprocess.run(["git", "show", "%s:%s" % (fx["commit"], fx["old_file"] or fx["file"])],
                                 capture_output=True, cwd=REPO).stdout.decode("utf-8", "surrogateescape")
            cur = open(os.path.join(REPO, fx["file"]), encoding="utf-8", errors="surrogateescape").read()
            if rrx is not None:
                old = rrx.sub(lambda m: rmap[m.group(1)], old)
            so = func_span(old, fn)
            sc = func_span(cur, fn)
            if so is None or sc is None:
                raise RuntimeError("function %s not found in %s" % (fn, "old" if so is None else "current"))
            repl = [(cur[sc[0]:sc[1]], old[so[0]:so[1]])] + [tuple(x) for x in fx.get("extra_repl", [])]
            spec = dict(unit=fx["unit"], file=fx["file"], repl=repl)
            obj = bc.build_fixture(spec, build, tmp)
        except (RuntimeError, OSError) as ex:
            lines.append("SKIP %s %s: %s" % (fx["unit"], fn, ex))
            stat["skip"] += 1
            continue
        tp, cp, ismod = bc.unit_paths(build, fx["unit"])
        T, C = eq.Elf(tp), eq.Elf(obj)
        for X in (T, C):
            if fn not in X.func_by_name:
                sh = bc.code_section_of(X, fn)
                if sh is not None:
                    bc.use_section(X, sh)
        tf, cf = bc.find_cf(T, C, fn)
        if tf is None or cf is None:
            lines.append("SKIP %s %s: missing in the fixture object" % (fx["unit"], fn))
            stat["skip"] += 1
            continue
        same = T.sec_bytes(T.text)[tf.value:tf.value + tf.size] == C.sec_bytes(C.text)[cf.value:cf.value + cf.size]
        at, ac = eq.Analyzer(T, C, T), eq.Analyzer(C, T, T)
        res = diagnose(Side(T, tf, at, amap), Side(C, cf, ac, amap), [(C, ac, amap), (T, at, amap)], effect=ismod)
        kinds = set("%s/%s" % (f.kind, f.sub) for f in res["findings"])
        def score(want, levers):
            kok = any(any(k == w or (w.endswith("/") and k.startswith(w)) or k.startswith(w + "/") for k in kinds)
                      for w in want)
            pok = any(res["primary"] == w or (w.endswith("/") and res["primary"].startswith(w)) for w in want)
            lok = False
            for f in res["findings"]:
                fk = "%s/%s" % (f.kind, f.sub)
                if not any(fk == w or (w.endswith("/") and fk.startswith(w)) for w in want):
                    continue
                for h in f.hints:
                    txt = ((h["quote"] or "") + " " + h["lever"]).lower()
                    if any(lv.lower() in txt for lv in levers):
                        lok = True
            return kok, pok, lok
        want = fx["kind"] if isinstance(fx["kind"], list) else [fx["kind"]]
        lev = [fx["lever"]] if fx.get("lever") else []
        if not [k for k in kinds if k != "displacement/pool"]:
            stat["nostruct"] += 1
            lines.append("NOSTRUCT %s %s: the old body differs from the original in registers only%s; not counted" % (
                fx["unit"], fn, " (identical!)" if same else ""))
            continue
        k1, p1, l1 = score(want, lev)
        want2 = want + fx.get("kind_alt", [])
        lev2 = lev + (fx.get("lever_alt") or [])
        k2, p2, l2 = score(want2, lev2)
        stat["n"] += 1
        stat["k1"] += k1; stat["p1"] += p1; stat["l1"] += l1
        stat["k2"] += k2; stat["p2"] += p2; stat["l2"] += l2
        if fx.get("holdout"):
            stat["hn"] += 1
            stat["hk"] += k1; stat["hp"] += p1; stat["hl"] += l1
        lines.append("%s %s %s: want %s (lever %s); got primary %s, kinds %s [%s]%s" % (
            "PASS" if k2 and l2 else ("KIND" if k2 else "FAIL"), fx["unit"], fn, "|".join(want2),
            "|".join(repr(x) for x in lev2), res["primary"], ",".join(sorted(kinds)),
            "blind: kind %s lever %s; widened: kind %s lever %s" % ("ok" if k1 else "-", "ok" if l1 else "-",
                                                                    "ok" if k2 else "-", "ok" if l2 else "-"),
            (" (widened: %s)" % fx["why_alt"]) if fx.get("why_alt") else ""))
        if args.verbose:
            lines.append(md_of(dict(unit=fx["unit"], func=fn, fuzzy=0), res, None))
    if not args.keep:
        for x in os.listdir(tmp):
            os.remove(os.path.join(tmp, x))
        os.rmdir(tmp)
    print("\n".join(lines))
    print("selftest: %d structural fixtures (%d more were register-only before their commit, %d skipped)" % (
        stat["n"], stat["nostruct"], stat["skip"]))
    print("  expectations as first written (from the commit message): kind named %d, primary kind %d, lever named %d"
          % (stat["k1"], stat["p1"], stat["l1"]))
    print("  with the widened expectations (kind_alt/lever_alt, reasons in the fixtures file): kind named %d, "
          "primary kind %d, lever named %d" % (stat["k2"], stat["p2"], stat["l2"]))
    print("  hold-out fixtures (added after the classifier was tuned, expectations never widened): %d structural; kind "
          "named %d, primary kind %d, lever named %d" % (stat["hn"], stat["hk"], stat["hp"], stat["hl"]))
    return 0


if __name__ == "__main__":
    main()
