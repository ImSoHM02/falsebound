/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "funnel" effect family (src/effect/lib/funnel, b000 and the six modules that share its library): a
 * lathe-shaped mesh swept by sine tables. FxFnWork is the effect's work area, FxFnScratch the per-frame
 * scratch; both are only partly known (the bodies in src/effect/lib/funnel say what each field is).
 */
#ifndef EFFECT_LIB_FXFUNNEL_H
#define EFFECT_LIB_FXFUNNEL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFnWork {
    /* 0x000 */ u8 pad0[0x7C];
    /* 0x07C */ s32 t7c;      /* end progress of the sweep */
    /* 0x080 */ u8 pad80[4];
    /* 0x084 */ s32 t84;      /* start progress of the sweep */
    /* 0x088 */ u8 pad88[0xC4 - 0x88];
    /* 0x0C4 */ f32 rc4;      /* radius of the mesh */
    /* 0x0C8 */ u8 pad_c8[0x2000];
} FxFnWork;

typedef struct FxFnScratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 f0c;      /* height of a full sweep */
    /* 0x010 */ u8 pad10[0x258 - 0x10];
    /* 0x258 */ Vec grid[9][9];
    /* 0x5E4 */ u8 pad5e4[0x1000];
} FxFnScratch;

#endif /* EFFECT_LIB_FXFUNNEL_H */
