/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project.
 *
 * GAME_DIV / GAME_MOD / GAME_DIVU / GAME_MODU: integer division and remainder with a divisor that can be zero.
 * Used by the game code, the sound driver and HSD; the effect library's FX_DIV / FX_MOD (effect/lib/fxdiv.h) are the
 * same operations. The sites and their verdicts are listed in docs/game-engine.md 7.1.
 */
#ifndef GAME_GDIV_H
#define GAME_GDIV_H

#include <dolphin/types.h>

/*
 * On the console `a / n` and `a % n` compile to divw / divwu (plus mullw and subf for the remainder), and the Gekko
 * does not trap: for n == 0 (and, signed, for INT_MIN / -1) divw gives -1 when the dividend is negative and 0
 * otherwise (Dolphin's Interpreter::divwx), divwu gives 0, so the remainder (a - (a / n) * n) is the dividend for a
 * non-negative one. x64 idiv / div trap. Use these macros for every divisor that is not a non-zero constant and not
 * provably non-zero (a constant divisor compiles to multiplications). On CodeWarrior they are the plain operators, so
 * the generated code is unchanged; under TARGET_PC they return the console's results. Each argument is evaluated once.
 *
 * GAME_DIV / GAME_MOD are for the signed divw sites, GAME_DIVU / GAME_MODU for the unsigned divwu sites (both
 * operands unsigned in the C source). On CodeWarrior the operand types decide as always; under TARGET_PC the macro
 * decides, so pick the one that matches the compiled instruction (build/cw/worker_tools/effect_modules/run12/divscan.py
 * lists them).
 */
#ifdef TARGET_PC
static inline s32 game_div_pc(s32 a, s32 n)
{
    if (n == 0 || (n == -1 && a == (-2147483647 - 1))) {
        return a < 0 ? -1 : 0;
    }
    return a / n;
}
static inline s32 game_mod_pc(s32 a, s32 n)
{
    /* a - (a / n) * n with the console's quotient, in wrapping arithmetic */
    return (s32)((u32)a - (u32)game_div_pc(a, n) * (u32)n);
}
static inline u32 game_divu_pc(u32 a, u32 n)
{
    return n == 0 ? 0 : a / n;
}
static inline u32 game_modu_pc(u32 a, u32 n)
{
    return n == 0 ? a : a % n;
}
#define GAME_DIV(a, n) game_div_pc((a), (n))
#define GAME_MOD(a, n) game_mod_pc((a), (n))
#define GAME_DIVU(a, n) game_divu_pc((a), (n))
#define GAME_MODU(a, n) game_modu_pc((a), (n))
#else
#define GAME_DIV(a, n) ((a) / (n))
#define GAME_MOD(a, n) ((a) % (n))
#define GAME_DIVU(a, n) ((a) / (n))
#define GAME_MODU(a, n) ((a) % (n))
#endif

#endif
