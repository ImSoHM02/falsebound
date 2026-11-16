/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "double orb ring" effects (src/effect/lib/orb64, z276 and z278): two rings of 64 glowing orbs that fly out of
 * the points between the target models, each ring with its own settings, a light, and a trail behind every orb
 * that is not a multiple of four. FxOrb64Work is the effect's work area (at +0x30C of the effect's controller),
 * FxOrb64Scratch the per-frame scratch that the update builds on its stack.
 */
#ifndef EFFECT_LIB_FXORB64_H
#define EFFECT_LIB_FXORB64_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The controller as these effects use it: model slots of the two target masks, then the points between them. */
typedef struct FxOrb64Ctl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6]; /* model slots of the first target mask */
    /* 0x01C */ s32 b[6]; /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;  /* attachment point of a[0] */
    /* 0x044 */ Vec p2;   /* second point (z276: the mean of the attachment points of the b slots) */
    /* 0x050 */ Vec dir;  /* p2 - src */
    /* 0x05C */ Vec dirs; /* dir scaled by t / 65536 */
    /* 0x068 */ Vec src0;  /* first-frame copies */
    /* 0x074 */ Vec p20;
    /* 0x080 */ Vec dir0;
    /* 0x08C */ u8 pad8c[0x230 - 0x8C];
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ u8 pad290[0x2C0 - 0x290];
    /* 0x2C0 */ s32 t;
    /* 0x2C4 */ u8 pad2c4[4];
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} FxOrb64Ctl; /* size 0x30C */

/* Texture window of an orb sprite: four (u, v, width, height) cells in texels. */
typedef struct FxOrb64Cells {
    /* 0x00 */ s16 u[4];
    /* 0x08 */ s16 v[4];
    /* 0x10 */ s16 du[4];
    /* 0x18 */ s16 dv[4];
} FxOrb64Cells; /* size 0x20 */

typedef struct FxOrb64Work {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ Vec c14;
    /* 0x020 */ Vec c20;
    /* 0x02C */ Vec c2c;
    /* 0x038 */ u8 pad38[0x44 - 0x38];
    /* 0x044 */ Vec bpos[6]; /* attachment points of the b slots */
    /* 0x08C */ s32 w8c;
    /* 0x090 */ s32 frame;
    /* 0x094 */ s32 stage;   /* grows to 0xFFFF while the effect runs, 0x10000 when it is over */
    /* 0x098 */ Vec c98;
    /* 0x0A4 */ s32 wa4;
    /* 0x0A8 */ s32 wa8;
    /* 0x0AC */ f32 wac;
    /* 0x0B0 */ f32 wb0;
    /* ring 1 */
    /* 0x0B4 */ Vec org1[64];  /* where each orb of ring 1 was born */
    /* 0x3B4 */ s32 prog1[64]; /* progress 0..0x4000 */
    /* 0x4B4 */ f32 flick1;    /* non-zero: odd frames enlarge and dim the orbs */
    /* 0x4B8 */ s32 rate1;
    /* 0x4BC */ s32 w4bc;
    /* 0x4C0 */ s32 spin1;
    /* 0x4C4 */ f32 r1a;
    /* 0x4C8 */ f32 r1b;
    /* 0x4CC */ f32 r1c;
    /* 0x4D0 */ f32 r1d;
    /* 0x4D4 */ f32 r1e;
    /* 0x4D8 */ f32 r1f;
    /* 0x4DC */ u8 col1[4];  /* colour (alpha = the largest orb alpha) */
    /* 0x4E0 */ u8 tint1[4]; /* trail colour, in proportion to the orb alpha */
    /* 0x4E4 */ s32 ncell1;
    /* 0x4E8 */ f32 tw1;
    /* 0x4EC */ f32 th1;
    /* 0x4F0 */ FxOrb64Cells cells1;
    /* ring 2 */
    /* 0x510 */ Vec org2[64];
    /* 0x810 */ s32 prog2[64];
    /* 0x910 */ u8 pad910[0x990 - 0x910];
    /* 0x990 */ f32 flick2;
    /* 0x994 */ s32 rate2;
    /* 0x998 */ s32 w998;
    /* 0x99C */ s32 spin2;
    /* 0x9A0 */ f32 r2a;
    /* 0x9A4 */ f32 r2b;
    /* 0x9A8 */ f32 r2c;
    /* 0x9AC */ f32 r2d;
    /* 0x9B0 */ f32 r2e;
    /* 0x9B4 */ u8 col2[4];
    /* 0x9B8 */ s32 ncell2;
    /* 0x9BC */ f32 tw2;
    /* 0x9C0 */ f32 th2;
    /* 0x9C4 */ FxOrb64Cells cells2;
    /* 0x9E4 */ u8 pad9e4[0xA20 - 0x9E4];
    /* 0xA20 */ s32 wa20[4];
    /* 0xA30 */ u8 pada30[4];
    /* 0xA34 */ f32 wa34;
    /* 0xA38 */ f32 wa38;
    /* 0xA3C */ u8 wa3c[8];
    /* the light: state 0 = off, 1 = rising, 2 = falling */
    /* 0xA44 */ s32 light_state;
    /* 0xA48 */ s32 light_level; /* 0..0x4000 */
    /* 0xA4C */ s32 light_slot;
    /* 0xA50 */ s32 light_type;
    /* 0xA54 */ u8 light_rgb[3];
    /* 0xA57 */ u8 pada57;
    /* 0xA58 */ Vec light_pos;
} FxOrb64Work; /* size 0xA64 */

/* The per-frame scratch that the update builds on its stack for the draws. */
typedef struct FxOrb64Scratch {
    /* 0x000 */ s32 pad0;
    /* 0x004 */ Vec org;   /* origin the orbs are placed from */
    /* 0x010 */ Vec org2;
    /* 0x01C */ Vec pos1[64]; /* ring 1: orb position relative to the origin */
    /* 0x31C */ Vec trail1[64]; /* ring 1: trail position */
    /* 0x61C */ f32 scale1[64];
    /* 0x71C */ u8 alpha1[64];
    /* 0x75C */ Vec pos2[64]; /* ring 2 */
    /* 0xA5C */ f32 scale2[64];
    /* 0xB5C */ u8 alpha2[64];
    /* 0xB9C */ u8 padb9c[0x10]; /* the original's scratch is 0x10 bytes longer than the fields the bodies use */
} FxOrb64Scratch; /* size 0xBAC */

/* The state fx_init_tex23 sets up for these effects (a halo texture): only the stage counter and the target are
 * used. */
typedef struct FxOrb64Tex {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 v1c;     /* below 0x10000 while the halo is wanted */
    /* 0x20 */ s32 target;  /* target mask of the effect */
    /* 0x24 */ u8 pad24[0x5C - 0x24];
} FxOrb64Tex;

/* The effect's whole work area: controller, rings and light, halo state. */
typedef struct FxOrb64Main {
    /* 0x000 */ FxOrb64Ctl ctl;
    /* 0x30C */ FxOrb64Work w;
    /* 0xD70 */ FxOrb64Tex tex;
} FxOrb64Main;

#endif /* EFFECT_LIB_FXORB64_H */
