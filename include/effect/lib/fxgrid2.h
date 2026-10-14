/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "mote grid" effects (src/effect/lib/grid2, z039): the 24 x 16 grid of the b012 family (rows of points on
 * ellipses, drawn with an atlas texture) together with 192 glowing motes that start at the attachment points of the
 * target models and fly along the line to the effect's far end. FxGrid2Work is the effect's work area (at +0x30C of
 * the controller), FxGrid2Scratch the per-frame scratch that the step builds on its stack.
 */
#ifndef EFFECT_LIB_FXGRID2_H
#define EFFECT_LIB_FXGRID2_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxdiv.h>
#include <effect/lib/fxorb64.h>

typedef struct FxGrid2Work {
    /* 0x0000 */ GameTexBuf* tex[3]; /* mote sprite, grid sprite, glow sprite (never drawn) */
    /* 0x000C */ Vec mpos[6];       /* positions of the models the grid is drawn round */
    /* 0x0054 */ s32 cur;            /* the model the draw is running for */
    /* 0x0058 */ Vec bpos[2];        /* attachment points the motes start from */
    /* 0x0070 */ Vec far_pos;        /* the far end of the line the motes fly along */
    /* 0x007C */ Vec v7c;
    /* 0x0088 */ Vec v88;
    /* 0x0094 */ s32 w94;
    /* 0x0098 */ s32 frame;
    /* 0x009C */ s32 stage;          /* grows to 0xFFFF while the effect runs, 0x10000 when it is over */
    /* 0x00A0 */ s32 sub;            /* 1 once the motes have started */
    /* 0x00A4 */ s32 nbpos;          /* number of start points in use (bpos) */
    /* 0x00A8 */ s32 mode;           /* radius profile of the motes, as in fx_motes64_place */
    /* 0x00AC */ s32 wac;
    /* 192 motes */
    /* 0x00B0 */ Vec start[192];
    /* 0x09B0 */ Vec end[192];
    /* 0x12B0 */ s32 prog[192];
    /* 0x15B0 */ s32 rate_a;
    /* 0x15B4 */ f32 kA;
    /* 0x15B8 */ f32 kB;
    /* 0x15BC */ f32 kC;
    /* 0x15C0 */ s16 atlas[6];       /* width, height, first cell u, v, cell width, height (texels) */
    /* 0x15CC */ u8 col[3];          /* mote colour */
    /* 0x15CF */ u8 amax1;           /* largest alpha of the first layer */
    /* 0x15D0 */ u8 col2[3];
    /* 0x15D3 */ u8 amax2;
    /* 0x15D4 */ f32 f15d4;
    /* the 24 x 16 grid */
    /* 0x15D8 */ s32 row_prog[24];
    /* 0x1638 */ s32 row_rate;
    /* 0x163C */ f32 row_k;
    /* 0x1640 */ f32 row_m;
    /* 0x1644 */ f32 row_y;
    /* 0x1648 */ f32 row_dy;
    /* 0x164C */ u8 row_color[3];
    /* 0x164F */ u8 row_alpha;
    /* 0x1650 */ s32 prog_a[24][16];
    /* 0x1C50 */ s32 prog_b[24][16];
    /* 0x2250 */ s32 grid_rate;
    /* 0x2254 */ f32 g_r;
    /* 0x2258 */ f32 g_y;
    /* 0x225C */ u8 g_color[3];
    /* 0x225F */ u8 g_alpha;
} FxGrid2Work; /* size 0x2260 */

typedef struct FxGrid2Scratch {
    /* 0x0000 */ Vec pts[192];
    /* 0x0900 */ f32 size[192];
    /* 0x0C00 */ u8 alpha1[192];
    /* 0x0CC0 */ u8 alpha2[192];
    /* 0x0D80 */ Vec row_pos[24];
    /* 0x0EA0 */ f32 row_y[24];
    /* 0x0F00 */ u8 row_alpha[24];
    /* 0x0F18 */ Vec pos[24][16];
    /* 0x2118 */ f32 y[24][16];
    /* 0x2718 */ u8 alpha[24][16];
} FxGrid2Scratch; /* size 0x2898 */

/*
 * A mote of the mote grid (re)starts at the attachment point number i % nbpos and flies to a point on the line from there
 * to the far end that is as far from the host's centre as the attachment point is. Original quirk: the y of the end point
 * is the y of the vector to the centre, not scaled. Used by fx_grid2_step and fx_grid2_motes_place.
 */
static inline void fx_grid2_restart(FxOrb64Ctl* host, FxGrid2Work* w, s32 i)
{
    Vec d2;
    Vec t1;
    Vec t0;
    Vec d1;
    f32 m1;
    f32 m2;

    w->start[i] = w->bpos[FX_MOD(i, w->nbpos)];
    t1 = w->far_pos;
    t0 = w->bpos[FX_MOD(i, w->nbpos)];
    PSVECSubtract(&t0, &t1, &d1);
    m1 = PSVECMag(&d1);
    PSVECSubtract(&host->p20, &w->bpos[FX_MOD(i, w->nbpos)], &d2);
    m2 = PSVECMag(&d2) / m1;
    w->end[i].x = d1.x * m2;
    w->end[i].y = d2.y;
    w->end[i].z = d1.z * m2;
    PSVECAdd(&w->start[i], &w->end[i], &w->end[i]);
}

#endif /* EFFECT_LIB_FXGRID2_H */
