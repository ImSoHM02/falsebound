#!/usr/bin/env python3
"""Def-use check of register-only near-misses (third checker, next to equiv_check.py and behav_check.py).

A function whose instructions match the original's except for register numbers looks harmless in objdiff, but a
register difference can hide a real behaviour difference: MWCC's branch-free compare idioms (subfc/subfe/adde,
srawi/addze/and, ...) use the same instructions for a < b and for b < a, so only which register holds which value
tells them apart (battle.c battle_flee_roll compared the flee chance the wrong way round and both earlier checkers
read it as register-only, 2026-10-24). equiv_check compares bags of calls, data and constants; behav_check
follows values into memory and calls; neither looks at which instruction feeds which.

Method. Every non-exact function with the same instruction count as the original is decoded on both sides
(register fields masked; relocated immediates compared by what they point at: symbol, or the bytes of a pool
constant; displacements off a base register compared after the dataflow, see below). The basic blocks must be
the same. Inside a block the instructions must match in order, or as a multiset (MWCC's scheduler moves
independent instructions): then ours are paired with the original's by opcode key refined by data-flow context
(Weisfeiler-Lehman colours: the keys of what each operand reads and of what reads each result), the k-th of a
colour with the k-th, and the pairing must not move a load or store across a store or call it may alias.
Reaching definitions run on both sides over the shared control-flow graph; each definition gets a value number
(a pure instruction's opcode key plus the values its operands read; loads, call results, loop-carried values
and entry values keep their position as their name). Then, instruction by instruction in the original's order:
a pure instruction must compute the same value, any other instruction (store, compare feeding a branch, call,
return) must read the same values in each operand slot. A pure register renaming or a legal rescheduling passes;
a swapped operand, a value taken from the wrong earlier instruction, a different array index register, or a
register left over from another path does not.

Value numbering is transparent to: mr / addi rD,rA,0 / fmr copies; association of integer add chains (compared
at the chain's root); commutative operands; a mask or sign extension that keeps every bit a later rotate-and-mask
reads (a u8/u16 narrowing one side applies and the other does not). Displacements: equal, or two stack (r1)
offsets that map one to one over the whole function (another frame layout), or two pool loads that read the
same bytes (another pool order). Anything else is SHAPE.

Statuses per function:
  OK     checked, every operand reads the same values
  HIT    checked, an operand reads another value: likely a behaviour difference (read the asm at the pc shown;
         follow-on differences fed only by an earlier finding are counted, not listed)
  SOFT   only reads the tool cannot pin down differ: the value left in r3/f1 at a return when no caller of the
         function is known, arguments of an indirect or varargs call
  KNOWN  a HIT classified by hand as not a behaviour difference (KNOWN table below; empty at the 2026-10-25
         baseline)
  SHAPE  not checked: count (instruction count), ops (opcodes, immediates or relocation targets differ as a
         multiset in some block), cfg (block boundaries or switch tables), disp (a displacement neither stack nor
         pool, or a pool constant that differs), stack (stack offsets that do not map one to one), memorder
         (a pairing would move a load or store across a store or call that may touch the same memory)
  UNSUP  not checked: an instruction the decoder does not model
  MISSING  the function is not in one of the objects

What counts as a definition: every explicit destination register field, plus implicit ones: CR0 for record
forms, CR1 for float record forms, CA for carrying ops (addic, subfic, subfc, subfe, adde, addze, srawi, sraw),
CTR, LR, and, at a call, every volatile register (r0, r3-r12, f0-f13, cr0/1/5-7, CTR, CA, LR). A call reads the
parameter registers its callee reads (behav_check's arity map of the original objects); _restgpr_N/_restfpr_N
define rN-r31/fN-f31; lmw/stmw define/read their register range. A return reads r3/f1 when some caller of the
function reads them after the call (map of the original objects, cached in build/GYFEA4/defuse_returns.json),
nothing when callers never do (void), softly when no caller is known. Partial writes (rlwimi, CR bit ops,
update-form loads/stores) read and write their target. At function entry the parameter registers, r1, r2, r13
and LR hold their own entry values; every other register's entry value is one wildcard (callee-saved registers
saved in another order compare equal).

Not seen: functions of another instruction count or with different opcodes (most near-misses: equiv_check and
behav_check cover them); values that travel through memory (a store and a later load of the same stack slot are
two unrelated instructions here; behav_check's STK/ACC keys cover memory); a load moved across a store through
an unrelated-looking pointer that does alias (stack slots are assumed not to alias pointers that do not come from
r1, as MWCC assumes); constants (equiv_check); the value an indirect call jumps to beyond its register.

Usage (after `ninja`, repo root; Python standard library only; whole build in about 10 s):
  python tools/defuse_check.py                       # every <100% function (main.dol units + effect modules)
  python tools/defuse_check.py --unit effect -v      # units matching a regex, every checked function listed
  python tools/defuse_check.py --function battle_flee_roll   # detail for functions matching a regex
  python tools/defuse_check.py --no-detail            # summary table only
  python tools/defuse_check.py --selftest             # rebuild known bugs / renamings and check the verdicts
  python tools/defuse_check.py --tsv out.tsv          # one row per function
Exit code 0 always (it is a report), except --selftest (1 when a fixture gets the wrong verdict).
"""
import argparse
import collections
import json
import os
import re
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import equiv_check as eq  # noqa: E402
import behav_check as bc  # noqa: E402

R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA = 4, 5, 6
R_PPC_REL24, R_PPC_REL14, R_PPC_EMB_SDA21 = 10, 11, 109

GPR_PARAMS = ["r%d" % i for i in range(3, 11)]
FPR_PARAMS = ["f%d" % i for i in range(1, 9)]
CALL_CLOBBER = (["r0"] + ["r%d" % i for i in range(3, 13)] + ["f%d" % i for i in range(0, 14)]
                + ["c0", "c1", "c5", "c6", "c7", "ctr", "ca", "lr"])
FIXED_ENTRY = set(GPR_PARAMS) | set(FPR_PARAMS) | {"r1", "r2", "r13", "lr"}

X_LOAD = {23: "lwzx", 55: "lwzux", 87: "lbzx", 119: "lbzux", 279: "lhzx", 311: "lhzux", 343: "lhax", 375: "lhaux",
          535: "lfsx", 567: "lfsux", 599: "lfdx", 631: "lfdux", 534: "lwbrx", 790: "lhbrx", 20: "lwarx"}
X_LOAD_UPD = {55, 119, 311, 375, 567, 631}
X_LOAD_F = {535, 567, 599, 631}
X_STORE = {151: "stwx", 183: "stwux", 215: "stbx", 247: "stbux", 407: "sthx", 439: "sthux", 663: "stfsx",
           695: "stfsux", 727: "stfdx", 759: "stfdux", 662: "stwbrx", 918: "sthbrx", 983: "stfiwx", 150: "stwcx."}
X_STORE_UPD = {183, 247, 439, 695, 759}
X_STORE_F = {663, 695, 727, 759, 983}
X_LOGIC = {28: "and", 60: "andc", 124: "nor", 444: "or", 412: "orc", 316: "xor", 476: "nand", 284: "eqv",
           24: "slw", 536: "srw", 792: "sraw", 824: "srawi", 954: "extsb", 922: "extsh", 26: "cntlzw"}
X_ARITH = {266: "add", 10: "addc", 138: "adde", 40: "subf", 8: "subfc", 136: "subfe", 104: "neg", 202: "addze",
           200: "subfze", 234: "addme", 232: "subfme", 235: "mullw", 75: "mulhw", 11: "mulhwu", 491: "divw",
           459: "divwu"}
ARITH_ONE = {104, 202, 200, 234, 232}
CA_DEF = {10, 138, 8, 136, 202, 200, 234, 232}
CA_USE = {138, 136, 202, 200, 234, 232}
COMMUTATIVE = {"add", "addc", "adde", "mullw", "mulhw", "mulhwu", "and", "or", "xor", "nand", "nor", "eqv",
               "fadds", "fadd", "fmuls", "fmul", "crxor", "cror", "crand", "crnor", "crnand", "creqv",
               "ps_add", "ps_mul"}
D_LOAD = {32: "lwz", 33: "lwzu", 34: "lbz", 35: "lbzu", 40: "lhz", 41: "lhzu", 42: "lha", 43: "lhau", 48: "lfs",
          49: "lfsu", 50: "lfd", 51: "lfdu"}
D_STORE = {36: "stw", 37: "stwu", 38: "stb", 39: "stbu", 44: "sth", 45: "sthu", 52: "stfs", 53: "stfsu",
           54: "stfd", 55: "stfdu"}


class Insn:
    """One decoded instruction: name, explicit register operands [(shift, width, role, cls)], implicit
    [(role, reg)], and kind ('call', 'icall', 'ret', 'tail' or None)."""
    __slots__ = ("name", "ops", "imp", "kind", "flags")

    def __init__(self, name):
        self.name, self.ops, self.imp, self.kind, self.flags = name, [], [], None, ()


def decode(w):
    """Insn for word w, or None for an instruction the tool does not model."""
    op = w >> 26
    D, A, B = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    rc = w & 1

    def r(i, sh, role, cls="r"):
        i.ops.append((sh, 5, role, cls))

    def ra0(i, role="u"):
        # rA = 0 reads the literal 0, not r0
        if A:
            r(i, 16, role)
        i.flags = i.flags + (("a0", A == 0),)

    def crf(i, sh, role):
        i.ops.append((sh, 3, role, "c"))

    def crb(i, sh, role):
        # a CR bit: its field (top 3 bits) is the register, the bit within the field stays in the opcode key
        i.ops.append((sh + 2, 3, role, "c"))

    if op == 7:
        i = Insn("mulli"); r(i, 21, "d"); r(i, 16, "u"); return i
    if op == 8:
        i = Insn("subfic"); r(i, 16, "u"); r(i, 21, "d"); i.imp.append(("d", "ca")); return i
    if op in (10, 11):
        i = Insn("cmpli" if op == 10 else "cmpi"); r(i, 16, "u"); crf(i, 23, "d"); return i
    if op in (12, 13):
        i = Insn("addic" + ("." if op == 13 else "")); r(i, 16, "u"); r(i, 21, "d"); i.imp.append(("d", "ca"))
        if op == 13:
            i.imp.append(("d", "c0"))
        return i
    if op in (14, 15):
        i = Insn("addi" if op == 14 else "addis"); ra0(i); r(i, 21, "d"); return i
    if op == 16:
        if w & 1:
            return None  # bcl
        i = Insn("bc")
        if not (D & 0x10):
            crb(i, 16, "u")
        if not (D & 4):
            i.imp.append(("u", "ctr")); i.imp.append(("d", "ctr"))
        return i
    if op == 18:
        i = Insn("bl" if w & 1 else "b")
        i.kind = "call" if w & 1 else "b"
        return i
    if op == 19:
        xo = (w >> 1) & 0x3FF
        if xo == 0:
            i = Insn("mcrf"); crf(i, 18, "u"); crf(i, 23, "d"); return i
        if xo in (16, 528):
            i = Insn(("bclr" if xo == 16 else "bcctr") + ("l" if w & 1 else ""))
            if not (D & 0x10):
                crb(i, 16, "u")
            if xo == 16 and not (D & 4):
                i.imp.append(("u", "ctr")); i.imp.append(("d", "ctr"))
            i.imp.append(("u", "lr" if xo == 16 else "ctr"))
            if w & 1:
                i.kind = "icall"
            elif xo == 16:
                i.kind = "ret"
            else:
                i.kind = "bctr"
            return i
        crops = {33: "crnor", 129: "crandc", 193: "crxor", 225: "crnand", 257: "crand", 289: "creqv",
                 417: "crorc", 449: "cror"}
        if xo in crops:
            i = Insn(crops[xo]); crb(i, 16, "u"); crb(i, 11, "u"); crb(i, 21, "ud"); return i
        if xo == 150:
            return Insn("isync")
        return None
    if op == 20:
        i = Insn("rlwimi"); r(i, 21, "u"); r(i, 16, "ud")
        if rc:
            i.imp.append(("d", "c0"))
        return i
    if op in (21, 23):
        i = Insn("rlwinm" if op == 21 else "rlwnm"); r(i, 21, "u")
        if op == 23:
            r(i, 11, "u")
        r(i, 16, "d")
        if rc:
            i.imp.append(("d", "c0"))
        return i
    if 24 <= op <= 29:
        i = Insn(("ori", "oris", "xori", "xoris", "andi.", "andis.")[op - 24]); r(i, 21, "u"); r(i, 16, "d")
        if op >= 28:
            i.imp.append(("d", "c0"))
        return i
    if op == 31:
        xo = (w >> 1) & 0x3FF
        if xo in (0, 32):
            i = Insn("cmp" if xo == 0 else "cmpl"); r(i, 16, "u"); r(i, 11, "u"); crf(i, 23, "d"); return i
        if xo == 4:
            i = Insn("tw"); r(i, 16, "u"); r(i, 11, "u"); return i
        if xo in X_LOAD:
            i = Insn(X_LOAD[xo])
            if xo in X_LOAD_UPD:
                r(i, 16, "ud")
            else:
                ra0(i)
            r(i, 11, "u")
            r(i, 21, "d", "f" if xo in X_LOAD_F else "r")
            return i
        if xo in X_STORE:
            i = Insn(X_STORE[xo])
            r(i, 21, "u", "f" if xo in X_STORE_F else "r")
            r(i, 11, "u")
            if xo in X_STORE_UPD:
                r(i, 16, "ud")
            else:
                ra0(i)
            if xo == 150:
                i.imp.append(("d", "c0"))
            return i
        if xo in X_LOGIC:
            i = Insn(X_LOGIC[xo]); r(i, 21, "u")
            if xo not in (824, 954, 922, 26):
                r(i, 11, "u")
            r(i, 16, "d")
            if xo in (792, 824):
                i.imp.append(("d", "ca"))
            if rc:
                i.imp.append(("d", "c0"))
            return i
        if xo == 467 or xo == 339:
            spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
            reg = {8: "lr", 9: "ctr", 1: "ca"}.get(spr, "spr%d" % spr)
            i = Insn("mtspr" if xo == 467 else "mfspr")
            if xo == 467:
                r(i, 21, "u"); i.imp.append(("d", reg))
            else:
                i.imp.append(("u", reg)); r(i, 21, "d")
            return i
        if xo == 19:
            i = Insn("mfcr")
            for k in range(8):
                i.imp.append(("u", "c%d" % k))
            r(i, 21, "d")
            return i
        if xo == 144:
            i = Insn("mtcrf"); r(i, 21, "u")
            crm = (w >> 12) & 0xFF
            for k in range(8):
                if crm & (0x80 >> k):
                    i.imp.append(("d", "c%d" % k))
            return i
        if xo in (83, 371, 595, 659):
            i = Insn("mfmsr"); r(i, 21, "d"); return i
        if xo in (146, 210, 242):
            i = Insn("mtmsr"); r(i, 21, "u"); return i
        if xo in (86, 470, 54, 278, 246, 1014, 982):
            i = Insn("dcb%d" % xo); ra0(i); r(i, 11, "u"); return i
        if xo in (598, 854, 566):
            return Insn("sync")
        if xo == 306:
            i = Insn("tlbie"); r(i, 11, "u"); return i
        xo9 = xo & 0x1FF
        if xo9 in X_ARITH:
            i = Insn(X_ARITH[xo9]); r(i, 16, "u")
            if xo9 not in ARITH_ONE:
                r(i, 11, "u")
            if xo9 in CA_USE:
                i.imp.append(("u", "ca"))
            r(i, 21, "d")
            if xo9 in CA_DEF:
                i.imp.append(("d", "ca"))
            if rc:
                i.imp.append(("d", "c0"))
            return i
        return None
    if op in D_LOAD:
        i = Insn(D_LOAD[op])
        if op & 1:
            r(i, 16, "ud")
        else:
            ra0(i)
        r(i, 21, "d", "f" if op >= 48 else "r")
        return i
    if op in D_STORE:
        i = Insn(D_STORE[op])
        r(i, 21, "u", "f" if op >= 52 else "r")
        if op & 1:
            r(i, 16, "ud")
        else:
            ra0(i)
        return i
    if op in (46, 47):
        i = Insn("lmw" if op == 46 else "stmw"); ra0(i)
        for k in range(D, 32):
            i.imp.append(("d" if op == 46 else "u", "r%d" % k))
        i.flags = i.flags + (("lmw", D),)
        return i
    if op in (56, 57):
        i = Insn("psq_l" + ("u" if op == 57 else ""))
        if op == 57:
            r(i, 16, "ud")
        else:
            ra0(i)
        r(i, 21, "d", "f")
        return i
    if op in (60, 61):
        i = Insn("psq_st" + ("u" if op == 61 else "")); r(i, 21, "u", "f")
        if op == 61:
            r(i, 16, "ud")
        else:
            ra0(i)
        return i
    if op in (59, 63, 4):
        xo10 = (w >> 1) & 0x3FF
        xo5 = (w >> 1) & 31
        xo6 = (w >> 1) & 0x3F
        f = "f"
        if op == 4:
            if xo6 in (6, 38):
                i = Insn("psq_lx")
                if xo6 == 38:
                    r(i, 16, "ud")
                else:
                    ra0(i)
                r(i, 11, "u"); r(i, 21, "d", f); return i
            if xo6 in (7, 39):
                i = Insn("psq_stx"); r(i, 21, "u", f)
                if xo6 == 39:
                    r(i, 16, "ud")
                else:
                    ra0(i)
                r(i, 11, "u"); return i
            if xo10 in (0, 32, 64, 96):
                i = Insn("ps_cmp"); r(i, 16, "u", f); r(i, 11, "u", f); crf(i, 23, "d"); return i
            if xo10 in (40, 72, 136, 264):
                i = Insn("ps_mov%d" % xo10); r(i, 11, "u", f); r(i, 21, "d", f)
            elif xo10 in (528, 560, 592, 624):
                i = Insn("ps_merge%d" % xo10); r(i, 16, "u", f); r(i, 11, "u", f); r(i, 21, "d", f)
            elif xo10 == 1014:
                i = Insn("dcbz_l"); ra0(i); r(i, 11, "u"); return i
            elif xo5 in (18, 20, 21):
                i = Insn({18: "ps_div", 20: "ps_sub", 21: "ps_add"}[xo5]); r(i, 16, "u", f); r(i, 11, "u", f)
                r(i, 21, "d", f)
            elif xo5 in (12, 13, 25):
                i = Insn({12: "ps_muls0", 13: "ps_muls1", 25: "ps_mul"}[xo5]); r(i, 16, "u", f); r(i, 6, "u", f)
                r(i, 21, "d", f)
            elif xo5 in (10, 11, 14, 15, 23, 28, 29, 30, 31):
                i = Insn("ps_3op%d" % xo5); r(i, 16, "u", f); r(i, 6, "u", f); r(i, 11, "u", f); r(i, 21, "d", f)
            elif xo5 in (24, 26):
                i = Insn("ps_1op%d" % xo5); r(i, 11, "u", f); r(i, 21, "d", f)
            else:
                return None
            if rc:
                i.imp.append(("d", "c1"))
            return i
        if op == 63 and xo10 in (0, 32, 64):
            i = Insn("fcmp%d" % xo10)
            if xo10 == 64:
                crf(i, 18, "u")
            else:
                r(i, 16, "u", f); r(i, 11, "u", f)
            crf(i, 23, "d")
            return i
        if op == 63 and xo10 in (12, 14, 15, 40, 72, 136, 264):
            i = Insn({12: "frsp", 14: "fctiw", 15: "fctiwz", 40: "fneg", 72: "fmr", 136: "fnabs", 264: "fabs"}[xo10])
            r(i, 11, "u", f); r(i, 21, "d", f)
        elif op == 63 and xo10 == 583:
            i = Insn("mffs"); r(i, 21, "d", f)
        elif op == 63 and xo10 == 711:
            i = Insn("mtfsf"); r(i, 11, "u", f); return i
        elif op == 63 and xo10 in (38, 70, 134):
            return Insn("mtfsb%d" % xo10)
        elif xo5 in (18, 20, 21):
            i = Insn({18: "fdiv", 20: "fsub", 21: "fadd"}[xo5] + ("s" if op == 59 else ""))
            r(i, 16, "u", f); r(i, 11, "u", f); r(i, 21, "d", f)
        elif xo5 == 25:
            i = Insn("fmul" + ("s" if op == 59 else "")); r(i, 16, "u", f); r(i, 6, "u", f); r(i, 21, "d", f)
        elif xo5 in (23, 28, 29, 30, 31):
            i = Insn("fma%d" % xo5); r(i, 16, "u", f); r(i, 6, "u", f); r(i, 11, "u", f); r(i, 21, "d", f)
        elif xo5 in (22, 24, 26):
            i = Insn("f1op%d" % xo5); r(i, 11, "u", f); r(i, 21, "d", f)
        else:
            return None
        if rc:
            i.imp.append(("d", "c1"))
        return i
    return None


WIDTH = {32: 4, 33: 4, 34: 1, 35: 1, 40: 2, 41: 2, 42: 2, 43: 2, 48: 4, 49: 4, 50: 8, 51: 8,
         36: 4, 37: 4, 38: 1, 39: 1, 44: 2, 45: 2, 52: 4, 53: 4, 54: 8, 55: 8}


def ro_section(e, shndx):
    return 0 < shndx < 0xFF00 and shndx != e.text and not (e.secs[shndx]["flags"] & 1)         and e.secs[shndx]["type"] != 8


def ro_bytes(e, shndx, addr, n):
    d = e.sec_bytes(shndx)
    return d[addr:addr + n].hex() if addr + n <= len(d) else "?"


def reloc_key(e, an, rr, op):
    """What a relocated immediate points at. Read-only data is compared by contents for loads (of the loaded
    width) and by section for address formation (lis/addi of a pool anchor), so a pool laid out in another order
    compares equal; everything else by equiv_check's key."""
    t, si, add = rr
    s = e.syms[si]
    if ro_section(e, s.shndx):
        addr = s.value + add
        if op in WIDTH:
            return ("val", ro_bytes(e, s.shndx, addr, WIDTH[op]))
        k = an.ro_key(e.sec_bytes(s.shndx), addr)
        if k[0] == "str":
            return k
        return ("roaddr", e.secs[s.shndx]["name"])
    return an.key_for(si, add)


def reg_name(cls, n):
    return "c%d" % n if cls == "c" else "%s%d" % (cls, n)


class Func:
    """A decoded function: per instruction (pc, Insn, signature, uses, defs, callee)."""

    def __init__(self, e, f, an, amap, rets=None):
        self.e, self.f = e, f
        data = e.sec_bytes(e.text)
        rel = e.relocs.get(e.text, {})
        self.start, self.end = f.value, f.value + f.size
        self.rows = []
        self.unsup = None
        for pc in range(self.start, self.end, 4):
            w = struct.unpack(">I", data[pc:pc + 4])[0]
            ins = decode(w)
            if ins is None:
                self.unsup = (pc, w)
                return
            mask = 0
            for sh, wd, role, cls in ins.ops:
                mask |= ((1 << wd) - 1) << sh
            key = None
            callee = None
            disp = None
            rr = rel.get(pc + 2) or rel.get(pc)
            op = w >> 26
            if rr is not None:
                t = rr[0]
                if t == R_PPC_REL24:
                    mask |= 0x03FFFFFC
                elif t == R_PPC_EMB_SDA21:
                    mask |= 0x001FFFFF
                    ins.ops = [o for o in ins.ops if o[0] != 16]
                elif t in (R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA):
                    mask |= 0xFFFF
                key = (t, reloc_key(e, an, rr, op))
                if t == R_PPC_REL24:
                    callee = key[1][1] if key[1][0] in ("fn", "g") else None
                    s = e.syms[rr[1]]
                    if s.shndx == e.text:
                        callee = (e.func_at(s.value + rr[2]) or s).name
                        if key[1] == ("fn", "<local fn>"):
                            key = (t, ("fn", "local"))
            elif (op in D_LOAD or op in D_STORE or (op == 14 and (w >> 16) & 31)) and (w >> 16) & 31:
                # a displacement off a base register: pool and stack displacements may differ (pool order,
                # frame layout); compared after the dataflow by what they address
                mask |= 0xFFFF
                disp = eq.s16(w & 0xFFFF)
            if ins.kind == "b" and rr is None:
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                tgt = pc + li
                if not (self.start <= tgt < self.end):
                    ins.kind = "tail"
                    fa = e.func_at(tgt)
                    callee = fa.name if fa else None
            elif ins.kind == "b" and callee is not None:
                s = e.syms[rr[1]]
                if not (s.shndx == e.text and self.start <= s.value + rr[2] < self.end):
                    ins.kind = "tail"
            sig = (w & ~mask & 0xFFFFFFFF, key, ins.flags)
            if (op == 14 and rr is None and (w & 0xFFFF) == 0 and ((w >> 16) & 31) not in (0, 1)) or \
                    (ins.name == "or" and ((w >> 21) & 31) == ((w >> 11) & 31) and not (w & 1)):
                # register copies: MWCC writes both mr and addi rD,rA,0
                ins.name = "mr"
                sig = ("mr",)
                disp = None
            uses, defs = [], []
            k = 0
            for sh, wd, role, cls in ins.ops:
                rn = reg_name(cls, (w >> sh) & ((1 << wd) - 1))
                if "u" in role:
                    uses.append((k, rn))
                if "d" in role:
                    defs.append((k, rn))
                k += 1
            for role, rn in ins.imp:
                if role == "u":
                    uses.append((rn, rn))
                else:
                    defs.append((rn, rn))
            soft_uses = []
            if ins.kind in ("call", "tail", "icall"):
                nm = callee or ""
                m = re.match(r"_(save|rest)([gf])pr_(\d+)$", nm)
                if m:
                    if m.group(1) == "rest":
                        cls = "r" if m.group(2) == "g" else "f"
                        for q in range(int(m.group(3)), 32):
                            defs.append((cls + str(q), cls + str(q)))
                elif ins.kind == "call" or ins.kind == "tail" or ins.kind == "icall":
                    regs = amap.get(nm) if callee else None
                    if regs is not None and not bc.is_varargs(regs):
                        for q in regs:
                            rn = ("r%d" % q) if q < 32 else ("f%d" % (q - 32))
                            uses.append((rn, rn))
                    else:
                        # varargs, indirect or unknown callee: compared softly
                        for rn in GPR_PARAMS + FPR_PARAMS:
                            soft_uses.append((rn, rn))
                    if ins.kind != "tail":
                        for rn in CALL_CLOBBER:
                            defs.append((rn, rn))
            if ins.kind == "ret":
                # the returned value: compared where a caller reads it, skipped where callers never do (void),
                # soft when no call site is known
                if rets is None:
                    soft_uses += [("r3", "r3"), ("f1", "f1")]
                else:
                    uses += [(rn, rn) for rn in sorted(rets)]
            self.rows.append(dict(pc=pc, w=w, ins=ins, sig=sig, uses=uses, soft=soft_uses, defs=defs,
                                  callee=callee, disp=disp, rel=rr))


def entry_def(rn):
    return ("E", rn) if rn in FIXED_ENTRY else ("E", "*", rn[0])


def reaching(F, leaders, succ, jt):
    """Per instruction index: dict use-slot -> frozenset of def ids reaching that use."""
    rows = F.rows
    n = len(rows)
    start = F.start
    idx_of = {r["pc"]: i for i, r in enumerate(rows)}
    lead_idx = sorted(idx_of[p] for p in leaders if p in idx_of)
    blocks = []
    for bi, s in enumerate(lead_idx):
        e = lead_idx[bi + 1] if bi + 1 < len(lead_idx) else n
        blocks.append((s, e))
    block_of = {s: bi for bi, (s, e) in enumerate(blocks)}
    jt_idx = [idx_of[p] for p in jt if p in idx_of]
    succs = []
    for bi, (s, e) in enumerate(blocks):
        last = rows[e - 1]
        out = None
        sx = succ.get(last["pc"])
        if sx is not None:
            if sx == "switch":
                out = [block_of[i] for i in jt_idx if i in block_of]
            else:
                out = [block_of[idx_of[t]] for t in sx if t in idx_of and idx_of[t] in block_of]
        else:
            k = last["ins"].kind
            out = [] if k in ("ret", "tail", "bctr") else ([bi + 1] if bi + 1 < len(blocks) else [])
        succs.append(out)
    # forward dataflow: state = dict reg -> frozenset(def ids); a reg absent from the dict holds its entry value
    ins_state = [None] * len(blocks)
    ins_state[0] = {}
    work = [0]
    uses_at = [None] * n
    ENTRY = object()

    def get(st, rn):
        v = st.get(rn)
        return v if v is not None else frozenset((entry_def(rn),))

    def run(bi, record):
        st = dict(ins_state[bi])
        s, e = blocks[bi]
        for i in range(s, e):
            r = rows[i]
            if record:
                u = {}
                for slot, rn in r["uses"]:
                    u[slot] = get(st, rn)
                for slot, rn in r["soft"]:
                    u[("soft", slot)] = get(st, rn)
                uses_at[i] = u
            for slot, rn in r["defs"]:
                st[rn] = frozenset(((i, slot),))
        return st

    seen = 0
    while work:
        bi = work.pop()
        seen += 1
        if seen > 200000:
            raise RuntimeError("dataflow did not converge")
        out = run(bi, False)
        for sb in succs[bi]:
            cur = ins_state[sb]
            if cur is None:
                ins_state[sb] = dict(out)
                # entry values of registers the predecessor never wrote stay implicit
                work.append(sb)
                continue
            changed = False
            keys = set(cur) | set(out)
            for rn in keys:
                a = get(cur, rn)
                b = get(out, rn)
                if not b <= a:
                    cur[rn] = a | b
                    changed = True
            if changed:
                work.append(sb)
    for bi in range(len(blocks)):
        if ins_state[bi] is None:
            ins_state[bi] = {}
        run(bi, True)
    return uses_at


def fmt_defs(F, defs):
    out = []
    for d in sorted(defs, key=repr):
        if d[0] == "E":
            out.append("entry(%s)" % (d[1] if d[1] != "*" else "callee-saved " + d[2]))
        else:
            r = F.rows[d[0]]
            out.append("+%#x %s" % (r["pc"] - F.start, r["ins"].name))
    return ", ".join(out)


def base_slot(row):
    for k, o in enumerate(row["ins"].ops):
        if o[0] == 16 and o[3] == "r":
            return k
    return None


def addr_of(F, uses_at, defs, depth=0):
    """(section, address) a register holds when its only reaching definition forms a read-only data address."""
    if len(defs) != 1 or depth > 4:
        return None
    d = next(iter(defs))
    if d[0] == "E":
        return None
    row = F.rows[d[0]]
    op = row["w"] >> 26
    rr = row["rel"]
    e = F.e
    if rr is not None and rr[0] in (R_PPC_ADDR16_LO,) and op in (14, 24):
        s = e.syms[rr[1]]
        if ro_section(e, s.shndx):
            return (s.shndx, s.value + rr[2])
        return None
    if op == 14 and row["disp"] is not None:
        k = base_slot(row)
        b = addr_of(F, uses_at, uses_at[d[0]].get(k, ()), depth + 1)
        if b is not None:
            return (b[0], b[1] + row["disp"])
    return None


def resolve_disps(T, C, ut, uc):
    """Displacements that differ: stack offsets must map one to one, pool loads must read the same bytes.
    Returns a SHAPE status, or None when every difference is explained."""
    t2c, c2t = {}, {}
    for i, (a, b) in enumerate(zip(T.rows, C.rows)):
        if a["disp"] is None or a["disp"] == b["disp"]:
            if a["disp"] is not None and base_reg(a) == "r1":
                if t2c.setdefault(a["disp"], b["disp"]) != b["disp"] or c2t.setdefault(b["disp"], a["disp"]) != a["disp"]:
                    return ("SHAPE:stack", ["stack offsets do not map one to one at +%#x" % (a["pc"] - T.start)])
            continue
        if base_reg(a) == "r1" and base_reg(b) == "r1":
            if t2c.setdefault(a["disp"], b["disp"]) != b["disp"] or c2t.setdefault(b["disp"], a["disp"]) != a["disp"]:
                return ("SHAPE:stack", ["stack offsets do not map one to one at +%#x" % (a["pc"] - T.start)])
            continue
        k = base_slot(a)
        pa = addr_of(T, ut, ut[i].get(k, ()))
        pb = addr_of(C, uc, uc[i].get(k, ()))
        op = a["w"] >> 26
        n = WIDTH.get(op, 4)
        if pa is None or pb is None or ro_bytes(T.e, pa[0], pa[1] + a["disp"], n) !=                 ro_bytes(C.e, pb[0], pb[1] + b["disp"], n):
            return ("SHAPE:disp", ["displacement %#x vs %#x at +%#x not explained" % (
                a["disp"], b["disp"], a["pc"] - T.start)])
    return None


def base_reg(row):
    k = base_slot(row)
    if k is None:
        return None
    sh = row["ins"].ops[k][0]
    return "r%d" % ((row["w"] >> sh) & 31)


IMPURE_NAMES = {"mfspr", "mfcr", "mfmsr", "mffs", "lmw", "lwarx"}


def is_pure(row):
    """A definition whose value depends only on its register operands (and its immediate): not a load, not a
    call's clobber, not a special-register read."""
    ins = row["ins"]
    if ins.kind in ("call", "icall", "tail"):
        return False
    op = row["w"] >> 26
    if op in D_LOAD or op in (56, 57) or ins.name in IMPURE_NAMES:
        return False
    if op == 31 and ((row["w"] >> 1) & 0x3FF) in X_LOAD:
        return False
    if op == 4 and ((row["w"] >> 1) & 0x3F) in (6, 38):
        return False
    return True


class Valuer:
    """Value numbers of definitions: a pure instruction's value is its opcode key plus the values its operands
    read (integer add chains flattened, commutative operands sorted), so identical constants or recomputations
    scheduled in another order compare equal. Loads, call results and entry values stay positional. Both sides
    share one intern table."""

    def __init__(self, F, uses_at, table, dnorm):
        self.F, self.u, self.t, self.dnorm = F, uses_at, table, dnorm
        self.memo = {}
        self.busy = set()
        self.cyclic = self.find_cycles()

    def operand_defs(self, i):
        row = self.F.rows[i]
        return [self.look_through(row, s, self.u[i][s]) for s, rn in row["uses"]]

    def find_cycles(self):
        """Definitions on a dependence cycle (loop-carried values such as counters and running pointers): they
        keep positional names, so the numbering does not depend on where a walk enters the loop."""
        nodes = []
        for i, r in enumerate(self.F.rows):
            if is_pure(r):
                for sl, rn in r["defs"]:
                    nodes.append((i, sl))
        succ = {}
        for d in nodes:
            out = set()
            for ds in self.operand_defs(d[0]):
                for x in ds:
                    if x[0] != "E" and is_pure(self.F.rows[x[0]]):
                        out.add(x)
            succ[d] = sorted(out, key=repr)
        index, low, onst, st, cyc = {}, {}, set(), [], set()
        cnt = [0]
        for root in nodes:
            if root in index:
                continue
            work = [(root, 0)]
            while work:
                v, k = work.pop()
                if k == 0:
                    index[v] = low[v] = cnt[0]
                    cnt[0] += 1
                    st.append(v)
                    onst.add(v)
                nxt = succ.get(v, [])
                if k < len(nxt):
                    work.append((v, k + 1))
                    w = nxt[k]
                    if w not in index:
                        work.append((w, 0))
                    elif w in onst:
                        low[v] = min(low[v], index[w])
                    continue
                if low[v] == index[v]:
                    comp = []
                    while True:
                        w = st.pop()
                        onst.discard(w)
                        comp.append(w)
                        if w == v:
                            break
                    if len(comp) > 1 or v in succ.get(v, []):
                        cyc.update(comp)
                if work:
                    parent = work[-1][0]
                    low[parent] = min(low[parent], low[v])
        return cyc

    def intern(self, x):
        v = self.t.get(x)
        if v is None:
            v = self.t[x] = len(self.t)
        return v

    def look_through(self, row, slot, defs):
        """A rotate-and-mask reads only some bits of its source: an earlier mask (clrlwi, rlwinm with no
        rotation) or sign extension that keeps every bit it reads does not change the result, so read through
        it (a u8/u16 narrowing the original applies and ours does not, or the other way round)."""
        w = row["w"]
        if w >> 26 != 21 or slot != 0 or len(defs) != 1:
            return defs
        d = next(iter(defs))
        if d[0] == "E":
            return defs
        sh, mb, me = (w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31
        m = eq.rot_mask(mb, me)
        need = ((m >> sh) | (m << (32 - sh))) & 0xFFFFFFFF if sh else m
        inner = self.F.rows[d[0]]
        x = inner["w"]
        keep = None
        if x >> 26 == 21 and not (x & 1) and ((x >> 11) & 31) == 0:
            keep = eq.rot_mask((x >> 6) & 31, (x >> 1) & 31)
        elif inner["ins"].name in ("extsh", "extsb") and not (x & 1):
            keep = 0xFFFF if inner["ins"].name == "extsh" else 0xFF
        if keep is None or need & ~keep & 0xFFFFFFFF:
            return defs
        src = self.u[d[0]].get(0)
        return self.look_through(row, slot, src) if src is not None else defs

    def vs(self, defs):
        return tuple(sorted(set(self.v(d) for d in sorted(defs, key=repr))))

    def v(self, d):
        if d[0] == "E":
            return self.intern(d)
        r = self.memo.get(d)
        if r is not None:
            return r
        i, slot = d
        row = self.F.rows[i]
        if not is_pure(row) or d in self.busy or d in self.cyclic:
            return self.intern(("P", i, slot))
        self.busy.add(d)
        name = row["ins"].name
        args = [(s, self.vs(self.look_through(row, s, self.u[i][s]))) for s, rn in row["uses"]]
        w = row["w"]
        if name == "mr" or (name == "fmr" and not (w & 1)):
            # mr / fmr: a copy holds its source's value
            src = args[0][1]
            r = src[0] if len(src) == 1 else self.intern(("phi", src))
        elif name == "add" and isinstance(slot, int) and not (row["w"] & 1):
            leaves = []
            for s, x in args:
                inner = self.t.get(("add+leaves", x))
                leaves.extend(inner if inner is not None else [x])
            leaves = tuple(sorted(leaves))
            r = self.intern(("add+", leaves))
            self.t[("add+leaves", (r,))] = leaves
        else:
            if name in COMMUTATIVE:
                ints = sorted(x for s, x in args if isinstance(s, int))
                args = [x for x in args if not isinstance(x[0], int)] + [("c", x) for x in ints]
            r = self.intern(("V", row["sig"], self.dnorm[i], slot, tuple(args)))
        self.busy.discard(d)
        self.memo[d] = r
        return r


def add_interior(F, uses_at):
    """Indices of plain adds whose result only feeds other plain adds (inner nodes of a sum)."""
    users = collections.defaultdict(set)
    for i, u in enumerate(uses_at):
        for slot, defs in u.items():
            for d in defs:
                users[d].add(i)
    out = set()
    for i, r in enumerate(F.rows):
        if r["ins"].name == "add" and not (r["w"] & 1):
            us = users.get((i, 2))
            if us and all(F.rows[j]["ins"].name == "add" and not (F.rows[j]["w"] & 1) for j in us):
                out.add(i)
    return out


MEM_OPS = set(D_LOAD) | set(D_STORE) | {46, 47, 56, 57, 60, 61}


def mem_kind(row):
    """'L' for a load, 'B' for a barrier (store, call, update form, special register write), None otherwise."""
    ins = row["ins"]
    w = row["w"]
    op = w >> 26
    if ins.kind in ("call", "icall", "tail"):
        return "B"
    if op in D_STORE or op in (47, 60, 61) or ins.name in ("mtspr", "mtcrf", "mtmsr", "sync", "isync") \
            or ins.name.startswith("dcb"):
        return "B"
    if op in D_LOAD or op in (46, 56, 57):
        return "B" if op & 1 and op in D_LOAD else "L"
    if op == 31:
        xo = (w >> 1) & 0x3FF
        if xo in X_STORE:
            return "B"
        if xo in X_LOAD:
            return "B" if xo in X_LOAD_UPD else "L"
    if op == 4 and ((w >> 1) & 0x3F) in (6, 38):
        return "L"
    if op == 4 and ((w >> 1) & 0x3F) in (7, 39):
        return "B"
    return None


def pair_key(F, uses_at, i):
    """Opcode key of an instruction for pairing rescheduled instructions: its signature plus what a displacement
    addresses (the pool bytes for a read-only data base, else the displacement itself)."""
    r = F.rows[i]
    if r["disp"] is None:
        return (r["sig"], None)
    k = base_slot(r)
    pa = addr_of(F, uses_at, uses_at[i].get(k, ())) if k is not None else None
    if pa is not None:
        return (r["sig"], "pool", ro_bytes(F.e, pa[0], pa[1] + r["disp"], WIDTH.get(r["w"] >> 26, 4)))
    if base_reg(r) == "r1":
        # stack slots may be laid out differently (conversion temporaries, spills): paired by context, then
        # resolve_disps checks that the offsets map one to one
        return (r["sig"], "stack")
    return (r["sig"], r["disp"])


def colours(F, uses_at, table, rounds=3):
    """Context colours of instructions (Weisfeiler-Lehman style): opcode key, then refined by the colours of the
    instructions that define what each operand reads and of the instructions that read what it defines. Used to
    pair rescheduled instructions that share an opcode key."""
    n = len(F.rows)
    users = [[] for _ in range(n)]
    for i, u in enumerate(uses_at):
        for slot, defs in u.items():
            for d in defs:
                if d[0] != "E":
                    users[d[0]].append((i, slot))

    def intern(x):
        v = table.get(x)
        if v is None:
            v = table[x] = len(table)
        return v
    col = [intern(("k", repr(pair_key(F, uses_at, i)))) for i in range(n)]
    out = [col]
    for _ in range(rounds):
        new = []
        for i in range(n):
            ins = tuple(sorted((repr(slot), tuple(sorted(repr(d) if d[0] == "E" else repr((col[d[0]], d[1]))
                                                         for d in defs)))
                               for slot, defs in uses_at[i].items()))
            outs = tuple(sorted((col[j], repr(sl)) for j, sl in users[i]))
            new.append(intern((col[i], ins, outs)))
        col = new
        out.append(col)
    return out


def block_perm(T, C, leaders, ut, uc):
    """None when the instructions match in order. Otherwise, inside each basic block, pair our instructions
    with the original's of the same opcode key (scheduling: MWCC moves independent instructions); returns
    perm[our index] = original index, or a SHAPE status when a block's instructions differ as a multiset, or
    when the pairing moves a load across a store or call (memory order is not modelled)."""
    n = len(T.rows)
    if all(a["sig"] == b["sig"] for a, b in zip(T.rows, C.rows)):
        return None
    starts = sorted(set(x // 4 for x in leaders) | {n})
    perm = list(range(n))
    cols = None
    for bs, be in zip(starts, starts[1:]):
        ka = [pair_key(T, ut, i) for i in range(bs, be)]
        kb = [pair_key(C, uc, i) for i in range(bs, be)]
        if [k[0] for k in ka] == [k[0] for k in kb]:
            continue
        if sorted(map(repr, ka)) != sorted(map(repr, kb)):
            i = next(i for i in range(bs, be) if T.rows[i]["sig"] != C.rows[i]["sig"])
            return ("SHAPE:ops", ["first difference at +%#x (%s vs %s)" % (
                T.rows[i]["pc"] - T.start, T.rows[i]["ins"].name, C.rows[i]["ins"].name)])
        if cols is None:
            table = {}
            cols = (colours(T, ut, table), colours(C, uc, table))
        # pair by the finest context colour first, then coarser ones; inside a colour the k-th of ours goes with
        # the k-th of the original (a shifted run of like instructions keeps its order)
        taken, done = set(), set()
        for lvl in range(len(cols[0]) - 1, -1, -1):
            ca, cb = cols[0][lvl], cols[1][lvl]
            free = collections.defaultdict(list)
            for i in range(bs, be):
                if i not in taken:
                    free[ca[i]].append(i)
            want = collections.Counter(cb[j] for j in range(bs, be) if j not in done)
            for j in range(bs, be):
                if j in done:
                    continue
                lst = free.get(cb[j])
                if not lst:
                    continue
                # at a fine level, a colour whose counts differ between the sides is ambiguous: leave it to
                # coarser levels
                if lvl > 0 and len(lst) != want[cb[j]]:
                    continue
                i = lst.pop(0)
                want[cb[j]] -= 1
                perm[j] = i
                taken.add(i)
                done.add(j)
        if len(done) != be - bs:
            return ("SHAPE:ops", ["could not pair the instructions of the block at +%#x" % (T.rows[bs]["pc"] - T.start)])
        bad = mem_order(T, ut, perm, bs, be)
        if bad:
            return bad
    return perm


def mem_order(T, ut, perm, bs, be):
    """None when no load or store moved across a store or call it may alias; else a SHAPE status."""
    pos = {perm[j]: j for j in range(bs, be)}
    mems = [(i, mem_kind(T.rows[i])) for i in range(bs, be)]
    mems = [x for x in mems if x[1] is not None]
    for p in range(len(mems)):
        for q in range(p + 1, len(mems)):
            (i1, k1), (i2, k2) = mems[p], mems[q]
            if k1 == "L" and k2 == "L":
                continue
            if pos[i1] < pos[i2]:
                continue
            if not independent(T, ut, i1, i2):
                return ("SHAPE:memorder", ["+%#x and +%#x change order and may touch the same memory" % (
                    T.rows[i1]["pc"] - T.start, T.rows[i2]["pc"] - T.start)])
    return None


def independent(F, uses_at, i1, i2):
    """Two memory accesses of one side that cannot overlap: a read-only pool load and anything, two stack slots
    or two displacements off the same base value whose byte ranges are disjoint, or a stack slot and an access
    through a pointer that does not come from r1 (MWCC's own alias rule: it moves such pairs too)."""
    acc = []
    for i in (i1, i2):
        r = F.rows[i]
        op = r["w"] >> 26
        if r["ins"].kind is not None or op not in WIDTH or r["disp"] is None:
            return False
        k = base_slot(r)
        if k is None:
            return False
        defs = uses_at[i].get(k, frozenset())
        pool = addr_of(F, uses_at, defs) is not None
        acc.append((base_reg(r) == "r1", defs, r["disp"], WIDTH[op], pool, op in D_LOAD))
    (s1, d1, o1, w1, p1, l1), (s2, d2, o2, w2, p2, l2) = acc
    if (p1 and l1) or (p2 and l2):
        return True
    disjoint = o1 + w1 <= o2 or o2 + w2 <= o1
    if s1 and s2:
        return disjoint
    if s1 != s2:
        return True
    return d1 == d2 and disjoint


class _View:
    pass


def permuted(C, uc, perm):
    """Our function seen in the original's instruction order: rows, uses and definition ids renumbered."""
    n = len(C.rows)
    v = _View()
    v.e, v.f, v.start, v.end, v.unsup = C.e, C.f, C.start, C.end, None
    v.rows = [None] * n
    u2 = [None] * n

    def tr(defs):
        return frozenset(d if d[0] == "E" else (perm[d[0]], d[1]) for d in defs)
    for j in range(n):
        v.rows[perm[j]] = C.rows[j]
        u2[perm[j]] = {k: tr(x) for k, x in uc[j].items()}
    return v, u2


def compare(T, C):
    """(status, findings). Findings: (severity 'H'/'s', pc offset, text)."""
    if T.unsup or C.unsup:
        return "UNSUP", ["%s: unmodelled word %08x at +%#x" % ("orig" if T.unsup else "ours",
                                                              (T.unsup or C.unsup)[1],
                                                              (T.unsup or C.unsup)[0] - (T if T.unsup else C).start)]
    if len(T.rows) != len(C.rows):
        return "SHAPE:count", []
    at, ac = eq.Analyzer(T.e, C.e, T.e), eq.Analyzer(C.e, T.e, T.e)
    lt, st, jt = at.decode_cfg(T.f)
    lc, sc, jc = ac.decode_cfg(C.f)
    norm = lambda L, F: [p - F.start for p in L]  # noqa: E731
    if norm(lt, T) != norm(lc, C) or len(jt) != len(jc):
        return "SHAPE:cfg", []
    ut = reaching(T, lt, st, jt)
    uc = reaching(C, lc, sc, jc)
    perm = block_perm(T, C, norm(lt, T), ut, uc)
    if isinstance(perm, tuple):
        return perm
    if perm is None:
        return evaluate(T, C, ut, uc)[:2]
    best = evaluate_perm(T, C, ut, uc, perm)
    if best[0] == "HIT":
        best = repair(T, C, ut, uc, perm, norm(lt, T), best)
    return best[:2]


def evaluate_perm(T, C, ut, uc, perm):
    cv, ucv = permuted(C, uc, perm)
    return evaluate(T, cv, ut, ucv)


def repair(T, C, ut, uc, perm, leaders, best):
    """Rescheduled instructions with the same opcode key may have been paired the wrong way round: try
    swapping such pairs and keep a swap that leaves fewer differing instructions (a real difference cannot be
    explained away this way: a wrongly paired instruction differs in its own operands)."""
    n = len(T.rows)
    starts = sorted(set(x // 4 for x in leaders) | {n})
    groups = []
    for bs, be in zip(starts, starts[1:]):
        if all(perm[j] == j for j in range(bs, be)):
            continue
        byk = collections.defaultdict(list)
        for j in range(bs, be):
            byk[repr(pair_key(C, uc, j))].append(j)
        for js in byk.values():
            if len(js) > 1:
                groups.append((bs, be, js))
    budget = 300
    improved = True
    while improved and budget > 0:
        improved = False
        for bs, be, js in groups:
            for x in range(len(js)):
                for y in range(x + 1, len(js)):
                    if budget <= 0:
                        break
                    budget -= 1
                    j1, j2 = js[x], js[y]
                    perm[j1], perm[j2] = perm[j2], perm[j1]
                    if mem_order(T, ut, perm, bs, be) is None:
                        r = evaluate_perm(T, C, ut, uc, perm)
                        if r[2] < best[2]:
                            best = r
                            improved = True
                            continue
                    perm[j1], perm[j2] = perm[j2], perm[j1]
    return best


def evaluate(T, C, ut, uc):
    """(status, findings, number of differing instructions) for two functions in the same instruction order."""
    bad = resolve_disps(T, C, ut, uc)
    if bad:
        return bad + (1 << 30,)
    dnorm = [r["disp"] for r in T.rows]  # differing displacements were explained: name them by the original's
    table = {}
    vt = Valuer(T, ut, table, dnorm)
    vc = Valuer(C, uc, table, dnorm)
    interior_t, interior_c = add_interior(T, ut), add_interior(C, uc)
    finds = []
    flagged = set()  # instructions whose result already differs: later differences fed only by them are follow-ups
    ncascade = 0

    def differs(s):
        return vt.vs(ua[s]) != vc.vs(ub.get(s, frozenset()))

    def root(slots):
        """True when one of the differing operands is not explained by an earlier finding."""
        bad = [s for s in slots if differs(s)]
        if not bad:
            return True
        return any(not all(d[0] != "E" and d[0] in flagged for d in ua[s]) for s in bad)

    for i, (a, b) in enumerate(zip(T.rows, C.rows)):
        ua, ub = ut[i], uc[i]
        name = a["ins"].name
        comm = name in COMMUTATIVE
        hard_slots = [s for s in ua if not (isinstance(s, tuple) and s[0] == "soft")]
        if name == "add" and not (a["w"] & 1) and i in interior_t and i in interior_c:
            # integer add chains may be associated differently: compare the sum at the chain's root only
            if any(differs(s) for s in hard_slots):
                flagged.add(i)
            continue
        msg = None
        if is_pure(a) and a["defs"] and all(isinstance(sl, int) for sl, rn in a["defs"]) \
                and not a["soft"] and a["ins"].kind is None:
            # a pure instruction: compare what it computes (copies, add chains, masks that keep the bits read)
            sl = a["defs"][0][0]
            if vt.v((i, sl)) != vc.v((i, sl)):
                msg = (hard_slots, "%s computes from {%s} in orig, {%s} in ours" % (
                    name, " | ".join(fmt_defs(T, ua[s]) for s in hard_slots),
                    " | ".join(fmt_defs(C, ub.get(s, ())) for s in hard_slots)))
        else:
            if comm:
                ints = [s for s in hard_slots if isinstance(s, int)]
                xs = [ua[s] for s in ints]
                ys = [ub[s] for s in ints]
                if sorted(vt.vs(x) for x in xs) != sorted(vc.vs(y) for y in ys):
                    msg = (ints, "%s operands read {%s} in orig, {%s} in ours" % (
                        name, " | ".join(fmt_defs(T, x) for x in xs), " | ".join(fmt_defs(C, y) for y in ys)))
                hard_slots = [s for s in hard_slots if not isinstance(s, int)]
            for s in hard_slots:
                if msg is None and differs(s):
                    msg = ([s], "%s %s reads %s in orig, %s in ours" % (
                        name, ("operand %d" % s) if isinstance(s, int) else s, fmt_defs(T, ua[s]),
                        fmt_defs(C, ub.get(s, ()))))
        if msg is not None:
            flagged.add(i)
            if root(msg[0]):
                finds.append(("H", a["pc"] - T.start, msg[1]))
            else:
                ncascade += 1
        for s in ua:
            if isinstance(s, tuple) and s[0] == "soft" and differs(s):
                # an argument of an indirect/varargs call or the value left at a return: only a difference
                # where both sides set the register in this function
                if any(d[0] != "E" for d in ua[s]) and any(d[0] != "E" for d in ub.get(s, ())) and root([s]):
                    finds.append(("s", a["pc"] - T.start, "%s %s reads %s in orig, %s in ours" % (
                        name, s[1], fmt_defs(T, ua[s]), fmt_defs(C, ub.get(s, ())))))
    if ncascade:
        finds.append(("i", 0, "%d more instruction(s) differ only through the findings above" % ncascade))
    hard = [x for x in finds if x[0] == "H"]
    return ("HIT" if hard else ("SOFT" if any(x[0] == "s" for x in finds) else "OK")), finds, len(flagged)


# --------------------------------------------------------------------------------------------- driver

def check_pair(tp, cp, names, build="build/GYFEA4"):
    T, C = eq.Elf(tp), eq.Elf(cp)
    t0, c0 = T.text, C.text
    amap = bc.global_arity(build)
    rmap = global_returns(build)
    if "/effect/" in tp.replace("\\", "/"):
        amap = bc.arity_map([T], amap)
        rmap = scan_returns([T], rmap)
    res = {}
    for name in names:
        bc.use_section(T, t0)
        bc.use_section(C, c0)
        for X in (T, C):
            if name not in X.func_by_name:
                sh = bc.code_section_of(X, name)
                if sh is not None:
                    bc.use_section(X, sh)
        tf, cf = bc.find_cf(T, C, name)
        if tf is None or cf is None:
            res[name] = ("MISSING", [])
            continue
        if tf.size != cf.size:
            res[name] = ("SHAPE:count", [])
            continue
        at, ac = eq.Analyzer(T, C, T), eq.Analyzer(C, T, T)
        try:
            res[name] = compare(Func(T, tf, at, amap, rmap.get(tf.name)), Func(C, cf, ac, amap, rmap.get(tf.name)))
        except RuntimeError as ex:
            res[name] = ("UNSUP", [str(ex)])
    return res


_RETMAP = {}
RETMAP_VERSION = 1


def scan_returns(objs, base=None):
    """Callee name -> set of return registers ('r3', 'f1') some call site reads before writing them, over the
    functions of the given (original) objects; names with call sites but no such read map to an empty set."""
    out = {k: set(v) for k, v in (base or {}).items()}
    for e in objs:
        if e.text is None:
            continue
        data = e.sec_bytes(e.text)
        rel = e.relocs.get(e.text, {})
        for f in e.funcs:
            fs, fe = f.value, f.value + f.size
            for pc in range(fs, fe, 4):
                w = struct.unpack(">I", data[pc:pc + 4])[0]
                if w >> 26 != 18 or not (w & 1):
                    continue
                nm = bc.callee_of(e, rel, pc, w, fs, fe)
                if nm is None:
                    continue
                got = out.setdefault(nm, set())
                live = {3: "r3", 33: "f1"}
                for q in range(pc + 4, min(fe, pc + 4 + 4 * 48), 4):
                    x = struct.unpack(">I", data[q:q + 4])[0]
                    o = x >> 26
                    if o in (16, 18, 19):
                        # a branch ends the straight scan; a return reads r3/f1 only as the caller's own result
                        break
                    U, D = bc.uses_defs(x)
                    for r in list(live):
                        if r in U:
                            got.add(live.pop(r))
                        elif r in D:
                            live.pop(r)
                    if not live:
                        break
    return out


def global_returns(build):
    if build in _RETMAP:
        return _RETMAP[build]
    paths = []
    for dp, dn, fn in os.walk(os.path.join(build, "obj")):
        for x in fn:
            if x.endswith(".o"):
                paths.append(os.path.join(dp, x))
    stamp = max((os.path.getmtime(p) for p in paths), default=0)
    cache = os.path.join(build, "defuse_returns.json")
    if os.path.exists(cache):
        try:
            j = json.load(open(cache))
            if j.get("stamp") == stamp and j.get("n") == len(paths) and j.get("v") == RETMAP_VERSION:
                _RETMAP[build] = {k: set(v) for k, v in j["map"].items()}
                return _RETMAP[build]
        except (ValueError, KeyError):
            pass
    m = scan_returns([eq.Elf(p) for p in paths])
    json.dump({"stamp": stamp, "n": len(paths), "v": RETMAP_VERSION, "map": {k: sorted(v) for k, v in m.items()}},
              open(cache, "w"))
    _RETMAP[build] = m
    return m



# Known HITs that are not behaviour differences (read and classified by hand). Key: (unit, function).
KNOWN = {
    # fx_line_quads / fx_line_quads3: two independent fmuls swapped around an integer stw (target dx2 f0 then dy2 f2, ours dy2 then dx2): same sources and destinations, behaviour identical (2 scheduling words left, lane SL100, 2026-10-27)
    ("b017/effect/b017", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b018/effect/b018", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b020/effect/b020", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b021/effect/b021", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b022/effect/b022", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b024/effect/b024", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b029/effect/b029", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b030/effect/b030", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b098/effect/b098", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b101/effect/b101", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b153/effect/b153", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b158/effect/b158", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("z061/effect/z061", "fx_line_quads"): "swapped independent fmuls (SL100)",
    ("b082/effect/b082", "fx_line_quads3"): "swapped independent fmuls (SL100)",
    ("b137/effect/b137", "fx_line_quads3"): "swapped independent fmuls (SL100)",
    # map_draw_status_portraits: the two facility[i] byte reads form the same address with the commutative add's operands swapped (target addi i+0x1C then lbzx data, ours addi data+0x1C then lbzx i): data + i + 0x1C either way, behaviour identical (lane SL177, 2026-10-27)
    ("main/game/map", "map_draw_status_portraits"): "byte index add operands swapped (SL177)",
}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default="build/GYFEA4")
    ap.add_argument("--unit", help="regex on the unit name")
    ap.add_argument("--function", help="regex on the function name")
    ap.add_argument("--no-modules", action="store_true")
    ap.add_argument("--only-modules", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true", help="list every checked function and soft findings")
    ap.add_argument("--no-detail", action="store_true")
    ap.add_argument("--tsv")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--keep", action="store_true", help="selftest: keep the temporary objects")
    args = ap.parse_args()
    if args.selftest:
        sys.exit(selftest(args))
    rep = json.load(open(os.path.join(args.build, "report.json")))
    unit_re = re.compile(args.unit) if args.unit else None
    fn_re = re.compile(args.function) if args.function else None
    detail = not args.no_detail
    tot = collections.Counter()
    shape = collections.Counter()
    rows = []
    tsv = open(args.tsv, "w", newline="") if args.tsv else None
    for u in rep["units"]:
        nm = u["name"]
        tp, cp, ismod = bc.unit_paths(args.build, nm)
        if ismod and args.no_modules or not ismod and args.only_modules:
            continue
        if unit_re and not unit_re.search(nm):
            continue
        funcs = [f for f in u.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100]
        if fn_re:
            funcs = [f for f in funcs if fn_re.search(f["name"])]
        if not funcs or not os.path.exists(tp) or not os.path.exists(cp):
            continue
        res = check_pair(tp, cp, [f["name"] for f in funcs], args.build)
        cnt = collections.Counter()
        for f in funcs:
            st, finds = res[f["name"]]
            known = KNOWN.get((nm, f["name"]))
            if st == "HIT" and known:
                st = "KNOWN"
            col = st.split(":")[0]
            if col == "SHAPE":
                shape[st.split(":")[1]] += 1
            cnt[col] += 1
            if tsv:
                tsv.write("\t".join((nm, f["name"], "%.2f" % f.get("fuzzy_match_percent", 0), st,
                                     " | ".join("+%#x %s" % (x[1], x[2]) for x in finds if x[0] == "H"))) + "\n")
            show = (st == "HIT" or (args.verbose and col in ("OK", "SOFT", "KNOWN", "UNSUP"))
                    or (fn_re is not None and args.verbose))
            if detail and (show or (fn_re is not None)):
                print("%s %s [%.2f%%]: %s%s" % (nm, f["name"], f.get("fuzzy_match_percent", 0), st,
                                               ("  (known: %s)" % known) if known else ""))
                for x in finds:
                    if isinstance(x, str):
                        print("    " + x)
                    elif x[0] == "i":
                        print("    (%s)" % x[2])
                    elif x[0] == "H" or args.verbose or fn_re is not None:
                        print("    %s +%#x %s" % x)
        rows.append((nm, cnt))
        tot.update(cnt)
    if tsv:
        tsv.close()
    print()
    print("%-34s %6s %6s %6s %6s %6s %6s %8s" % ("unit", "OK", "SOFT", "HIT", "KNOWN", "SHAPE", "UNSUP", "MISSING"))
    for nm, c in rows:
        if c["HIT"] or args.verbose:
            print("%-34s %6d %6d %6d %6d %6d %6d %8d" % (nm, c["OK"], c["SOFT"], c["HIT"], c["KNOWN"], c["SHAPE"],
                                                     c["UNSUP"], c["MISSING"]))
    print("%-34s %6d %6d %6d %6d %6d %6d %8d" % ("TOTAL", tot["OK"], tot["SOFT"], tot["HIT"], tot["KNOWN"],
                                             tot["SHAPE"], tot["UNSUP"], tot["MISSING"]))
    print("SHAPE (not checked): %s" % ", ".join("%s %d" % kv for kv in sorted(shape.items())))


# --------------------------------------------------------------------------------------------- selftest

# Each fixture rewrites today's source with a text replacement (behav_check's fixture format), compiles the unit
# with its own build.ninja command line into a temporary object, and expects a verdict for the function:
#   expect="HIT"  a behaviour difference this tool must flag (and the instructions must still match modulo
#                 registers, else the fixture proves nothing)
#   expect="OK"   a pure register renaming or rescheduling that must pass clean, and must really differ from
#                 the original (else it proves nothing)
FIXTURES = [
    dict(name="battle.c battle_flee_roll: flee chance compared the wrong way round (fixed in 87945bbb, lane G9)",
         unit="main/game/battle", file="src/game/battle.c", function="battle_flee_roll", expect="HIT",
         repl=[("return b->unk3F4 > (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f));",
                "return b->unk3F4 < (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f));")]),
    dict(name="band2 draw stores 0 where the original stores w->cb[] (fixed in 1e3ef5b1; behav_check's fixture)",
         unit="b008/effect/b008", file="src/effect/lib/ring/fx_band2_draw.inc", function="fx_band2_draw",
         expect="HIT",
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
    dict(name="synthetic: the operands of a subtraction swapped (battle_flee_roll, same instructions)",
         unit="main/game/battle", file="src/game/battle.c", function="battle_flee_roll", expect="HIT",
         repl=[("b->unk3F4 = b->unk3F4 - (0xFF - m->slot->stats.unk4);",
                "b->unk3F4 = (0xFF - m->slot->stats.unk4) - b->unk3F4;")]),
    dict(name="register renaming: a declaration moved (battle_flee_roll, r28/r29 swapped)",
         unit="main/game/battle", file="src/game/battle.c", function="battle_flee_roll", expect="OK",
         repl=[("    BattleState* b = &g_battle;\n    s32 i;\n    s32 other = side ^ 1;\n    s32 t;\n"
                "    BattleMonster* m;\n",
                "    BattleMonster* m;\n    BattleState* b = &g_battle;\n    s32 i;\n    s32 other = side ^ 1;\n"
                "    s32 t;\n")]),
    dict(name="scheduling: a loop's li and mr issued in the other order (battle_flee_roll)",
         unit="main/game/battle", file="src/game/battle.c", function="battle_flee_roll", expect="OK",
         repl=[("for (i = 0, m = mb; i < 3; i++, m++)", "for (m = mb, i = 0; i < 3; i++, m++)")]),
]


def func_bytes(path, name):
    e = eq.Elf(path)
    if name not in e.func_by_name:
        sh = bc.code_section_of(e, name)
        if sh is not None:
            bc.use_section(e, sh)
    f = e.func_by_name.get(name)
    return None if f is None else e.sec_bytes(e.text)[f.value:f.value + f.size]


def selftest(args):
    build = args.build
    tmp = os.path.relpath(tempfile.mkdtemp(prefix="defuse_", dir=build))
    fails = 0
    for fx in FIXTURES:
        tp, cp, _ = bc.unit_paths(build, fx["unit"])
        fn = fx["function"]
        try:
            out = bc.build_fixture(fx, build, tmp)
        except RuntimeError as ex:
            print("FAIL %s\n      %s" % (fx["name"], ex))
            fails += 1
            continue
        st, finds = check_pair(tp, out, [fn], build)[fn]
        same = func_bytes(tp, fn) == func_bytes(out, fn)
        ok = (st == fx["expect"]) and not same
        if ok:
            others = ""
            if st == "HIT":
                rb = bc.check_pair(tp, out, [fn], build).get(fn)
                others = " (equiv_check: %s, behav_check: %s)" % (
                    bc.equiv_status(tp, out, fn),
                    "?" if rb is None else ("HIT" if any(d[0] == "H" for d in rb[0]) else
                                            "SOFT" if any(d[0] == "s" for d in rb[0]) else "OK"))
            print("PASS %s: %s%s" % (fx["name"], st, others))
            for x in finds[:3]:
                print("      %s +%#x %s" % x if x[0] != "i" else "      (%s)" % x[2])
        else:
            fails += 1
            print("FAIL %s: got %s%s, expected %s" % (fx["name"], st, " (identical to the original)" if same else "",
                                                      fx["expect"]))
            for x in finds[:6]:
                print("      %s +%#x %s" % x)
    if not args.keep:
        for x in os.listdir(tmp):
            os.remove(os.path.join(tmp, x))
        os.rmdir(tmp)
    else:
        print("objects kept in", tmp)
    print("selftest: %d of %d fixtures as expected" % (len(FIXTURES) - fails, len(FIXTURES)))
    return 1 if fails else 0


if __name__ == "__main__":
    main()
