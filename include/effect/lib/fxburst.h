/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "burst" effects of the b091 family (b091, b093, b110, b147; src/effect/lib/burst): three parts that run side by
 * side. Part P (FxBurstP, at +0x30C of the controller) flies 192 glow motes from up to four start points to the
 * target in as many lines. Part Q (FxBurstQ, at +0x21C4) is the b004 family's part B again at other sizes (expanding
 * rings, 192 spark pairs and a group of 32 progress counters that nothing draws). Part R is the 256 + 256 mote
 * cloud of fxtwin_clouds.h (at +0x29BC). Each part keeps a stage counter (0xFFFF starts the fade-out, 0x10000 means
 * over), a frame counter and a light that fades in and out.
 */
#ifndef EFFECT_LIB_FXBURST_H
#define EFFECT_LIB_FXBURST_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxBurstP {
    /* 0x000 */ GameTexBuf* tex[3];  /* big glow, small glow, spare */
    /* 0x00C */ Vec path[4];         /* start points of the lines (the attachment point of the first target) */
    /* 0x03C */ Vec dirv;
    /* 0x048 */ Vec center;
    /* 0x054 */ s32 npts;            /* number of lines in use */
    /* 0x058 */ s32 flags;
    /* 0x05C */ s32 frame;
    /* 0x060 */ s32 stage;           /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x064 */ f32 lift;
    /* 0x068 */ Vec start[3][192];
    /* 0x1B68 */ s32 prog[192];
    /* 0x1E68 */ s32 rate;
    /* 0x1E6C */ s32 rate_sin;
    /* 0x1E70 */ f32 wobble_grow;
    /* 0x1E74 */ f32 wobble_radius;
    /* 0x1E78 */ f32 size_grow;
    /* 0x1E7C */ f32 size_base;
    /* 0x1E80 */ f32 size_wobble;
    /* 0x1E84 */ s16 atlas[6];       /* width, height, first cell u, v, cell width, height (texels) */
    /* 0x1E90 */ u8 col[3];
    /* 0x1E93 */ u8 amax1;
    /* 0x1E94 */ u8 cb[3];
    /* 0x1E97 */ u8 amax2;
    /* 0x1E98 */ f32 k1E98;
    /* 0x1E9C */ s32 light_lv;
    /* 0x1EA0 */ s32 light_slot;
    /* 0x1EA4 */ s32 light_flags;
    /* 0x1EA8 */ u8 lcol[3];
    /* 0x1EAB */ u8 pad1eab;
    /* 0x1EAC */ Vec light_pos;
} FxBurstP; /* size 0x1EB8 */

typedef struct FxBurstPScratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec pts[3][192];
    /* 0x1B18 */ f32 size[192];
    /* 0x1E18 */ u8 alpha1[192];
    /* 0x1ED8 */ u8 alpha2[192];
} FxBurstPScratch;

typedef struct FxBurstQ {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 pad0c[8];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;
    /* 0x028 */ s32 pad28;
    /* 0x02C */ s32 prog32[32];      /* progress of 32 sprite groups that nothing draws */
    /* 0x0AC */ s32 lap32[32];
    /* 0x12C */ s32 rate32;
    /* 0x130 */ s32 spin_a;
    /* 0x134 */ s32 spin_b;
    /* 0x138 */ u8 col32[3];
    /* 0x13B */ u8 amax32a;
    /* 0x13C */ u8 col32b[3];
    /* 0x13F */ u8 amax32b;
    /* 0x140 */ f32 k140;
    /* 0x144 */ f32 k144;
    /* 0x148 */ f32 k148;
    /* 0x14C */ f32 k14C;
    /* 0x150 */ f32 k150;
    /* 0x154 */ s32 prog12[12];
    /* 0x184 */ s32 lap12[12];
    /* 0x1B4 */ s32 rate12;
    /* 0x1B8 */ f32 rings12_radius;
    /* 0x1BC */ f32 rings12_half_width;
    /* 0x1C0 */ u8 col12a[3];
    /* 0x1C3 */ u8 col12b[3];
    /* 0x1C6 */ u8 amax12;
    /* 0x1C7 */ u8 pad1c7;
    /* 0x1C8 */ s32 prog192[192];
    /* 0x4C8 */ s32 lap192[192];
    /* 0x7C8 */ s32 rate192;
    /* 0x7CC */ f32 pairs192_radius;
    /* 0x7D0 */ f32 wd;
    /* 0x7D4 */ u8 ca[3];
    /* 0x7D7 */ u8 cb[3];
    /* 0x7DA */ u8 amax;
    /* 0x7DB */ u8 pad7db;
    /* 0x7DC */ s32 light_lv;
    /* 0x7E0 */ s32 light_slot;
    /* 0x7E4 */ s32 light_flags;
    /* 0x7E8 */ u8 lcol[3];
    /* 0x7EB */ u8 pad7eb;
    /* 0x7EC */ Vec light_pos;
} FxBurstQ; /* size 0x7F8 */

typedef struct FxBurstQScratch {
    /* 0x0000 */ u8 pad0[0xC40];
    /* 0x0C40 */ Vec ring[12][3][17];
    /* 0x28F0 */ u8 pad28f0[0x2920 - 0x28F0];
    /* 0x2920 */ u8 ralpha[12];
    /* 0x292C */ s32 seed1[12];
    /* 0x295C */ s32 seed2[12];
    /* 0x298C */ Vec pairs[192][2];
    /* 0x3B8C */ f32 psize[192];
    /* 0x3E8C */ u8 palpha[192];
} FxBurstQScratch;

/*
 * Part P of b110 (FxBurstP2, at +0x30C; part Q follows at +0x1954): part P of the b091 family cut to 128 motes on two
 * fixed lines, plus 64 small spray motes (two lines as well, two kinds: kind 1 is set when a mote restarts after stage
 * 2) that rise and fall on a sine round their start point, with their own rate, sizes, colours and light.
 */
typedef struct FxBurstP2 {
    /* 0x000 */ GameTexBuf* tex[3];  /* big glow, small glow, spray glow */
    /* 0x00C */ Vec path[3];         /* start points of the two lines (the third is not used) */
    /* 0x030 */ Vec dirv;
    /* 0x03C */ Vec center;
    /* 0x048 */ s32 flags;
    /* 0x04C */ s32 frame;
    /* 0x050 */ s32 stage;           /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x054 */ f32 lift;
    /* 0x058 */ Vec start[2][128];
    /* 0xC58 */ s32 prog[128];
    /* 0xE58 */ s32 rate;
    /* 0xE5C */ s32 rate_sin;
    /* 0xE60 */ f32 wobble_grow;
    /* 0xE64 */ f32 wobble_radius;
    /* 0xE68 */ f32 size_grow;
    /* 0xE6C */ f32 size_base;
    /* 0xE70 */ s16 atlas[6];        /* width, height, first cell u, v, cell width, height (texels) */
    /* 0xE7C */ u8 col[3];
    /* 0xE7F */ u8 amax1;
    /* 0xE80 */ u8 cb[3];
    /* 0xE83 */ u8 amax2;
    /* 0xE84 */ f32 kE84;
    /* 0xE88 */ Vec start64[2][64];
    /* 0x1488 */ s32 prog64[64];
    /* 0x1588 */ s32 rate64;
    /* 0x158C */ s16 kind[64];
    /* 0x160C */ f32 k160C;
    /* 0x1610 */ f32 k1610;
    /* 0x1614 */ f32 size_grow64a;
    /* 0x1618 */ f32 size_grow64b;
    /* 0x161C */ f32 size_base64;
    /* 0x1620 */ u8 col64a[3];
    /* 0x1623 */ u8 amax64;
    /* 0x1624 */ u8 col64b[3];
    /* 0x1627 */ u8 amax64b;
    /* 0x1628 */ u8 col64c[3];
    /* 0x162B */ u8 amax64c;
    /* 0x162C */ s32 light_lv;
    /* 0x1630 */ s32 light_slot;
    /* 0x1634 */ s32 light_flags;
    /* 0x1638 */ u8 lcol[3];
    /* 0x163B */ u8 pad163b;
    /* 0x163C */ Vec light_pos;
} FxBurstP2; /* size 0x1648 */

typedef struct FxBurstP2Scratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec pts[2][128];
    /* 0x0C18 */ f32 size[128];
    /* 0x0E18 */ u8 alpha1[128];
    /* 0x0E98 */ u8 alpha2[128];
    /* 0x0F18 */ Vec pts64[2][64];
    /* 0x1518 */ f32 size64[64];
    /* 0x1618 */ u8 alpha64[64];
    /* 0x1658 */ f32 bob;            /* height of the spray motes' sine (15) */
    /* 0x165C */ u8 pad165c[0x1660 - 0x165C];
} FxBurstP2Scratch;

#endif /* EFFECT_LIB_FXBURST_H */
