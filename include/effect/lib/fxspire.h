/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "spire" effects of the b025 family (b025, b026, b040; src/effect/lib/spire): a column of light that is aimed from
 * the source at the target and built from many parts: 128 glow sprites, 96 orbiting sparks on a cylinder, two
 * flat rings, 32 wavy bolts of 11 points, a helix, a disc and a halo, and two big sprites at the tip. FxSpire is the
 * effect's work area (at +0x30C of the controller), FxSpireScratch the per-frame scratch that the update builds on its
 * stack. The place and draw bodies of the single parts (fx_motes128c_place, fx_orbit64c_*, fx_rings2x2_place,
 * fx_helix64b_*, fx_disc33_place, fx_halo33_draw_r2) see the same areas through their own views.
 */
#ifndef EFFECT_LIB_FXSPIRE_H
#define EFFECT_LIB_FXSPIRE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxSpire {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;           /* 1..5 while the parts start one after the other, 0xFFFF fades out, 0x10000 means over */
    /* 0x028 */ s32 k28;
    /* 0x02C */ f32 k2C;
    /* 0x030 */ s32 k30;
    /* 0x034 */ s32 k34;
    /* 0x038 */ Mtx mtx1;            /* the transform of the effect, aimed from the start point */
    /* 0x068 */ f32 len;             /* distance from the start point to the target */
    /* 0x06C */ s32 seed;
    /* 0x070 */ s32 prog_a;          /* growth of the 128 sprites */
    /* 0x074 */ s32 rate_a;
    /* 0x078 */ f32 motes128c_radius;
    /* 0x07C */ f32 motes128c_wobble_radius;
    /* 0x080 */ f32 motes128c_size1_base;
    /* 0x084 */ f32 motes128c_size1_wobble;
    /* 0x088 */ f32 motes128c_size2_base;
    /* 0x08C */ f32 motes128c_size2_wobble;
    /* 0x090 */ u8 col_a[3];
    /* 0x093 */ u8 amax_a;
    /* 0x094 */ Vec tip;
    /* 0x0A0 */ s32 prog_b;          /* growth of the tip sprites */
    /* 0x0A4 */ s32 rate_b;
    /* 0x0A8 */ f32 kA8;
    /* 0x0AC */ f32 kAC;
    /* 0x0B0 */ f32 kB0;
    /* 0x0B4 */ f32 tip_drop;
    /* 0x0B8 */ u8 col_b1[3];
    /* 0x0BB */ u8 amax_b1;
    /* 0x0BC */ u8 col_b2[3];
    /* 0x0BF */ u8 amax_b2;
    /* 0x0C0 */ s32 prog96[96];
    /* 0x240 */ s32 lap96[96];
    /* 0x3C0 */ s32 rate96;
    /* 0x3C4 */ s32 rate;
    /* 0x3C8 */ f32 shell_radius;
    /* 0x3CC */ f32 width;
    /* 0x3D0 */ u8 col96[3];
    /* 0x3D3 */ u8 amax96;
    /* 0x3D4 */ Vec org[2];
    /* 0x3EC */ f32 ka[2];
    /* 0x3F4 */ f32 outer_scale;
    /* 0x3F8 */ s32 odd_base;
    /* 0x3FC */ f32 odd_mul;
    /* 0x400 */ s32 prog_c;
    /* 0x404 */ s32 prog_d;
    /* 0x408 */ s32 rate_cd;
    /* 0x40C */ u8 col_ca[4];
    /* 0x410 */ u8 col_cb[4];
    /* 0x414 */ Mtx mtx2;            /* the transform aimed from the tip */
    /* 0x444 */ Vec aim_src;
    /* 0x450 */ Vec aim_dir;
    /* 0x45C */ f32 aim_len;
    /* 0x460 */ s32 prog32[32];
    /* 0x4E0 */ s32 lap32[32];
    /* 0x560 */ s32 rate32;
    /* 0x564 */ s32 step32;
    /* 0x568 */ f32 bolt_wobble;
    /* 0x56C */ f32 wd;
    /* 0x570 */ u8 col32[3];
    /* 0x573 */ u8 amax32;
    /* 0x574 */ s32 prog_e;
    /* 0x578 */ s32 rate_e;
    /* 0x57C */ s16 flag_e;
    /* 0x57E */ s16 pad57e;
    /* 0x580 */ s32 prog_f;
    /* 0x584 */ s32 spin;
    /* 0x588 */ f32 k588;
    /* 0x58C */ f32 width_a;
    /* 0x590 */ f32 width_b;
    /* 0x594 */ f32 amp;
    /* 0x598 */ s16 atlas[6];
    /* 0x5A4 */ u8 cA[3];
    /* 0x5A7 */ u8 cB[3];
    /* 0x5AA */ u8 alphaA;
    /* 0x5AB */ u8 alphaB;
    /* 0x5AC */ f32 disc33_radius;
    /* 0x5B0 */ f32 disc33_rim_width;
    /* 0x5B4 */ u8 c1[3];
    /* 0x5B7 */ u8 c2[3];
    /* 0x5BA */ u8 amax_g;
    /* 0x5BB */ u8 pad5bb;
    /* 0x5BC */ s32 odd_base_g;
    /* 0x5C0 */ s32 prog_g;
    /* 0x5C4 */ s32 rate_g;
    /* 0x5C8 */ s32 light_lv;
    /* 0x5CC */ s32 light_slot;
    /* 0x5D0 */ s32 light_flags;
    /* 0x5D4 */ u8 lcol[3];
    /* 0x5D7 */ u8 pad5d7;
} FxSpire; /* size 0x5D8 */

typedef struct FxSpireScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 pad28[0xC];
    /* 0x0034 */ Vec pts128[128];
    /* 0x0634 */ f32 size1[128];
    /* 0x0834 */ f32 size2[128];
    /* 0x0A34 */ u8 alpha128[128];
    /* 0x0AB4 */ Vec tip;
    /* 0x0AC0 */ f32 tipw;
    /* 0x0AC4 */ f32 tiph;
    /* 0x0AC8 */ u8 tipa;
    /* 0x0AC9 */ u8 pad0ac9[3];
    /* 0x0ACC */ Vec orb[96][7];
    /* 0x2A4C */ f32 orbsize[96][7];
    /* 0x34CC */ u8 orbalpha[96];
    /* 0x352C */ f32 rad[2];
    /* 0x3534 */ f32 x[2][2][17];
    /* 0x3644 */ f32 z[2][2][17];
    /* 0x3754 */ Vec bolt[32][11];
    /* 0x47D4 */ f32 boltsize[32][11];
    /* 0x4D54 */ u8 boltalpha[32];
    /* 0x4D74 */ u8 pad4d74[0x5090 - 0x4D74];
    /* 0x5090 */ u8 pad5090[0x52B0 - 0x5090];
} FxSpireScratch;

#endif /* EFFECT_LIB_FXSPIRE_H */
