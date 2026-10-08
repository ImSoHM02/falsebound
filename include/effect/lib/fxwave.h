/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "wave" effect family (src/effect/lib/wave, b018 and nine other modules): a ring of points that
 * the effect shapes with sine tables. FxWaveWork is the effect's work area, FxWaveScratch the per-frame
 * scratch; both are only partly known (the bodies in src/effect/lib/wave say what each field is).
 */
#ifndef EFFECT_LIB_FXWAVE_H
#define EFFECT_LIB_FXWAVE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxWaveWork {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ s32 age;
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x834 - 0x24];
    /* 0x834 */ Vec center2;      /* copy of center, made by fx_wave_table */
    /* 0x840 */ f32 radius0;
    /* 0x844 */ f32 radius1;
    /* 0x848 */ u8 pad848[0x85C - 0x848];
    /* 0x85C */ s32 phase;        /* angle offset used on odd frames */
    /* 0x860 */ f32 amp;          /* radius factor used on odd frames */
    /* 0x864 */ u8 pad864[0x8C0 - 0x864];
} FxWaveWork;

typedef struct FxWaveScratch {
    /* 0x0000 */ u8 pad0[0x5774];
    /* 0x5774 */ f32 sin_tab[2][17];
    /* 0x57FC */ f32 cos_tab[2][17];
} FxWaveScratch;

#endif /* EFFECT_LIB_FXWAVE_H */
