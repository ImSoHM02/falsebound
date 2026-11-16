/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The second kind of "path stream" effects (src/effect/lib/path2, z037 and z048, and the sibling variants of z071
 * and z047): the glowing motes of fxpath.h again, with 18 sprites per segment in ring B, six trailing sprites per
 * ring B sprite in ring C and a ring D of glints (one per ring C sprite). Ring A runs on a texture atlas, ring C on
 * another one. FxPath2Work is the effect's work area (at +0x30C of the controller), FxPath2Scratch the per-frame
 * scratch that the update builds on its stack.
 */
#ifndef EFFECT_LIB_FXPATH2_H
#define EFFECT_LIB_FXPATH2_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxPath2Work {
    /* 0x0000 */ GameTexBuf* tex[4]; /* ring A sprite, ring B/C sprite, glint sprite, atlas of ring C */
    /* 0x0010 */ Vec bpos[6];        /* attachment points of the second target mask: the corners of the path */
    /* 0x0058 */ Vec cur;            /* the current end of the path */
    /* 0x0064 */ s32 nseg;           /* segments of the path that the rings B and C already run along */
    /* 0x0068 */ s32 tail_t;         /* progress of that front, 0..0x4000 */
    /* 0x006C */ s32 t;              /* progress along the current segment, 0..0x4000 */
    /* 0x0070 */ s32 moving;         /* 0: still, 1: the end of the path moves, 2: the front of rings B and C moves */
    /* 0x0074 */ s32 seg;            /* current segment */
    /* 0x0078 */ s32 rate;
    /* 0x007C */ Vec path_start;            /* start of the path (the first target's attachment point) */
    /* 0x0088 */ Vec v84;
    /* 0x0094 */ Vec v90;
    /* 0x00A0 */ s32 w9c;
    /* 0x00A4 */ s32 frame;
    /* 0x00A8 */ s32 stage;          /* grows to 0xFFFF while the effect runs, 0x10000 when it is over */
    /* 0x00AC */ s32 sub;            /* 0: ring A starting, 1: B and C run, 2: A has ended, 3: B has ended */
    /* 0x00B0 */ s32 blend_a;        /* blend mode of ring A, -1 = none */
    /* 0x00B4 */ s32 wb0;
    /* 0x00B8 */ s32 wb4;
    /* ring A: 128 motes */
    /* 0x00BC */ Vec start[128];
    /* 0x06BC */ Vec end[128];
    /* 0x0CBC */ s32 prog_a[128];
    /* 0x0EBC */ s16 live_a[128];
    /* 0x0FBC */ s32 rate_a;
    /* 0x0FC0 */ f32 a_lift;
    /* 0x0FC4 */ f32 a_flat;
    /* 0x0FC8 */ f32 a_grow;
    /* 0x0FCC */ f32 a_wobble;
    /* 0x0FD0 */ f32 a_size;
    /* 0x0FD4 */ f32 a_size_grow;
    /* 0x0FD8 */ f32 a_size_wobble;
    /* 0x0FDC */ f32 fdc;
    /* 0x0FE0 */ s16 atlas_a[6];     /* width, height, first cell u, v, cell width, height (texels) */
    /* 0x0FEC */ u8 col_a[4];        /* sprite colour; the alpha is the largest alpha of ring A */
    /* 0x0FF0 */ s32 blend_b;        /* blend mode of rings B and C, -1 = none */
    /* ring B: 18 sprites round each segment */
    /* 0x0FF4 */ s32 prog_b[3][18];
    /* 0x10CC */ s32 rate_b;
    /* 0x10D0 */ f32 b_radius;
    /* 0x10D4 */ f32 b_lift;
    /* 0x10D8 */ f32 b_size;
    /* 0x10DC */ f32 b_size_grow;
    /* 0x10E0 */ u8 col_b[4];
    /* ring C: six sprites trailing off each ring B sprite */
    /* 0x10E4 */ Vec org_c[3][18][6];
    /* 0x2014 */ s16 live_c[3][18][6];
    /* 0x229C */ s32 prog_c[3][18][6];
    /* 0x27AC */ s32 rate_c;
    /* 0x27B0 */ f32 c_radius;
    /* 0x27B4 */ f32 c_radius_grow;
    /* 0x27B8 */ f32 c_size;
    /* 0x27BC */ f32 c_size_grow;
    /* 0x27C0 */ u8 col_c[4];
    /* 0x27C4 */ s16 atlas_c[6];     /* the same window as atlas_a, for ring C */
    /* 0x27D0 */ f32 glint_size;             /* glint size */
    /* 0x27D4 */ f32 glint_size_grow;
    /* 0x27D8 */ u8 col_d[4];
} FxPath2Work; /* size 0x27DC */

/*
 * The third layout of the path stream (z071 and z047): FxPath2Work without the fourth ring A radius (r3), so every
 * member from the sprite sizes on sits 4 bytes lower. Ring A is a sphere again (fx_path3_place_a is
 * fx_motes128f_place_n1 on this layout), the scratch is FxPath2Scratch.
 */
typedef struct FxPath3Work {
    /* 0x0000 */ GameTexBuf* tex[4]; /* ring A sprite, ring B/C atlas sprite, glint sprite, atlas of ring C */
    /* 0x0010 */ Vec bpos[6];
    /* 0x0058 */ Vec cur;
    /* 0x0064 */ s32 nseg;
    /* 0x0068 */ s32 tail_t;
    /* 0x006C */ s32 t;
    /* 0x0070 */ s32 moving;
    /* 0x0074 */ s32 seg;
    /* 0x0078 */ s32 rate;
    /* 0x007C */ Vec path_start;
    /* 0x0088 */ Vec v84;
    /* 0x0094 */ Vec v90;
    /* 0x00A0 */ s32 w9c;
    /* 0x00A4 */ s32 frame;
    /* 0x00A8 */ s32 stage;
    /* 0x00AC */ s32 sub;
    /* 0x00B0 */ s32 blend_a;
    /* 0x00B4 */ s32 wb0;
    /* 0x00B8 */ s32 wb4;
    /* 0x00BC */ Vec start[128];
    /* 0x06BC */ Vec end[128];
    /* 0x0CBC */ s32 prog_a[128];
    /* 0x0EBC */ s16 live_a[128];
    /* 0x0FBC */ s32 rate_a;
    /* 0x0FC0 */ f32 a_radius;
    /* 0x0FC4 */ f32 a_grow;
    /* 0x0FC8 */ f32 a_wobble;
    /* 0x0FCC */ f32 a_size;
    /* 0x0FD0 */ f32 a_size_grow;
    /* 0x0FD4 */ f32 a_size_wobble;
    /* 0x0FD8 */ f32 fd8;
    /* 0x0FDC */ s16 atlas_a[6];
    /* 0x0FE8 */ u8 col_a[4];
    /* 0x0FEC */ s32 blend_b;
    /* 0x0FF0 */ s32 prog_b[3][18];
    /* 0x10C8 */ s32 rate_b;
    /* 0x10CC */ f32 b_radius;
    /* 0x10D0 */ f32 b_lift;
    /* 0x10D4 */ f32 b_size;
    /* 0x10D8 */ f32 b_size_grow;
    /* 0x10DC */ u8 col_b[4];
    /* 0x10E0 */ Vec org_c[3][18][6];
    /* 0x2010 */ s16 live_c[3][18][6];
    /* 0x2298 */ s32 prog_c[3][18][6];
    /* 0x27A8 */ s32 rate_c;
    /* 0x27AC */ f32 c_radius;
    /* 0x27B0 */ f32 c_radius_grow;
    /* 0x27B4 */ f32 c_size;
    /* 0x27B8 */ f32 c_size_grow;
    /* 0x27BC */ u8 col_c[4];
    /* 0x27C0 */ s16 atlas_c[6];
    /* 0x27CC */ f32 glint_size;
    /* 0x27D0 */ f32 glint_size_grow;
    /* 0x27D4 */ u8 col_d[4];
} FxPath3Work; /* size 0x27D8 */

typedef struct FxPath2Scratch {
    /* 0x0000 */ Vec pts_a[128];
    /* 0x0600 */ f32 size_a[128];
    /* 0x0800 */ u8 alpha_a[128];
    /* 0x0880 */ Vec pos_b[3][18];
    /* 0x0B08 */ f32 size_b[3][18];
    /* 0x0BE0 */ u8 alpha_b[3][18];
    /* 0x0C18 */ Vec pos_c[3][18][6];
    /* 0x1B48 */ f32 size_c[3][18][6];
    /* 0x2058 */ u8 alpha_c[3][18][6];
    /* 0x219C */ Vec pos_d[3][18][6];
    /* 0x30CC */ f32 size_d[3][18][6];
    /* 0x35DC */ u8 alpha_d[3][18][6];
} FxPath2Scratch; /* size 0x3720 */

#endif /* EFFECT_LIB_FXPATH2_H */
