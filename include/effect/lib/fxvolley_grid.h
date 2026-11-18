/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The vgrid family (b102, b107; src/effect/lib/volley_grid): a relative of the volley family (fxvolley.h) without the disc
 * draw and the impact. One (b102, room for four) or two (b107) shots fly from the attachment points of the first target
 * to the second target, each with its own aim matrix. The shot's disc point (disc, in the shot's frame) rises on an arc
 * along the line. Two trails follow it: 32 sprites placed round the disc point (trail 1) and 64 sprites that drift out
 * of the point where the disc was when they (re)started (trail 2, the shared fx_volley_trail_place_r2/_r3). Once the
 * stage reaches 1 the shared 24 x 16 grid (fx_grid24_place_n1/_n2) runs round the target. b107 adds 128 sparks round
 * the controller's source point (fx_sparks128_draw_r3). Both modules use the same member names, so one set of templates
 * serves both; the arrays have the module's shot count. FxVgWork* is the effect's work area (+0x30C of the controller),
 * FxVgScratch* the per-frame scratch of the step.
 */
#ifndef EFFECT_LIB_FXVOLLEY_GRID_H
#define EFFECT_LIB_FXVOLLEY_GRID_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxVgWork102 {
    /* 0x0000 */ GameTexBuf* tex[5];  /* unused, unused, unused, grid and trail sprite, unused */
    /* 0x0014 */ Vec pos[4];          /* start point of each shot */
    /* 0x0044 */ Vec dst;             /* the target point (the controller's dst) */
    /* 0x0050 */ Vec dir;             /* dst - pos[i] of the last shot aimed */
    /* 0x005C */ Mtx mtx[4];          /* aim matrix of each shot */
    /* 0x011C */ s32 w11c;
    /* 0x0120 */ s32 frame;
    /* 0x0124 */ s32 stage;           /* 1 grid on, 0xFFFF fade-out, 0x10000 over */
    /* 0x0128 */ s32 count;           /* number of shots */
    /* 0x012C */ s32 hit[4];          /* progress of each shot: 0..0x4000 flight, then up to 0x8000 */
    /* 0x013C */ s32 go[4];           /* the shot moves while non-zero */
    /* 0x014C */ s32 rate_fly;
    /* 0x0150 */ s32 rate_hit;
    /* 0x0154 */ f32 arc_r;
    /* 0x0158 */ f32 arc_h;           /* depth of the flight's arc */
    /* 0x015C */ Vec disc[4];         /* the shot's point in its own frame */
    /* trail 1: 32 sprites per shot round the disc point */
    /* 0x018C */ s32 prog1[4][64];
    /* 0x058C */ s32 rate1;
    /* 0x0590 */ s32 spin1;
    /* 0x0594 */ f32 u0;
    /* 0x0598 */ f32 u1;
    /* 0x059C */ f32 u2;
    /* 0x05A0 */ f32 u3;
    /* 0x05A4 */ f32 u4;
    /* 0x05A8 */ u8 col1[4];
    /* trail 2: 64 sprites per shot */
    /* 0x05AC */ Vec org2[4][64];
    /* 0x11AC */ s32 prog2[4][64];
    /* 0x15AC */ s32 rate2;
    /* 0x15B0 */ s32 spin2;
    /* 0x15B4 */ f32 v0;
    /* 0x15B8 */ f32 v1;
    /* 0x15BC */ f32 v2;
    /* 0x15C0 */ f32 v3;
    /* 0x15C4 */ f32 v4;
    /* 0x15C8 */ u8 col2[4];
    /* the 24 x 16 grid */
    /* 0x15CC */ s32 row_prog[24];
    /* 0x162C */ s32 row_rate;
    /* 0x1630 */ f32 row_k;
    /* 0x1634 */ f32 row_m;
    /* 0x1638 */ f32 row_y;
    /* 0x163C */ f32 row_dy;
    /* 0x1640 */ u8 row_col[4];
    /* 0x1644 */ s32 prog_a[24][16];
    /* 0x1C44 */ s32 prog_b[24][16];
    /* 0x2244 */ s32 g_rate;
    /* 0x2248 */ f32 g_r;
    /* 0x224C */ f32 g_y;
    /* 0x2250 */ u8 g_col[4];
    /* the light (set at the start, read by the epilog) */
    /* 0x2254 */ s32 light_ph;
    /* 0x2258 */ s32 light_lv;
    /* 0x225C */ s32 light_slot;
    /* 0x2260 */ s32 light_flags;
    /* 0x2264 */ u8 lcol[3];
    /* 0x2267 */ u8 pad2267;
} FxVgWork102; /* size 0x2268 */

typedef struct FxVgScratch102 {
    /* 0x0000 */ f32 len[4];          /* distance from each shot's start to the target */
    /* 0x0010 */ Vec pos1[4][32];
    /* 0x0610 */ f32 size1[4][32];
    /* 0x0810 */ f32 alpha1[4][32];
    /* 0x0A10 */ Vec pos2[4][64];
    /* 0x1610 */ f32 size2[4][64];
    /* 0x1A10 */ f32 alpha2[4][64];
    /* 0x1E10 */ Vec row_pos[24];
    /* 0x1F30 */ f32 row_y[24];
    /* 0x1F90 */ u8 row_alpha[24];
    /* 0x1FA8 */ Vec gpos[24][16];
    /* 0x31A8 */ f32 gy[24][16];
    /* 0x37A8 */ u8 galpha[24][16];
} FxVgScratch102; /* size 0x3928 */

typedef struct FxVgWork107 {
    /* 0x0000 */ GameTexBuf* tex[5];  /* unused, sparks, unused, grid and trail sprite, unused */
    /* 0x0014 */ Vec pos[2];
    /* 0x002C */ Vec dst;
    /* 0x0038 */ Vec dir;
    /* 0x0044 */ Mtx mtx[2];
    /* 0x00A4 */ s32 w11c;
    /* 0x00A8 */ s32 frame;
    /* 0x00AC */ s32 stage;
    /* 0x00B0 */ s32 count;
    /* 0x00B4 */ s32 hit[2];
    /* 0x00BC */ s32 go[2];
    /* 0x00C4 */ s32 rate_fly;
    /* 0x00C8 */ s32 rate_hit;
    /* 0x00CC */ f32 arc_r;
    /* 0x00D0 */ f32 arc_h;
    /* 0x00D4 */ Vec disc[2];
    /* 0x00EC */ s32 prog1[2][64];
    /* 0x02EC */ s32 rate1;
    /* 0x02F0 */ s32 spin1;
    /* 0x02F4 */ f32 u0;
    /* 0x02F8 */ f32 u1;
    /* 0x02FC */ f32 u2;
    /* 0x0300 */ f32 u3;
    /* 0x0304 */ f32 u4;
    /* 0x0308 */ u8 col1[4];
    /* 0x030C */ Vec org2[2][64];
    /* 0x090C */ s32 prog2[2][64];
    /* 0x0B0C */ s32 rate2;
    /* 0x0B10 */ s32 spin2;
    /* 0x0B14 */ f32 v0;
    /* 0x0B18 */ f32 v1;
    /* 0x0B1C */ f32 v2;
    /* 0x0B20 */ f32 v3;
    /* 0x0B24 */ f32 v4;
    /* 0x0B28 */ u8 col2[4];
    /* 0x0B2C */ s32 row_prog[24];
    /* 0x0B8C */ s32 row_rate;
    /* 0x0B90 */ f32 row_k;
    /* 0x0B94 */ f32 row_m;
    /* 0x0B98 */ f32 row_y;
    /* 0x0B9C */ f32 row_dy;
    /* 0x0BA0 */ u8 row_col[4];
    /* 0x0BA4 */ s32 prog_a[24][16];
    /* 0x11A4 */ s32 prog_b[24][16];
    /* 0x17A4 */ s32 g_rate;
    /* 0x17A8 */ f32 g_r;
    /* 0x17AC */ f32 g_y;
    /* 0x17B0 */ u8 g_col[4];
    /* the 128 sparks round the controller's source point */
    /* 0x17B4 */ s32 sp_mode;         /* 0 off, 1 running, 2 ending */
    /* 0x17B8 */ s32 sp_frame;
    /* 0x17BC */ s32 sp_prog[128];
    /* 0x19BC */ s16 sp_lap[128];
    /* 0x1ABC */ s32 sp_rate;
    /* 0x1AC0 */ s32 sp_acc;
    /* 0x1AC4 */ s32 sp_1ac4;
    /* 0x1AC8 */ s32 sp_spin;
    /* 0x1ACC */ f32 sp_r;
    /* 0x1AD0 */ f32 sp_s1;
    /* 0x1AD4 */ f32 sp_s0;
    /* 0x1AD8 */ u8 sp_col[4];
    /* 0x1ADC */ s32 light_ph;
    /* 0x1AE0 */ s32 light_lv;
    /* 0x1AE4 */ s32 light_slot;
    /* 0x1AE8 */ s32 light_flags;
    /* 0x1AEC */ u8 lcol[3];
    /* 0x1AEF */ u8 pad1aef;
} FxVgWork107; /* size 0x1AF0 */

typedef struct FxVgScratch107 {
    /* 0x0000 */ f32 len[2];
    /* 0x0008 */ Vec pos1[2][32];
    /* 0x0308 */ f32 size1[2][32];
    /* 0x0408 */ f32 alpha1[2][32];
    /* 0x0508 */ Vec pos2[2][64];
    /* 0x0B08 */ f32 size2[2][64];
    /* 0x0D08 */ f32 alpha2[2][64];
    /* 0x0F08 */ Vec row_pos[24];
    /* 0x1028 */ f32 row_y[24];
    /* 0x1088 */ u8 row_alpha[24];
    /* 0x10A0 */ Vec gpos[24][16];
    /* 0x22A0 */ f32 gy[24][16];
    /* 0x28A0 */ u8 galpha[24][16];
    /* 0x2A20 */ Vec sp_pts[128];
    /* 0x3020 */ f32 sp_size[128];
    /* 0x3220 */ u8 sp_alpha[128];
} FxVgScratch107; /* size 0x32A0 */

#endif /* EFFECT_LIB_FXVOLLEY_GRID_H */
