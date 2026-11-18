/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * b045's spark grid (src/effect/lib/spark_grid384): the b015 grid effect (fxspark_grid.h) with 384 sparks that fly from the first
 * target's three attachment points straight to the second point, and three colour sets (spark i, row i and the grid
 * points of row i take set i % 3). FxGr45Work is the part's work area at +0x30C of the controller (FxWaveCtl); the
 * 256-mote part of fx_motes256_init_p4 follows it at +0x3A48 (only its start and its stage are used).
 */
#ifndef EFFECT_LIB_FXSPARK_GRID384_H
#define EFFECT_LIB_FXSPARK_GRID384_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxGr45Work {
    /* 0x0000 */ GameTexBuf* tex[3]; /* sparks, grid, second spark quad (set up, never drawn) */
    /* 0x000C */ Vec path[3];        /* the first target's attachment points 0-2, 1.5 lower */
    /* 0x0030 */ u8 pad30[0x3C - 0x30];
    /* 0x003C */ Vec dirv;
    /* 0x0048 */ Vec center;
    /* 0x0054 */ s32 flags;
    /* 0x0058 */ s32 frame;
    /* 0x005C */ s32 stage;          /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x0060 */ s32 grid_on;        /* 1 and up: the rows and the grid run */
    /* 0x0064 */ f32 near_s;         /* sparks nearer than this (view depth) are not drawn */
    /* 0x0068 */ s32 npts;           /* number of path points in use */
    /* 0x006C */ s32 mode;           /* profile of the sparks' size and wobble (0: 1 - cos, 1: sin, else linear) */
    /* 0x0070 */ s32 nspark;
    /* 0x0074 */ Vec start[384];
    /* 0x1274 */ Vec end[384];
    /* 0x2474 */ s32 prog[384];
    /* 0x2A74 */ s32 rate;
    /* 0x2A78 */ f32 kA;             /* wobble radius */
    /* 0x2A7C */ f32 kB;             /* size */
    /* 0x2A80 */ f32 kC;             /* base size */
    /* 0x2A84 */ s16 h2a84[6];
    /* 0x2A90 */ u8 cr[3];           /* the sparks' three colour sets */
    /* 0x2A93 */ u8 cg[3];
    /* 0x2A96 */ u8 cb[3];
    /* 0x2A99 */ u8 ca[3];
    /* 0x2A9C */ f32 k2a9c;
    /* 0x2AA0 */ f32 near_g;         /* rows and grid points nearer than this are not drawn */
    /* 0x2AA4 */ s32 row_prog[24];
    /* 0x2B04 */ s32 row_rate;
    /* 0x2B08 */ f32 row_k;
    /* 0x2B0C */ f32 row_m;
    /* 0x2B10 */ f32 row_y;
    /* 0x2B14 */ f32 row_dy;
    /* 0x2B18 */ u8 row_r[3];
    /* 0x2B1B */ u8 row_g[3];
    /* 0x2B1E */ u8 row_b[3];
    /* 0x2B21 */ u8 row_a[3];
    /* 0x2B24 */ s32 prog_a[24][16];
    /* 0x3124 */ s32 prog_b[24][16];
    /* 0x3724 */ s32 grid_rate;
    /* 0x3728 */ f32 g_r;
    /* 0x372C */ f32 g_y;
    /* 0x3730 */ u8 g_cr[3];
    /* 0x3733 */ u8 g_cg[3];
    /* 0x3736 */ u8 g_cb[3];
    /* 0x3739 */ u8 g_ca[3];
} FxGr45Work; /* size 0x373C */

/* The scratch of the update (the original frame holds exactly this: 0x3618 bytes at frame offset 8). */
typedef struct FxGr45Scratch {
    /* 0x0000 */ Vec pts[384];
    /* 0x1200 */ f32 size[384];
    /* 0x1800 */ u8 alpha[384];
    /* 0x1980 */ u8 pad1980[0x1B00 - 0x1980];
    /* 0x1B00 */ Vec row_pos[24];
    /* 0x1C20 */ f32 row_y[24];
    /* 0x1C80 */ u8 row_alpha[24];
    /* 0x1C98 */ Vec pos[24][16];
    /* 0x2E98 */ f32 y[24][16];
    /* 0x3498 */ u8 galpha[24][16];
} FxGr45Scratch; /* size 0x3618 */

/* Callees of the update, defined after it. */
static void fx_gr45_place(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s);
static void fx_gr45_grid_place(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s);
static void fx_gr45_sprites_draw(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s);
static void fx_gr45_grid_draw(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* s);

#endif /* EFFECT_LIB_FXSPARK_GRID384_H */
