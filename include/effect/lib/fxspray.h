/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "spray" effects of the b004 family (b004, b005, b016, b088, b122; src/effect/lib/spray): a glowing spray in
 * two parts that run side by side. Part A (FxSprayA, at +0x30C of the controller) flies 128 big motes and 48 small
 * ones from the source to the target; part B (FxSprayB, at +0x152C) puts 6 expanding rings, 96 trailing sparks and
 * 100 sprites round the target. Each part keeps one stage counter (0xFFFF starts the fade-out, 0x10000 means over),
 * a frame counter and a light that fades in and out. The place functions of the motes, rings and sparks
 * (fx_motes128_place, fx_motes48_place, fx_rings6_place, fx_swarm96_place, fx_strips96_draw) see the same areas
 * through their own views.
 */
#ifndef EFFECT_LIB_FXSPRAY_H
#define EFFECT_LIB_FXSPRAY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxSprayA {
    /* 0x000 */ GameTexBuf* tex[3];  /* big glow, small glow, second small glow (loaded but not drawn) */
    /* 0x00C */ u8 pad0c[0x24 - 0x0C];
    /* 0x024 */ Vec dirv;
    /* 0x030 */ Vec center;
    /* 0x03C */ s32 flags;
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 stage;           /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x048 */ f32 lift;
    /* 0x04C */ f32 near_z;
    /* 0x050 */ Vec start[128];
    /* 0x650 */ Vec end[128];
    /* 0xC50 */ s32 prog[128];
    /* 0xE50 */ s32 rate;
    /* 0xE54 */ s32 rate_sin;
    /* 0xE58 */ f32 wobble_grow;
    /* 0xE5C */ f32 wobble_radius;
    /* 0xE60 */ f32 size_swing;
    /* 0xE64 */ f32 size_base;
    /* 0xE68 */ s16 atlas[6];        /* width, height, first cell u, v, cell width, height (texels) */
    /* 0xE74 */ u8 col[3];
    /* 0xE77 */ u8 amax1;
    /* 0xE78 */ u8 cb[3];
    /* 0xE7B */ u8 amax2;
    /* 0xE7C */ f32 kE7C;
    /* 0xE80 */ Vec start48[48];
    /* 0x10C0 */ s32 prog48[48];
    /* 0x1180 */ s32 rate48;
    /* 0x1184 */ s16 kind[48];
    /* 0x11E4 */ f32 k11E4;
    /* 0x11E8 */ f32 k11E8;
    /* 0x11EC */ f32 k11EC;
    /* 0x11F0 */ f32 k11F0;
    /* 0x11F4 */ f32 k11F4;
    /* 0x11F8 */ u8 col48a[3];
    /* 0x11FB */ u8 amax48a;
    /* 0x11FC */ u8 col48b[3];
    /* 0x11FF */ u8 amax48b;
    /* 0x1200 */ u8 col48c[3];
    /* 0x1203 */ u8 amax48c;
    /* 0x1204 */ s32 light_lv;
    /* 0x1208 */ s32 light_slot;
    /* 0x120C */ s32 light_flags;
    /* 0x1210 */ u8 lcol[3];
    /* 0x1213 */ u8 pad1213;
    /* 0x1214 */ Vec light_pos;
} FxSprayA; /* size 0x1220 */

typedef struct FxSprayScratchA {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 alpha1[128];
    /* 0x880 */ u8 alpha2[128];
    /* 0x900 */ Vec pts48[48];
    /* 0xB40 */ f32 size48[48];
    /* 0xC00 */ u8 alpha48a[48];
    /* 0xC30 */ u8 alpha48b[48];
    /* 0xC60 */ f32 k;
} FxSprayScratchA;

typedef struct FxSprayB {
    /* 0x000 */ GameTexBuf* tex[3];  /* sprite, strip, ring */
    /* 0x00C */ u8 pad0c[8];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;
    /* 0x028 */ s32 pad28;
    /* 0x02C */ s32 prog10[10];      /* progress of the ten sprite groups */
    /* 0x054 */ s32 lap10[10];
    /* 0x07C */ s32 rate10;
    /* 0x080 */ s32 spin_a;
    /* 0x084 */ s32 spin_b;
    /* 0x088 */ u8 col10[3];
    /* 0x08B */ u8 amax10a;
    /* 0x08C */ u8 col10b[3];
    /* 0x08F */ u8 amax10b;
    /* 0x090 */ f32 cen_amp;
    /* 0x094 */ f32 base_r;
    /* 0x098 */ f32 off_amp_scale;
    /* 0x09C */ f32 size_grow;
    /* 0x0A0 */ f32 size_base;
    /* 0x0A4 */ s32 prog6[6];
    /* 0x0BC */ s32 lap6[6];
    /* 0x0D4 */ s32 rate6;
    /* 0x0D8 */ f32 radius;
    /* 0x0DC */ f32 half_width;
    /* 0x0E0 */ u8 col6a[3];
    /* 0x0E3 */ u8 col6b[3];
    /* 0x0E6 */ u8 amax6;
    /* 0x0E7 */ u8 pad0e7;
    /* 0x0E8 */ s32 prog96[96];
    /* 0x268 */ s32 lap96[96];
    /* 0x3E8 */ s32 rate96;
    /* 0x3EC */ f32 radius_grow;
    /* 0x3F0 */ f32 wd;
    /* 0x3F4 */ u8 ca[3];
    /* 0x3F7 */ u8 cb[3];
    /* 0x3FA */ u8 amax;
    /* 0x3FB */ u8 pad3fb;
    /* 0x3FC */ s32 light_lv;
    /* 0x400 */ s32 light_slot;
    /* 0x404 */ s32 light_flags;
    /* 0x408 */ u8 lcol[3];
    /* 0x40B */ u8 pad40b;
    /* 0x40C */ Vec light_pos;
} FxSprayB; /* size 0x418 */

typedef struct FxSprayScratchB {
    /* 0x000 */ Vec pts[10][10];
    /* 0x4B0 */ f32 size[10][10];
    /* 0x640 */ u8 alpha1[10];
    /* 0x64A */ u8 alpha2[10];
    /* 0x654 */ Vec ring[6][3][13];
    /* 0x114C */ u8 pad114c[0x1164 - 0x114C];
    /* 0x1164 */ u8 ralpha[6];
    /* 0x116A */ u8 pad116a[2];
    /* 0x116C */ s32 seed1[6];
    /* 0x1184 */ s32 seed2[6];
    /* 0x119C */ Vec sw[96][2];
    /* 0x1A9C */ f32 swsize[96];
    /* 0x1C1C */ u8 swalpha[96];
} FxSprayScratchB;

#endif /* EFFECT_LIB_FXSPRAY_H */
