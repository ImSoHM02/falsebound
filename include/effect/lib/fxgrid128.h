/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The 128-mote variant of the b012 family's grid effect (b136; src/effect/lib/grid128): 128 glow motes fly from the
 * source to the target (their size grows with the progress), then the 24 x 16 grid runs as in fx_grid_step. The
 * work area (at +0x30C of the controller) is the b012 one with 64 more motes; the scratch the update builds on its
 * stack is the b012 one with the mote tables twice as long. FxGrid128Work / FxGrid128Scratch name every field the
 * bodies use, the grid's own place body (fx_grid24_place_r2) sees the same areas through its own views.
 */
#ifndef EFFECT_LIB_FXGRID128_H
#define EFFECT_LIB_FXGRID128_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxGrid128Work {
    /* 0x000 */ GameTexBuf* tex[3];  /* [0] and [2] glow sprites, [1] grid squares */
    /* 0x00C */ u8 pad0c[0x24 - 0xC];
    /* 0x024 */ Vec dir;
    /* 0x030 */ Vec src;
    /* 0x03C */ s32 flags;
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 mode;            /* 0xFFFF: stopping at the end, 0x10000: finished */
    /* 0x048 */ s32 stage;           /* 1 once the first mote is far enough */
    /* 0x04C */ s32 pmode;           /* profile of the motes' radius and size (0: 1 - cos, 1: sin, else linear) */
    /* 0x050 */ s32 n;
    /* 0x054 */ Vec start[128];
    /* 0x654 */ Vec end[128];
    /* 0xC54 */ s32 mote_prog[128];
    /* 0xE54 */ s32 mote_rate;
    /* 0xE58 */ f32 kA;
    /* 0xE5C */ f32 kB;
    /* 0xE60 */ f32 kC;
    /* 0xE64 */ s16 h[6];
    /* 0xE70 */ u8 col[3];
    /* 0xE73 */ u8 amax1;
    /* 0xE74 */ u8 c2[3];
    /* 0xE77 */ u8 amax2;
    /* 0xE78 */ f32 f778;
    /* 0xE7C */ s32 row_prog[24];
    /* 0xEDC */ s32 row_rate;
    /* 0xEE0 */ f32 row_k;
    /* 0xEE4 */ f32 row_m;
    /* 0xEE8 */ f32 row_y;
    /* 0xEEC */ f32 row_dy;
    /* 0xEF0 */ u8 row_color[3];
    /* 0xEF3 */ u8 row_amax;
    /* 0xEF4 */ s32 prog_a[24][16];
    /* 0x14F4 */ s32 prog_b[24][16];
    /* 0x1AF4 */ s32 grid_rate;
    /* 0x1AF8 */ f32 g_r;
    /* 0x1AFC */ f32 g_y;
    /* 0x1B00 */ u8 g_color[3];
    /* 0x1B03 */ u8 g_amax;
} FxGrid128Work; /* size 0x1B04 */

typedef struct FxGrid128Scratch {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 alpha1[128];
    /* 0x880 */ u8 alpha2[128];
    /* 0x900 */ Vec row_pos[24];
    /* 0xA20 */ f32 row_y[24];
    /* 0xA80 */ u8 row_alpha[24];
    /* 0xA98 */ Vec pos[24][16];
    /* 0x1C98 */ f32 y[24][16];
    /* 0x2298 */ u8 alpha[24][16];
} FxGrid128Scratch;

/* Callees of the update, defined after it (the grid's place body keeps its own views of the areas). */
struct FxGridWork_fxgrid24placer2;
struct FxGridScratch_fxgrid24placer2;
static void fx_motes128n_place(FxGridTop* host, FxGrid128Work* w, FxGrid128Scratch* s);
static void fx_sprites128_draw(FxWaveHost230* host, FxGrid128Work* w, FxGrid128Scratch* s);
static void fx_grid24_place_r2(FxGridTop* top, struct FxGridWork_fxgrid24placer2* w, struct FxGridScratch_fxgrid24placer2* s);
static void fx_grid24_draw_n1(struct FxOrbView* view3d, FxGrid128Work* w, FxGrid128Scratch* s);

#endif /* EFFECT_LIB_FXGRID128_H */
