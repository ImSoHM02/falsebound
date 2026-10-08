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
    /* 0x024 */ u8 pad24[0x268 - 0x24];
    /* 0x268 */ Vec v268[16];     /* copied from the scratch records by fx_wave_rings16 */
    /* 0x328 */ f32 ra16[16];
    /* 0x368 */ f32 rb16[16];
    /* 0x3A8 */ f32 k0;
    /* 0x3AC */ f32 k1;
    /* 0x3B0 */ f32 k2;
    /* 0x3B4 */ f32 k3;
    /* 0x3B8 */ u8 pad3b8[3];
    /* 0x3BB */ u8 al0;
    /* 0x3BC */ u8 pad3bc[4];
    /* 0x3C0 */ u8 al1;
    /* 0x3C1 */ u8 pad3c1[3];
    /* 0x3C4 */ s32 ph;          /* angle offset on odd frames */
    /* 0x3C8 */ f32 phamp;       /* radius factor on odd frames */
    /* 0x3CC */ s32 prog16[16];  /* progress of each of the 16 rings */
    /* 0x40C */ u8 pad40c[0x834 - 0x40C];
    /* 0x834 */ Vec center2;      /* copy of center, made by fx_wave_table */
    /* 0x840 */ f32 radius0;
    /* 0x844 */ f32 radius1;
    /* 0x848 */ u8 pad848[0x85C - 0x848];
    /* 0x85C */ s32 phase;        /* angle offset used on odd frames */
    /* 0x860 */ f32 amp;          /* radius factor used on odd frames */
    /* 0x864 */ u8 pad864[0x86C - 0x864];
    /* 0x86C */ s32 n;            /* ring progress, clamped at 0 (fx_wave_ring) */
    /* 0x870 */ u8 pad870[8];
    /* 0x878 */ s32 spin;
    /* 0x87C */ u8 pad87c[0x888 - 0x87C];
    /* 0x888 */ f32 amp2;
    /* 0x88C */ u8 pad88c[0x8A6 - 0x88C];
    /* 0x8A6 */ u8 flag;
    /* 0x8A7 */ u8 pad8a7;
    /* 0x8A8 */ f32 ka;           /* cross-section radius factors (see fx_wave_shape) */
    /* 0x8AC */ f32 kb;
    /* 0x8B0 */ u8 pad8b0[6];
    /* 0x8B6 */ u8 alpha;
    /* 0x8B8 */ s32 phase2;       /* angle offset used on odd frames */
    /* 0x8BC */ s32 t;            /* progress, 0..0x4000 */
} FxWaveWork;

typedef struct FxWaveScratch {
    /* 0x0000 */ struct {
        u8 pad0[0x34];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[16];
    /* 0x0CC0 */ u8 padcc0[0xCF4 - 0xCC0];
    /* 0x0CF4 */ f32 sin16[16][2][17];
    /* 0x1574 */ f32 cos16[16][2][17];
    /* 0x1DF4 */ u8 alpha16[16][2];
    /* 0x1E14 */ u8 pad1e14[0x5774 - 0x1E14];
    /* 0x5774 */ f32 sin_tab[2][17];
    /* 0x57FC */ f32 cos_tab[2][17];
    /* 0x5884 */ Vec origin;
    /* 0x5890 */ Vec ring[64];
    /* 0x5B90 */ s32 live;
    /* 0x5B94 */ u8 flag;
    /* 0x5B95 */ u8 pad5b95[3];
    /* 0x5B98 */ Vec point0;
    /* 0x5BA4 */ f32 out_sin[33];
    /* 0x5C28 */ f32 in_sin[33];
    /* 0x5CAC */ f32 out_cos[33];
    /* 0x5D30 */ f32 in_cos[33];
    /* 0x5DB4 */ u8 shape_alpha;
} FxWaveScratch;

/* The outer work area as fx_wave_ring sees it: a position at +0x20C. */
typedef struct FxWaveOuter {
    u8 pad0[0x20C];
    Vec origin;
} FxWaveOuter;

#endif /* EFFECT_LIB_FXWAVE_H */
