/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project.
 *
 * FX_DIV / FX_MOD: integer division with a divisor that can be zero (see docs/effect-lib.md, "Findings of the twelfth C run").
 * Included by effect/lib/fxlib.h and by the module sources that do not include it.
 */
#ifndef EFFECT_LIB_FXDIV_H
#define EFFECT_LIB_FXDIV_H

#include <dolphin/types.h>

/*
 * Signed integer division and remainder whose divisor can be zero (a work-area count that a module leaves at 0, a
 * random range from the distance of two coinciding points). On the console `a / n` and `a % n` compile to divw (plus
 * mullw/subf for the remainder) and the Gekko does not trap: for n == 0 (and for INT_MIN / -1) divw gives -1 when
 * the dividend is negative and 0 otherwise (Dolphin's Interpreter::divwx), so the quotient is 0 and the remainder is
 * the dividend for a non-negative dividend. x64 `idiv` traps, so the PC build goes through these functions and gets the
 * console's results. On CodeWarrior the macros are the plain operators (the generated code is unchanged). Use them for
 * every divisor that is not a non-zero constant (constant divisors compile to multiplications). Evaluates each
 * argument once.
 */
#ifdef TARGET_PC
static inline s32 fx_div_pc(s32 a, s32 n)
{
    if (n == 0 || (n == -1 && a == (-2147483647 - 1))) {
        return a < 0 ? -1 : 0;
    }
    return a / n;
}
static inline s32 fx_mod_pc(s32 a, s32 n)
{
    /* a - (a / n) * n with the console's quotient, in wrapping arithmetic */
    return (s32)((u32)a - (u32)fx_div_pc(a, n) * (u32)n);
}
#define FX_DIV(a, n) fx_div_pc((a), (n))
#define FX_MOD(a, n) fx_mod_pc((a), (n))
#else
#define FX_DIV(a, n) ((a) / (n))
#define FX_MOD(a, n) ((a) % (n))
#endif

#endif
