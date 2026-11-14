/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The second part of b125 (src/effect/lib/ch125): after the chain part (FxChainTop, 0x2A50 bytes at +0x30C of the
 * controller) comes this work area (+0x2D5C): 100 sparks that fall into the controller's source point and then rise
 * from it (fx_ch125_sparks_place / _draw), and from stage 5 on the burst round the target point: a sphere of 32 rays
 * (fx_sphere32_place, fx_ch125_rays_draw), a screen-copy shell of 16 x 33 points (fx_ch125_mb_place,
 * fx_ch125_shell_draw) and eight model shells (fx_model8_mtx_r4, fx_model8_draw_r2). The older shared bodies see the
 * area through their own views; the names here follow those views where they exist.
 */
#ifndef EFFECT_LIB_FXCH125_H
#define EFFECT_LIB_FXCH125_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxCh125Work {
    /* 0x0000 */ GameTexBuf* tex[5];  /* rays, shell and second sparks, sparks, ..., ... */
    /* 0x0014 */ u8 pad14[0x18 - 0x14];
    /* 0x0018 */ Vec center;          /* the controller's dst, every frame */
    /* 0x0024 */ Vec p24;             /* the same (copied into the scratch's origin) */
    /* 0x0030 */ Vec start;           /* the same (the sphere's origin) */
    /* 0x003C */ u8 pad3c[0x48 - 0x3C];
    /* 0x0048 */ s32 k48;
    /* 0x004C */ s32 frame;
    /* 0x0050 */ s32 stage;
    /* 0x0054 */ f32 depth;           /* view depth of the source point when it is nearer than dst, else 0 */
    /* 0x0058 */ Vec p58;             /* the controller's dst, every frame */
    /* 0x0064 */ s32 k64;
    /* 0x0068 */ s32 k68;
    /* 0x006C */ f32 k6c;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ s32 k74;
    /* 0x0078 */ s32 k78;
    /* 0x007C */ s32 k7c;
    /* 0x0080 */ u8 pad80[0xB0 - 0x80];
    /* 0x00B0 */ s32 kb0;
    /* 0x00B4 */ s32 kb4;
    /* 0x00B8 */ s32 fade;            /* the shell's alpha ramp level */
    /* 0x00BC */ s32 fade_rate;
    /* 0x00C0 */ s32 shell_lv;        /* the shell's colour level */
    /* 0x00C4 */ s32 kc4;
    /* 0x00C8 */ f32 ta[16][33];      /* the shell's tables (fx_ch125_mb_place) */
    /* 0x0908 */ f32 tb[16][33];
    /* 0x1148 */ f32 tc[16][33];
    /* 0x1988 */ f32 td[16][33];
    /* 0x21C8 */ s32 spin;
    /* 0x21CC */ f32 mb_r0;
    /* 0x21D0 */ f32 mb_r1;
    /* 0x21D4 */ s32 grow;
    /* 0x21D8 */ s32 grow_max;
    /* 0x21DC */ s32 k21dc;
    /* 0x21E0 */ s32 k21e0;
    /* 0x21E4 */ s32 grow_rate;
    /* 0x21E8 */ s32 k21e8;
    /* 0x21EC */ s32 k21ec;
    /* 0x21F0 */ u8 shell_col[4];
    /* 0x21F4 */ u8 ramp[17];
    /* 0x2205 */ u8 pad2205[0x241C - 0x2205];
    /* 0x241C */ Vec spos[100];       /* the sparks' origins */
    /* 0x28CC */ s32 sprog[100];
    /* 0x2A5C */ s16 sflag[100];      /* non-zero: the spark's radius is scaled by k2b44 */
    /* 0x2B24 */ f32 k2b24;
    /* 0x2B28 */ s32 k2b28;
    /* 0x2B2C */ s32 srate;
    /* 0x2B30 */ s32 k2b30;
    /* 0x2B34 */ s32 place_spin;
    /* 0x2B38 */ s32 draw_spin;
    /* 0x2B3C */ f32 k2b3c;           /* sphere radius of the falling sparks: k2b3c + k2b40 * sin */
    /* 0x2B40 */ f32 k2b40;
    /* 0x2B44 */ f32 k2b44;
    /* 0x2B48 */ f32 k2b48;           /* size: k2b48 + sin * (k2b4c + k2b50 * sin) */
    /* 0x2B4C */ f32 k2b4c;
    /* 0x2B50 */ f32 k2b50;
    /* 0x2B54 */ u8 scol[4];          /* the sparks' colour and alpha */
    /* 0x2B58 */ s32 boost;           /* extra alpha towards 0x80, falls by boost_rate */
    /* 0x2B5C */ s32 boost_rate;
    /* 0x2B60 */ s32 k2b60;
    /* 0x2B64 */ u8 pad2b64[0x2B8C - 0x2B64];
    /* 0x2B8C */ s32 sphere_prog;
    /* 0x2B90 */ s32 sphere_rate;
    /* 0x2B94 */ s16 sphere_done;
    /* 0x2B96 */ u8 pad2b96[2];
    /* 0x2B98 */ s32 left;
    /* 0x2B9C */ s32 seed;
    /* 0x2BA0 */ f32 k2ba0;
    /* 0x2BA4 */ f32 k2ba4;
    /* 0x2BA8 */ f32 k2ba8;
    /* 0x2BAC */ f32 k2bac;
    /* 0x2BB0 */ s16 h2bb0[6];
    /* 0x2BBC */ u8 ray_col[3];
    /* 0x2BBF */ u8 c2bbf[3];
    /* 0x2BC2 */ u8 sph_alpha;
    /* 0x2BC3 */ u8 sph_amax;
    /* 0x2BC4 */ u8 pad2bc4[0x2BF0 - 0x2BC4];
    /* 0x2BF0 */ s32 k2bf0;
    /* 0x2BF4 */ Mtx mtx[8];          /* the model shells (fx_model8_mtx_r4) */
    /* 0x2D74 */ Vec morg[8];
    /* 0x2DD4 */ Vec inner[2][25];
    /* 0x302C */ Vec outer[2][25];
    /* 0x3284 */ s32 mprog[8];
    /* 0x32A4 */ s32 mrate;
    /* 0x32A8 */ u8 mcol[8];
    /* 0x32B0 */ s32 k32b0;
    /* 0x32B4 */ s32 k32b4;
    /* 0x32B8 */ s32 k32b8;
    /* 0x32BC */ s32 k32bc;
    /* 0x32C0 */ u8 c32c0[3];
    /* 0x32C3 */ u8 pad32c3;
} FxCh125Work; /* size 0x32C4 */

/* The step's scratch (frame offset 0x38 in the original). */
typedef struct FxCh125Scratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;          /* the work's p24 */
    /* 0x0010 */ u8 pad10[0x124 - 0x10];
    /* 0x0124 */ Vec sph_org;         /* fx_sphere32_place */
    /* 0x0130 */ Vec sph_pts[32];
    /* 0x02B0 */ u8 pad2b0[4];
    /* 0x02B4 */ u8 sph_alpha;
    /* 0x02B5 */ u8 pad2b5[3];
    /* 0x02B8 */ f32 size_a;
    /* 0x02BC */ f32 size_b;
    /* 0x02C0 */ Vec mb_org;          /* fx_ch125_mb_place */
    /* 0x02CC */ u8 pad2cc[0x2E0 - 0x2CC];
    /* 0x02E0 */ Vec spos[100];       /* fx_ch125_sparks_place */
    /* 0x0790 */ f32 sscale[100];
    /* 0x0920 */ u8 salpha[100];
    /* 0x0984 */ Vec spos2[100];
    /* 0x0E34 */ u8 padE34[0x2A74 - 0xE34];
    /* 0x2A74 */ u8 malpha[8][2];     /* fx_model8_mtx_r4 / fx_model8_draw_r2 */
    /* 0x2A84 */ u8 pad2a84[0x2A90 - 0x2A84];
} FxCh125Scratch; /* size 0x2A90 */

/* Callees of the step, defined after it. */
struct FxSphere32Work;
struct FxSphere32Scratch;
struct FxWaveCtl_fxmodel8mtxr4;
struct FxModel8Work_fxmodel8mtxr4;
struct FxModel8Scratch_fxmodel8mtxr4;
struct FxModel8DrawWork_fxmodel8drawr2;
struct FxModel8Scratch_fxmodel8drawr2;
static void fx_ch125_sparks_place(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s);
static void fx_ch125_mb_place(void* unused, FxCh125Work* w, FxCh125Scratch* s);
static void fx_ch125_sparks_draw(FxWaveCtl* host, FxCh125Work* w, FxCh125Scratch* s);
static void fx_ch125_rays_draw(FxWaveCtl* host, FxCh125Work* w, FxCh125Scratch* s);
static void fx_ch125_shell_draw(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s);
static void fx_sphere32_place(void* unused, struct FxSphere32Work* w, struct FxSphere32Scratch* s);
static void fx_model8_mtx_r4(struct FxWaveCtl_fxmodel8mtxr4* ctl, struct FxModel8Work_fxmodel8mtxr4* w, struct FxModel8Scratch_fxmodel8mtxr4* s);
static void fx_model8_draw_r2(void* unused, struct FxModel8DrawWork_fxmodel8drawr2* w, struct FxModel8Scratch_fxmodel8drawr2* s);

#endif /* EFFECT_LIB_FXCH125_H */
