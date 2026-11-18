/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The flame effect of z009 (Flame Swordsman's special attack; src/effect/lib/flame_swordsman/): the work area at +0x30C of the
 * controller (FxOrb64Ctl) holds four textures, the stage counters, the attachment points of the targets (copied on
 * the first frame), two points of the attacker (attachment points 0 and 1 of its first model) and four particle
 * sets with their progress counters, per-particle start state and settings:
 *  A  12 rows of 20 flames thrown along the line between the attacker's two points, each flying off in its own
 *     direction away from the targets' centre (fx_fs9_a_place, fx_fs9_a_draw),
 *  C  16 rows of 10 flames that grow out of the attacker's line in two layers (fx_fs9_c_place, fx_fs9_c_draw),
 *  B, D  80 sparks per target rising round each target (fx_fs9_b_place / _b_draw, fx_fs9_d_place / _d_draw).
 * Stage 1 starts set A, 3 the target sparks; stage 0xFFFF lets every counter run out; the effect is done when all
 * four sets have run out.
 */
#ifndef EFFECT_LIB_FXFLAME_SWORDSMAN_H
#define EFFECT_LIB_FXFLAME_SWORDSMAN_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFs9Work {
    /* 0x0000 */ GameTexBuf* tex[4];          /* target sparks B, flames A/C, second layer of C, target sparks D */
    /* 0x0010 */ u32 flags;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ s32 stage;
    /* 0x001C */ s32 k1C;
    /* 0x0020 */ Vec tgt[6];                 /* attachment points of the second target mask (first frame) */
    /* 0x0068 */ u8 pad68[0x6C - 0x68];
    /* 0x006C */ Vec centre;                 /* the controller's first-frame copy of the targets' mean point */
    /* 0x0078 */ Vec p0;                     /* attachment point 0 of the attacker's first model */
    /* 0x0084 */ Vec p1;                     /* its attachment point 1 */
    /* 0x0090 */ u8 pad90[0x9C - 0x90];
    /* 0x009C */ s32 a_mul;
    /* 0x00A0 */ s32 a_ang0;
    /* 0x00A4 */ s32 a_ang;
    /* 0x00A8 */ s32 a_angle[12][20];        /* direction of each flame of set A */
    /* 0x0468 */ Vec a_start[12][20];
    /* 0x0FA8 */ Vec a_dir[12][20];
    /* 0x1AE8 */ s16 a_live[12][20];
    /* 0x1CC8 */ s32 a_k[12][20];            /* cleared at start, never read */
    /* 0x2088 */ s32 a_prog[12][20];
    /* 0x2448 */ s32 a_rate;
    /* 0x244C */ f32 a_wob0;
    /* 0x2450 */ f32 a_wob1;
    /* 0x2454 */ f32 a_size0;
    /* 0x2458 */ f32 a_size1;
    /* 0x245C */ u8 a_col[4];
    /* 0x2460 */ s32 blend;
    /* 0x2464 */ s32 c_grow;
    /* 0x2468 */ s32 c_grow_rate;
    /* 0x246C */ f32 k246C;
    /* 0x2470 */ f32 k2470;
    /* 0x2474 */ f32 k2474;
    /* 0x2478 */ f32 k2478;
    /* 0x247C */ Vec c_start[16][10];
    /* 0x2BFC */ s16 c_live[16][10];
    /* 0x2D3C */ s32 c_prog[16][10];
    /* 0x2FBC */ s32 c_rate;
    /* 0x2FC0 */ f32 c_wob0;
    /* 0x2FC4 */ f32 c_wob1;
    /* 0x2FC8 */ f32 c_size0;
    /* 0x2FCC */ f32 c_size1;
    /* 0x2FD0 */ u8 c_col[4];
    /* 0x2FD4 */ s16 atlas[6];               /* texture width, height, cell u, cell v, cell width, cell height */
    /* 0x2FE0 */ f32 c2_size0;
    /* 0x2FE4 */ f32 c2_size1;
    /* 0x2FE8 */ u8 c2_col[4];
    /* 0x2FEC */ s32 b_prog[3][80];
    /* 0x33AC */ f32 b_flash;                /* non-zero: the sparks grow by 1.4 on odd frames */
    /* 0x33B0 */ s32 b_rate;
    /* 0x33B4 */ s32 b_accel;
    /* 0x33B8 */ s32 k33B8;
    /* 0x33BC */ s32 b_spin;
    /* 0x33C0 */ f32 b_rad;
    /* 0x33C4 */ f32 b_size1;
    /* 0x33C8 */ f32 b_size0;
    /* 0x33CC */ u8 b_col[4];
    /* 0x33D0 */ f32 b_tw;
    /* 0x33D4 */ f32 b_th;
    /* 0x33D8 */ s16 b_atlas[4];             /* cell u, v, width, height */
    /* 0x33E0 */ s32 d_prog[3][80];
    /* 0x37A0 */ s32 d_rate;
    /* 0x37A4 */ s32 d_accel;
    /* 0x37A8 */ s32 k37A8;
    /* 0x37AC */ s32 d_spin;
    /* 0x37B0 */ f32 d_rad;
    /* 0x37B4 */ f32 d_size1;
    /* 0x37B8 */ f32 d_size0;
    /* 0x37BC */ u8 d_col[4];
} FxFs9Work; /* size 0x37C0 */

/* The per-frame scratch of fx_fs9_update as its callees see it. */
typedef struct FxFs9Scratch {
    /* 0x0000 */ Vec a_pos[12][20];
    /* 0x0B40 */ f32 a_size[12][20];
    /* 0x0F00 */ u8 a_alpha[12][20];
    /* 0x0FF0 */ Vec c_pos[16][10];
    /* 0x1770 */ f32 c_size[16][10];
    /* 0x19F0 */ u8 c_alpha[16][10];
    /* 0x1A90 */ Vec c2_pos[16][10];
    /* 0x2210 */ f32 c2_size[16][10];
    /* 0x2490 */ u8 c2_alpha[16][10];
    /* 0x2530 */ Vec b_pos[3][80];
    /* 0x3070 */ f32 b_size[3][80];
    /* 0x3430 */ u8 b_alpha[3][80];
    /* 0x3520 */ Vec d_pos[3][80];
    /* 0x4060 */ f32 d_size[3][80];
    /* 0x4420 */ u8 d_alpha[3][80];
} FxFs9Scratch; /* size 0x4510 (fx_fs9_update's frame) */

#endif
