/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The single-stream variant of the double path effects (b141 and b150; src/effect/lib/dpath1): three rings of motes
 * that fly from the controller's start point to one end point (256 motes, ring A), 128 that start at the end point
 * and 256 sparks that trail off it (like fxdpath.h, whose bodies they copy). FxDP1Work is the effect's work area (at
 * +0x30C of the controller; the 0x2BDC bytes are followed by a second effect state), FxDPathScratch (fxdpath.h) the
 * per-frame scratch of the step.
 */
#ifndef EFFECT_LIB_FXDPATH1_H
#define EFFECT_LIB_FXDPATH1_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxDP1Work {
    /* 0x0000 */ GameTexBuf* tex[3];  /* mote sprite, spark sprite, atlas sprite */
    /* 0x000C */ u8 pad0c[0x18 - 0xC];
    /* 0x0018 */ Vec end;             /* the end point of the streams (the controller's second point, every frame) */
    /* 0x0024 */ Vec dir;
    /* 0x0030 */ Vec src;
    /* 0x003C */ s32 flags;
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ s32 stage;           /* 0xFFFF: stopping, 0x10000: over */
    /* 0x0048 */ s32 stage2;
    /* 0x004C */ s32 mode;            /* radius profile of the motes, as in fx_motes64_place */
    /* 0x0050 */ s32 n;
    /* ring A: 256 motes from the start point to `end` */
    /* 0x0054 */ Vec start[256];
    /* 0x0C54 */ s32 prog[256];
    /* 0x1054 */ s32 rate;
    /* 0x1058 */ f32 kR;
    /* 0x105C */ f32 kS;
    /* 0x1060 */ f32 kT;
    /* 0x1064 */ f32 kU;
    /* 0x1068 */ s16 atlas[6];
    /* 0x1074 */ u8 col[4];
    /* 0x1078 */ u8 col2[4];
    /* 0x107C */ f32 f107c;
    /* ring B: 128 motes that start at `end` */
    /* 0x1080 */ Vec org_b[128];
    /* 0x1680 */ s32 prog_b[128];
    /* 0x1880 */ s16 live_b[128];
    /* 0x1980 */ f32 f1980;
    /* 0x1984 */ s32 rate_b;
    /* 0x1988 */ s32 step_b;
    /* 0x198C */ s32 w198c;
    /* 0x1990 */ s32 w1990;
    /* 0x1994 */ f32 f1994;
    /* 0x1998 */ f32 f1998;
    /* 0x199C */ f32 f199c;
    /* 0x19A0 */ f32 f19a0;
    /* 0x19A4 */ u8 col_b[4];
    /* 0x19A8 */ f32 f19a8;
    /* 0x19AC */ f32 f19ac;
    /* 0x19B0 */ s16 atlas_b[4];
    /* ring C: 256 sparks */
    /* 0x19B8 */ Vec org_c[256];
    /* 0x25B8 */ s32 prog_c[256];
    /* 0x29B8 */ s16 live_c[256];
    /* 0x2BB8 */ s32 rate_c;
    /* 0x2BBC */ s32 step_c;
    /* 0x2BC0 */ s32 w2bc0;
    /* 0x2BC4 */ s32 w2bc4;
    /* 0x2BC8 */ f32 c0;
    /* 0x2BCC */ f32 c1;
    /* 0x2BD0 */ f32 c2;
    /* 0x2BD4 */ f32 c3;
    /* 0x2BD8 */ u8 col_c[4];
} FxDP1Work; /* size 0x2BDC */

#endif /* EFFECT_LIB_FXDPATH1_H */
