/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The 128-mote variant of the b012 family's grid effect (b136; src/effect/lib/mote_grid128): 128 glow motes fly from the
 * source to the target (their size grows with the progress), then the 24 x 16 grid runs as in fx_grid_step. The
 * work area (at +0x30C of the controller) is the b012 one with 64 more motes. The scratch the update builds on its
 * stack is the b012 one with the mote tables twice as long. FxGrid128Work / FxGrid128Scratch name every field the
 * bodies use, the grid's own place body (fx_grid24_place_r2) sees the same areas through its own views.
 */
#ifndef EFFECT_LIB_FXMOTE_GRID128_H
#define EFFECT_LIB_FXMOTE_GRID128_H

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
struct FxGrid24PlaceR2Work;
struct FxGrid24PlaceR2Scratch;
static void fx_motes128n_place(FxGridTop* host, FxGrid128Work* w, FxGrid128Scratch* s);
static void fx_sprites128_draw(FxWaveHost230* host, FxGrid128Work* w, FxGrid128Scratch* s);
static void fx_grid24_place_r2(FxGridTop* top, struct FxGrid24PlaceR2Work* w, struct FxGrid24PlaceR2Scratch* s);
static void fx_grid24_draw_n1(struct FxOrbView* view3d, FxGrid128Work* w, FxGrid128Scratch* s);


/*
 * The work area of b150's grid effect (src/effect/lib/mote_grid64): the b012 family's 24 x 16 grid with 64 motes
 * (FxGridInitWork) behind a longer header: two attachment points of the first target at 0x3C and everything from
 * the flags on sits 0x18 bytes higher, and from the pattern mode on 0x1C (one more word at 0x64). 0x1420 bytes.
 */
typedef struct FxGB150Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 pad0c[0x24 - 0xC];
    /* 0x024 */ Vec dir;
    /* 0x030 */ Vec src;
    /* 0x03C */ Vec bpos[2];          /* attachment points 1 and 2 of the first target, every frame */
    /* 0x054 */ s32 flags;
    /* 0x058 */ s32 frame;
    /* 0x05C */ s32 mode;
    /* 0x060 */ s32 stage;
    /* 0x064 */ s32 second_glow;
    /* 0x068 */ s32 pmode;
    /* 0x06C */ s32 n;
    /* 0x070 */ Vec a[64];
    /* 0x370 */ Vec b[64];
    /* 0x670 */ s32 prog[64];
    /* 0x770 */ s32 mote_rate;
    /* 0x774 */ f32 spread;
    /* 0x778 */ f32 grow_size;
    /* 0x77C */ f32 base_size;
    /* 0x780 */ s16 h764;
    /* 0x782 */ s16 h766;
    /* 0x784 */ s16 h768;
    /* 0x786 */ s16 h76a;
    /* 0x788 */ s16 h76c;
    /* 0x78A */ s16 h76e;
    /* 0x78C */ u8 col_r;
    /* 0x78D */ u8 col_g;
    /* 0x78E */ u8 col_b;
    /* 0x78F */ u8 amax1;
    /* 0x790 */ u8 col2_r;
    /* 0x791 */ u8 col2_g;
    /* 0x792 */ u8 col2_b;
    /* 0x793 */ u8 amax2;
    /* 0x794 */ f32 f778;
    /* 0x798 */ s32 start[24];
    /* 0x7F8 */ s32 row_rate;
    /* 0x7FC */ f32 f7e0;
    /* 0x800 */ f32 f7e4;
    /* 0x804 */ f32 f7e8;
    /* 0x808 */ f32 f7ec;
    /* 0x80C */ u8 row_color[4];
    /* 0x810 */ s32 lap[24][16];
    /* 0xE10 */ s32 cell[24][16];
    /* 0x1410 */ s32 grid_rate;
    /* 0x1414 */ f32 f13f8;
    /* 0x1418 */ f32 f13fc;
    /* 0x141C */ u8 g_color[4];
} FxGB150Work;

/* The scratch of b150's grid update (0x1FB4 bytes on its stack): the aim and the mote tables. The grid's own place and
 * draw bodies see the part from 0x49C on through their own views. */
typedef struct FxGB150Scratch {
    /* 0x000 */ Vec d;
    /* 0x00C */ f32 flight;
    /* 0x010 */ s32 rot[3];          /* [1] is the yaw the motes fly along */
    /* 0x01C */ Vec pts[64];
    /* 0x31C */ f32 size[64];
    /* 0x41C */ u8 alpha1[64];
    /* 0x45C */ u8 alpha2[64];
    /* 0x49C */ u8 pad49c[0x1FB4 - 0x49C];
} FxGB150Scratch;

#endif /* EFFECT_LIB_FXMOTE_GRID128_H */
