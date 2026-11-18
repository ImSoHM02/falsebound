/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "double 256 cloud" effects (src/effect/lib/twin_clouds, z111 and others): the b091 family's 256-mote cloud and
 * 256-spark cloud one after the other, behind the controller (at +0x30C of the effect's controller, after the
 * effect's own work area). FxDual256Work is its work area.
 */
#ifndef EFFECT_LIB_FXTWIN_CLOUDS_H
#define EFFECT_LIB_FXTWIN_CLOUDS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxDual256Work {
    /* 0x000 */ GameTexBuf* tex[2];
    /* 0x008 */ u8 pad8[4];
    /* 0x00C */ s32 stage;           /* grows to 0xFFFF while the effect stops, 0x10000 when it is over */
    /* 0x010 */ s32 prog;
    /* 0x014 */ s32 frame;
    /* 0x018 */ Vec pos;
    /* 0x024 */ Vec src[8];          /* the source points the motes start from */
    /* 0x084 */ s32 nbpos;           /* number of source points in use */
    /* cloud 1: 256 motes */
    /* 0x088 */ Vec start[256];
    /* 0xC88 */ s32 prog_a[256];
    /* 0x1088 */ s16 live_a[256];
    /* 0x1288 */ f32 f1288;
    /* 0x128C */ s32 rate1;
    /* 0x1290 */ s32 step1;
    /* 0x1294 */ s32 w1294;
    /* 0x1298 */ s32 orbs256_spin;
    /* 0x129C */ f32 f129c;
    /* 0x12A0 */ f32 f12a0;
    /* 0x12A4 */ f32 f12a4;
    /* 0x12A8 */ u8 col[4];
    /* 0x12AC */ f32 orbs256_tex_w;
    /* 0x12B0 */ f32 orbs256_tex_h;
    /* 0x12B4 */ s16 atlas[4];
    /* cloud 2: 256 sparks */
    /* 0x12BC */ Vec org[256];
    /* 0x1EBC */ s32 prog_b[256];
    /* 0x22BC */ s16 live_b[256];
    /* 0x24BC */ s32 rate2;
    /* 0x24C0 */ s32 step2;
    /* 0x24C4 */ s32 w24c4;
    /* 0x24C8 */ s32 orbs_spin;
    /* 0x24CC */ f32 radius_grow;
    /* 0x24D0 */ f32 size_wobble;
    /* 0x24D4 */ f32 size_grow;
    /* 0x24D8 */ u8 col2[4];
} FxDual256Work; /* size 0x24DC */

#endif /* EFFECT_LIB_FXTWIN_CLOUDS_H */
