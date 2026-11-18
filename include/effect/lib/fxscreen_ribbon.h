/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The screen-ribbon effect of b009 and b079 (src/effect/lib/screen_ribbon, the model-chain family of b032 with a screen-space
 * ribbon of 3 x 33 points instead of the big grid): the work area (at +0x30C of the controller) and the per-frame
 * scratch on the stack. Only the fields that the bodies in src/effect/lib/screen_ribbon use are named.
 */
#ifndef EFFECT_LIB_FXSCREEN_RIBBON_H
#define EFFECT_LIB_FXSCREEN_RIBBON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxScr9Work {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ Vec a;              /* the source end (follows the source until the effect closes) */
    /* 0x0020 */ Vec b;              /* the target end */
    /* 0x002C */ Vec dir;            /* b - a */
    /* 0x0038 */ s32 n38;
    /* 0x003C */ s32 frame;
    /* 0x0040 */ s32 stage;          /* 1..2 while it runs, 0xFFFF starts the end, 0x10000 means over */
    /* 0x0044 */ Vec src;            /* the source point of this frame */
    /* 0x0050 */ s32 n50;
    /* 0x0054 */ s32 n54;
    /* 0x0058 */ f32 f58;
    /* 0x005C */ f32 f5c;
    /* 0x0060 */ s32 fade_c;         /* fade of the shell (fx_mb_place_r1) */
    /* 0x0064 */ s32 rate_c;
    /* 0x0068 */ u8 pad68[0x2168 - 0x68];
    /* 0x2168 */ s32 spin_m;
    /* 0x216C */ f32 shell_ra;
    /* 0x2170 */ f32 shell_rb;
    /* 0x2174 */ f32 radius_grow;
    /* 0x2178 */ s32 grow;           /* growth of the shell */
    /* 0x217C */ s32 rate_g;
    /* 0x2180 */ u8 shell_col[4];   /* the fourth byte is the largest alpha */
    /* 0x2184 */ u8 ramp[17];
    /* 0x2195 */ u8 pad2195[0x2318 - 0x2195];
    /* 0x2318 */ Vec org8[8];        /* origins of the eight model shells */
    /* 0x2378 */ Vec outer[2][25];  /* rings of the model shells: radius 128 and 160 */
    /* 0x25D0 */ s32 prog8[8];
    /* 0x25F0 */ s32 rate8;
    /* 0x25F4 */ u8 mcol[3][2];     /* colours of the model shells, two layers */
    /* 0x25FA */ u8 mamax[2];
    /* 0x25FC */ s32 spin1;          /* angular speeds of the two wobbles of the ribbon */
    /* 0x2600 */ s32 spin2;
    /* 0x2604 */ s32 fade;           /* fade of the ribbon, 0..0x4000 */
    /* 0x2608 */ s32 rate_f;
    /* 0x260C */ u8 col_a[3];        /* colour of the ribbon's first layer */
    /* 0x260F */ u8 amax_a;
    /* 0x2610 */ u8 col_b[3];        /* colour of the second layer */
    /* 0x2613 */ u8 amax_b;
    /* 0x2614 */ Vec start128[128];    /* 128 sparks: origin, progress, laps */
    /* 0x2C14 */ s32 prog128[128];
    /* 0x2E14 */ s16 lap128[128];
    /* 0x2F14 */ f32 flicker;
    /* 0x2F18 */ s32 rate_a;
    /* 0x2F1C */ s32 rate_b;
    /* 0x2F20 */ s32 n2f20;
    /* 0x2F24 */ s32 spin;
    /* 0x2F28 */ f32 radius;
    /* 0x2F2C */ f32 size_base;
    /* 0x2F30 */ f32 size_swing;
    /* 0x2F34 */ f32 size_wobble;
    /* 0x2F38 */ u8 col[4];
    /* 0x2F3C */ f32 f2f3c;
    /* 0x2F40 */ f32 f2f40;
    /* 0x2F44 */ s16 h2f44[4];
    /* 0x2F4C */ s32 light_mode;     /* 1: fading in, 2: fading out */
    /* 0x2F50 */ s32 light_lv;
    /* 0x2F54 */ s32 light_slot;
    /* 0x2F58 */ s32 light_flags;
    /* 0x2F5C */ u8 lr;
    /* 0x2F5D */ u8 lg;
    /* 0x2F5E */ u8 lb;
    /* 0x2F5F */ u8 pad2f5f;
    /* 0x2F60 */ Vec light_pos;
} FxScr9Work;

/* Per-frame scratch: three screen-space point tables of 3 columns x 33 rows (the base ribbon and two jittered copies
 * that serve as texture look-up points) and the two layer alphas. The first words are the length of the line. */
typedef struct FxScr9Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ u8 pad4[0x8A8 - 0x4];
    /* 0x08A8 */ Vec p0[3][33];
    /* 0x0D4C */ Vec p1[3][33];
    /* 0x11F0 */ Vec p2[3][33];
    /* 0x1694 */ u8 alpha_a;
    /* 0x1695 */ u8 alpha_b;
#ifdef TARGET_PC
    /* 0x1696 */ u8 pad1696[0x2000 - 0x1696]; /* PC: room for the views of the other bodies */
#else
    /* 0x1696 */ u8 pad1696[0x1698 - 0x1696];
#endif
} FxScr9Scratch;

#endif /* EFFECT_LIB_FXSCREEN_RIBBON_H */
