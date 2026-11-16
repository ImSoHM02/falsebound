/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The vortex effects of the b078 family (b078, b106, b164; src/effect/lib/orb/fx_vortex_*, fx_band32_*, fx_orbrings*,
 * ring/fx_cyls16_*, ring/fx_pairs160_*): one work area at +0x30C of the controller (fx_vortex_update) with the two
 * end points, the effect's matrix, a centre that travels along the line from the source to the target, a band of 32
 * rising rings, 16 rings of 16 orbs, 10 rings of 10 orbs, 16 cylinders and 160 spark pairs, each part with its own
 * progress counters, rates, sizes and colours. The second part (+0x870, the funnel's fx_fn_init2 / fx_fn_init2b) is
 * started but never updated. Stage 1 of the first part (+0x54) starts the travel, stage 1 of the part (+0x64)
 * starts the rings, 0xFFFF fades the alpha level (+0x98) out, 0x10000 means over.
 */
#ifndef EFFECT_LIB_FXVORTEX_H
#define EFFECT_LIB_FXVORTEX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxVortexWork {
    /* 0x000 */ GameTexBuf* tex[5];   /* band, (unused), orbs and first spark, cylinders, second spark */
    /* 0x014 */ Mtx view;
    /* 0x044 */ Vec centre;
    /* 0x050 */ s32 phase;
    /* 0x054 */ s32 stage1;
    /* 0x058 */ s32 phase_rate;
    /* 0x05C */ f32 wobble;
    /* 0x060 */ s32 frame;
    /* 0x064 */ s32 stage;
    /* 0x068 */ s32 k68;
    /* 0x06C */ s32 blend;
    /* 0x070 */ f32 k70;
    /* 0x074 */ Vec a;
    /* 0x080 */ Vec b;
    /* 0x08C */ f32 k8C;
    /* 0x090 */ s32 k90;
    /* 0x094 */ s32 k94;
    /* 0x098 */ s32 level;
    /* 0x09C */ s32 level_rate;
    /* 0x0A0 */ s32 twist;
    /* 0x0A4 */ s32 twist_rate;
    /* 0x0A8 */ s32 twist_max;
    /* 0x0AC */ s32 drift_ang;
    /* 0x0B0 */ s32 drift_spin;
    /* 0x0B4 */ f32 drift_r;
    /* 0x0B8 */ s32 drift_prog;
    /* 0x0BC */ s32 drift_rate;
    /* 0x0C0 */ s32 kC0;
    /* 0x0C4 */ s32 rC4;
    /* 0x0C8 */ f32 band_r0;
    /* 0x0CC */ f32 band_r_grow;
    /* 0x0D0 */ s32 band[32];
    /* 0x150 */ s32 band_rate;
    /* 0x154 */ f32 rise;
    /* 0x158 */ s32 band_wrapped;
    /* 0x15C */ f32 sa;
    /* 0x160 */ f32 sd;
    /* 0x164 */ f32 sb;
    /* 0x168 */ f32 sc;
    /* 0x16C */ s16 tw;
    /* 0x16E */ s16 th;
    /* 0x170 */ s16 du;
    /* 0x172 */ s16 dv;
    /* 0x174 */ u8 band_c1[4];
    /* 0x178 */ u8 band_c2[4];
    /* 0x17C */ s32 rings16[16];
    /* 0x1BC */ s32 rings16_rate;
    /* 0x1C0 */ s32 spin16;
    /* 0x1C4 */ f32 radius_base16[3];
    /* 0x1D0 */ f32 s16k[3];
    /* 0x1DC */ u8 col16[4];
    /* 0x1E0 */ s32 rings10[10];
    /* 0x208 */ s32 rings10_rate;
    /* 0x20C */ s32 spin10;
    /* 0x210 */ f32 radius_base10[3];
    /* 0x21C */ f32 s10k[3];
    /* 0x228 */ u8 col10[4];
    /* 0x22C */ s32 cyls[16];
    /* 0x26C */ s32 cyls_rate;
    /* 0x270 */ s32 k270;
    /* 0x274 */ s32 cyl_spin;
    /* 0x278 */ f32 cyl_r;
    /* 0x27C */ f32 cyl_h;
    /* 0x280 */ u8 cyl_col[4];
    /* 0x284 */ s32 sparks[160];
    /* 0x504 */ s32 sparks_rate;
    /* 0x508 */ s32 spark_spin;
    /* 0x50C */ f32 radius_base;
    /* 0x510 */ f32 radius_swing;
    /* 0x514 */ f32 k514;
    /* 0x518 */ f32 size_base;
    /* 0x51C */ f32 size_swing;
    /* 0x520 */ f32 k520;
    /* 0x524 */ u8 spark_c1[4];
    /* 0x528 */ u8 spark_c2[4];
    /* 0x52C */ f32 k52C;
    /* 0x530 */ f32 k530;
    /* 0x534 */ u8 c534[4];
    /* 0x538 */ u8 c538[4];
    /* 0x53C */ s32 k53C;
    /* 0x540 */ s32 k540;
    /* 0x544 */ s32 k544;
    /* 0x548 */ s32 k548;
    /* 0x54C */ s32 k54C;
    /* 0x550 */ s32 k550;
    /* 0x554 */ u8 c554[4];
    /* 0x558 */ u8 pad558[0x564 - 0x558];
} FxVortexWork;

#endif
