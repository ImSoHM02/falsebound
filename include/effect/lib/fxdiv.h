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
#include <game/gdiv.h>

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
/* The helpers are shared with the game code and the sound driver: game/gdiv.h (GAME_DIV, GAME_MOD). */
#define FX_DIV(a, n) GAME_DIV((a), (n))
#define FX_MOD(a, n) GAME_MOD((a), (n))

#endif
