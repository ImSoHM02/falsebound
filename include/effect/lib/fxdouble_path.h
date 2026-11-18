/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "double path" effects (src/effect/lib/double_path, z111): two glowing streams that follow the corners of a path between
 * the target models (like fxpath.h, but the two streams run on their own position and counters), 256 motes along the
 * first, 128 along the second and 256 sparks that trail off it. FxDPathWork is the effect's work area (at +0x30C of the
 * controller), FxDPathScratch the per-frame scratch that the step builds on its stack.
 */
#ifndef EFFECT_LIB_FXDOUBLE_PATH_H
#define EFFECT_LIB_FXDOUBLE_PATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxDPathWork {
    /* 0x0000 */ GameTexBuf* tex[3];  /* mote sprite, atlas sprite, spark sprite */
    /* 0x000C */ Vec bpos[6];         /* attachment points of the second target mask: the corners of the path */
    /* 0x0054 */ Vec cur_a;           /* current end of the first stream */
    /* 0x0060 */ s32 nseg_a;
    /* 0x0064 */ s32 tail_a;
    /* 0x0068 */ s32 t_a;
    /* 0x006C */ s32 moving_a;
    /* 0x0070 */ s32 seg_a;
    /* 0x0074 */ s32 rate_pa;
    /* 0x0078 */ Vec origin;             /* the controller's start point, every frame */
    /* 0x0084 */ Vec v84;
    /* 0x0090 */ Vec v90;
    /* 0x009C */ Vec cur_b;           /* current end of the second stream */
    /* 0x00A8 */ s32 nseg_b;
    /* 0x00AC */ s32 tail_b;
    /* 0x00B0 */ s32 t_b;
    /* 0x00B4 */ s32 moving_b;
    /* 0x00B8 */ s32 seg_b;
    /* 0x00BC */ s32 rate_pb;
    /* 0x00C0 */ s32 flags;
    /* 0x00C4 */ s32 frame;
    /* 0x00C8 */ s32 stage;           /* 0: waiting, 1: running, up to 0xFFFF while stopping, 0x10000 when over */
    /* 0x00CC */ s32 wcc;
    /* 0x00D0 */ s32 mode;            /* radius profile of the motes, as in fx_motes64_place */
    /* 0x00D4 */ s32 count;
    /* ring A: 256 motes */
    /* 0x00D8 */ Vec start[256];
    /* 0x0CD8 */ Vec end[256];
    /* 0x18D8 */ s32 prog[256];
    /* 0x1CD8 */ s32 rate;
    /* 0x1CDC */ f32 kR;
    /* 0x1CE0 */ f32 kS;
    /* 0x1CE4 */ f32 kT;
    /* 0x1CE8 */ f32 kU;
    /* 0x1CEC */ s16 atlas[6];
    /* 0x1CF8 */ u8 col[4];
    /* 0x1CFC */ u8 col2[4];
    /* 0x1D00 */ f32 f1d00;
    /* ring B: 128 motes that start at the second stream's end */
    /* 0x1D04 */ Vec org_b[128];
    /* 0x2304 */ s32 prog_b[128];
    /* 0x2504 */ s16 live_b[128];
    /* 0x2604 */ f32 flicker;
    /* 0x2608 */ s32 rate_b;
    /* 0x260C */ s32 step_b;
    /* 0x2610 */ s32 w2610;
    /* 0x2614 */ s32 orbs256_spin;
    /* 0x2618 */ f32 radius;
    /* 0x261C */ f32 size_base;
    /* 0x2620 */ f32 size_swing;
    /* 0x2624 */ f32 size_wobble;
    /* 0x2628 */ u8 col_b[4];
    /* 0x262C */ f32 orbs256_tex_w;
    /* 0x2630 */ f32 orbs256_tex_h;
    /* 0x2634 */ s16 atlas_b[4];
    /* ring C: 256 sparks */
    /* 0x263C */ Vec org_c[256];
    /* 0x323C */ s32 prog_c[256];
    /* 0x363C */ s16 live_c[256];
    /* 0x383C */ s32 rate_c;
    /* 0x3840 */ s32 step_c;
    /* 0x3844 */ s32 w3844;
    /* 0x3848 */ s32 orbs_spin;
    /* 0x384C */ f32 c0;
    /* 0x3850 */ f32 c1;
    /* 0x3854 */ f32 c2;
    /* 0x3858 */ f32 c3;
    /* 0x385C */ u8 col_c[4];
} FxDPathWork; /* size 0x3860 */

typedef struct FxDPathScratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ u8 alpha[256];
    /* 0x1100 */ u8 pad1100[0x1C80 - 0x1100];
    /* 0x1C80 */ Vec pts2[256];
    /* 0x2880 */ f32 size2[256];
    /* 0x2C80 */ u8 pad2c80[0x3080 - 0x2C80];
    /* 0x3080 */ u8 alpha2[256];
} FxDPathScratch; /* size 0x3180 */

#endif /* EFFECT_LIB_FXDOUBLE_PATH_H */
