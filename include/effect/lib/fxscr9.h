/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The screen-ribbon effect of b009 and b079 (src/effect/lib/scr9, the model-chain family of b032 with a screen-space
 * ribbon of 3 x 33 points instead of the big grid): the work area (at +0x30C of the controller) and the per-frame
 * scratch on the stack. Only the fields that the bodies in src/effect/lib/scr9 use are named.
 */
#ifndef EFFECT_LIB_FXSCR9_H
#define EFFECT_LIB_FXSCR9_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxScr9Work {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ GameTexBuf* tex;
    /* 0x0008 */ u8 pad8[0x3C - 0x8];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x25FC - 0x40];
    /* 0x25FC */ s32 spin1;          /* angular speeds of the two wobbles of the ribbon */
    /* 0x2600 */ s32 spin2;
    /* 0x2604 */ s32 fade;           /* 0..0x4000 */
    /* 0x2608 */ u8 pad2608[4];
    /* 0x260C */ u8 col_a[3];        /* colour of the first (additive-less) ribbon layer */
    /* 0x260F */ u8 amax_a;
    /* 0x2610 */ u8 col_b[3];        /* colour of the second layer */
    /* 0x2613 */ u8 amax_b;
} FxScr9Work;

/* Per-frame scratch: three screen-space point tables of 3 columns x 33 rows (the base ribbon and two jittered copies that
 * serve as texture look-up points) and the two layer alphas. */
typedef struct FxScr9Scratch {
    /* 0x0000 */ u8 pad0[0x8A8];
    /* 0x08A8 */ Vec p0[3][33];
    /* 0x0D4C */ Vec p1[3][33];
    /* 0x11F0 */ Vec p2[3][33];
    /* 0x1694 */ u8 alpha_a;
    /* 0x1695 */ u8 alpha_b;
} FxScr9Scratch;

#endif /* EFFECT_LIB_FXSCR9_H */
