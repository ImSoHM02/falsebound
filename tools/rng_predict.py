#!/usr/bin/env python3
"""Predictor for the game's outcome random generator, HSD_Rand (docs/game-engine.md 1.4 and 7.4, docs/speedrun-notes.md "The RNG").

The generator is the linear congruential one of `sysdolphin/baselib/random.c`:

    seed = seed * 214013 + 2531011   (mod 2**32)      HSD_Rand() returns seed >> 16 (0..65535)

It starts at 1 at power-on (no code seeds it), steps once per vertical retrace (`vi_retrace_callback`, 60 a second, so 2 per
game frame) and once per draw. Its state is the u32 at 0x802849B8 on the USA disc (`seed` in random.c's .sdata; the pointer
`HSD_RandSeedPtr` at 0x802849BC points at it). The state read from memory is the state after the last step.

    rng_predict.py next   --seed 0x1234ABCD [-n 20] [--luck 30]     the next N values and what the common rolls make of them
    rng_predict.py frames --seed S [--frames 30] [--draws K] [--nth J] [--luck L]
                                                    the J-th draw (from 1) of a frame that is started D frames later, for D = 0..,
                                                    when every frame steps the state 2 (retraces) + K (other draws) times
    rng_predict.py boot   --steps N                 the state after N steps from the power-on seed 1
    rng_predict.py dist   --seed A --to B [--max N] how many steps lead from state A to state B (retraces + draws)
    rng_predict.py recover V1 V2 [V3 ...]           the states whose next draws return V1, V2, ... (from observed values)
    rng_predict.py selftest

A roll "1 in N" is `(s32)(N * ((f32) v / 65536.0f)) == 0` (single-precision, as the game computes it); "%" columns are the
integer forms the map code uses (`v % (n + 1)`). No game data is read.
"""
import argparse
import struct
import sys

A = 214013
C = 2531011
M = 0xFFFFFFFF
ADDR_SEED = 0x802849B8      # USA (GYFEA4): random.c `seed`
ADDR_SEED_PTR = 0x802849BC  # HSD_RandSeedPtr
ADDR_LIBC_NEXT = 0x80284700  # MSL rand.c `next` (libc rand: visual effects only)


def step(s):
    return (s * A + C) & M


def value(s):
    """The value a draw from state s returns (the draw steps first)."""
    return step(s) >> 16


def jump(s, n):
    """s stepped n times (affine power by squaring); a negative n steps back (the period is 2^32)."""
    n %= 1 << 32
    a, c = 1, 0          # accumulated map x -> a*x + c
    pa, pc = A, C        # map of 2^k steps
    while n:
        if n & 1:
            a, c = (a * pa) & M, (c * pa + pc) & M
        pa, pc = (pa * pa) & M, (pc * pa + pc) & M
        n >>= 1
    return (a * s + c) & M


def f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def roll(n, v):
    """(s32)(n * ((f32) v / 65536.0f)): 0..n-1, single precision as the game computes it."""
    return int(f32(n * f32(v / 65536.0)))


def describe(v, luck=None):
    """The common rolls of one value (see docs/speedrun-notes.md for where each one is drawn)."""
    cols = []
    cols.append('%5d' % v)
    cols.append('%4d' % roll(1000, v))               # permille: crit, hit/dodge, status end
    cols.append('%3d' % roll(100, v))                # percent: flee, drain
    cols.append('%+4d' % (roll(201, v) - 100))       # damage: +-1 percent steps of ATK/100
    cols.append('%+3d' % (roll(51, v) - 25))         # initiative jitter in percent
    one = ''.join(k if roll(n, v) == 0 else '.' for k, n in (('2', 2), ('3', 3), ('5', 5), ('6', 6), ('X', 10)))
    cols.append(one)
    cols.append('%d' % (v % 7))                      # script random flag 0..6 (opcode 18 with max 6)
    cols.append('%3d' % (v % 101))                   # trader roll at map start (<= chance)
    if luck is not None:
        pm = roll(1000, v)
        crit = 'C' if (luck * 10) // 2 > pm else '.'
        hit = 'H' if pm >= (luck * 10) // 2 else 'd'
        hitg = 'H' if pm >= luck * 20 else 'd'
        cols.append(crit + hit + hitg)
    return '  '.join(cols)


HEAD = 'value  pmil pct  dmg  ini  1in:2356X  %7 %101'
HEAD_LUCK = '  crit/hit/hit-vs-guard'


def cmd_next(a):
    s = a.seed
    print('state %08x (draw k returns the value of the k-th step after it)' % s)
    print('  k  state     ' + HEAD + (HEAD_LUCK if a.luck is not None else ''))
    for k in range(1, a.n + 1):
        v = value(s)
        s = step(s)
        print('%3d  %08x  %s' % (k, s, describe(v, a.luck)))


def cmd_frames(a):
    per = 2 + a.draws
    print('state %08x, %d steps a frame (2 retraces + %d draws), draw %d of the frame' % (a.seed, per, a.draws, a.nth))
    print('  D  ' + HEAD + (HEAD_LUCK if a.luck is not None else ''))
    for d in range(a.frames + 1):
        s = jump(a.seed, d * per + a.nth - 1)
        print('%3d  %s' % (d, describe(value(s), a.luck)))


def cmd_boot(a):
    print('%08x' % jump(1, a.steps))


def cmd_dist(a):
    s = a.seed
    for n in range(a.max + 1):
        if s == a.to:
            print(n)
            return 0
        s = step(s)
    print('not within %d steps' % a.max)
    return 1


def cmd_recover(a):
    vals = a.values
    found = []
    for low in range(1 << 16):
        s1 = (vals[0] << 16) | low          # the state right after the first draw
        s = s1
        ok = True
        for v in vals[1:]:
            s = step(s)
            if s >> 16 != v:
                ok = False
                break
        if ok:
            found.append(s)
    for s in found:
        print('%08x  (state after the last of the %d draws)' % (s, len(vals)))
    if not found:
        print('no state gives these values in a row')
    return 0 if found else 1


def selftest():
    ok = True

    def check(c, what):
        nonlocal ok
        print(('PASS ' if c else 'FAIL ') + what)
        ok = ok and c

    check(step(1) == 2745024, 'one step from 1')
    check(value(1) == 2745024 >> 16, 'first draw from 1')
    s = 0xDEADBEEF
    t = s
    for _ in range(1000):
        t = step(t)
    check(jump(s, 1000) == t, 'jump-ahead equals 1000 steps')
    check(jump(s, 0) == s, 'jump 0')
    check(jump(t, -1000) == s and jump(s, -1) == jump(s, (1 << 32) - 1), 'jump back')
    check(roll(1000, 65535) == 999 and roll(201, 65535) == 200 and roll(3, 0) == 0, 'roll ranges')
    check(roll(3, 21845) == 0 and roll(3, 21846) == 1, 'roll(3) boundary at 21846')
    vs = []
    u = 0x12345678
    for _ in range(3):
        vs.append(value(u))
        u = step(u)
    found = []
    for low in range(1 << 16):
        x = (vs[0] << 16) | low
        if (step(x) >> 16) == vs[1] and (step(step(x)) >> 16) == vs[2]:
            found.append(step(step(x)))
    check(u in found, 'recover from three values')
    return 0 if ok else 1


def num(x):
    return int(x, 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('next')
    p.add_argument('--seed', type=num, required=True)
    p.add_argument('-n', type=int, default=20)
    p.add_argument('--luck', type=int)
    p = sub.add_parser('frames')
    p.add_argument('--seed', type=num, required=True)
    p.add_argument('--frames', type=int, default=30)
    p.add_argument('--draws', type=int, default=0, help='other draws a frame (0 in an idle battle menu)')
    p.add_argument('--nth', type=int, default=1, help='which draw of the frame (1 = the first)')
    p.add_argument('--luck', type=int)
    p = sub.add_parser('boot')
    p.add_argument('--steps', type=int, required=True)
    p = sub.add_parser('dist')
    p.add_argument('--seed', type=num, required=True)
    p.add_argument('--to', type=num, required=True)
    p.add_argument('--max', type=int, default=100000)
    p = sub.add_parser('recover')
    p.add_argument('values', type=num, nargs='+')
    sub.add_parser('selftest')
    a = ap.parse_args()
    if a.cmd == 'next':
        return cmd_next(a)
    if a.cmd == 'frames':
        return cmd_frames(a)
    if a.cmd == 'boot':
        return cmd_boot(a)
    if a.cmd == 'dist':
        return cmd_dist(a)
    if a.cmd == 'recover':
        if len(a.values) < 2:
            print('give at least two values')
            return 2
        return cmd_recover(a)
    return selftest()


if __name__ == '__main__':
    sys.exit(main() or 0)
