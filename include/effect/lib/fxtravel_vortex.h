/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The travelling vortex of z121 (Hane-Hane's special attack) and z069 (Enchanting Mermaid's): the vortex family
 * of b078 (fxvortex.h) with the centre walking along the chain of target points instead of the line between two
 * end points. The work area sits at +0x30C of the controller (FxOrb64Ctl, nb = number of targets). It starts
 * with the textures and the vortex state as FxVortexWork does, then holds the targets' attachment points (copied
 * on the first frame), the current point on the chain and its two progress counters, and the parts (band, two
 * ring sets of orbs, cylinders, spark pairs) with their own counts. A second part (fx_ten_init's FxTenWork) is
 * started right behind it and never run.
 */
#ifndef EFFECT_LIB_FXTRAVEL_VORTEX_H
#define EFFECT_LIB_FXTRAVEL_VORTEX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* z121's work area (+0x30C; the start of fx_ten_init's work follows at +0x594). */
typedef struct FxVz121Work {
    /* 0x000 */ GameTexBuf* tex[6];   /* band, (unused), ring orbs, cylinders, spark pairs, (unused) */
    /* 0x018 */ u8 pad18[0x48 - 0x18];
    /* 0x048 */ Vec centre;
    /* 0x054 */ s32 phase;
    /* 0x058 */ s32 stage1;
    /* 0x05C */ s32 phase_rate;
    /* 0x060 */ f32 wobble;
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 stage;
    /* 0x06C */ s32 k6C;
    /* 0x070 */ s32 blend;
    /* 0x074 */ f32 k74;
    /* 0x078 */ Vec tgt[6];           /* attachment points of the second target mask (first frame) */
    /* 0x0C0 */ Vec cur;              /* point on the chain of targets */
    /* 0x0CC */ s32 reached;          /* targets reached by the trailing counter */
    /* 0x0D0 */ s32 prog_b;           /* trailing progress along the chain */
    /* 0x0D4 */ s32 prog;             /* progress from tgt[seg] to tgt[seg + 1] */
    /* 0x0D8 */ s32 moving;
    /* 0x0DC */ s32 seg;
    /* 0x0E0 */ s32 seg_rate;
    /* 0x0E4 */ Vec a;                /* the source point */
    /* 0x0F0 */ Vec b;
    /* 0x0FC */ f32 kFC;
    /* 0x100 */ s32 k100;
    /* 0x104 */ s32 k104;
    /* 0x108 */ s32 level;
    /* 0x10C */ s32 level_rate;
    /* 0x110 */ s32 twist;
    /* 0x114 */ s32 twist_rate;
    /* 0x118 */ s32 twist_max;
    /* 0x11C */ s32 drift_ang;
    /* 0x120 */ s32 drift_spin;
    /* 0x124 */ f32 drift_r;
    /* 0x128 */ s32 drift_prog;
    /* 0x12C */ s32 drift_rate;
    /* 0x130 */ s32 kC0;
    /* 0x134 */ s32 rC4;
    /* 0x138 */ f32 band_r0;
    /* 0x13C */ f32 band_r_grow;
    /* 0x140 */ s32 band[16];
    /* 0x180 */ s32 band_rate;
    /* 0x184 */ f32 rise;
    /* 0x188 */ s32 band_wrapped;
    /* 0x18C */ f32 sa;
    /* 0x190 */ f32 sd;
    /* 0x194 */ f32 sb;
    /* 0x198 */ f32 sc;
    /* 0x19C */ s16 tw;
    /* 0x19E */ s16 th;
    /* 0x1A0 */ s16 du;
    /* 0x1A2 */ s16 dv;
    /* 0x1A4 */ u8 band_c1[4];
    /* 0x1A8 */ u8 band_c2[4];
    /* 0x1AC */ s32 rings16[16];
    /* 0x1EC */ s32 rings16_rate;
    /* 0x1F0 */ s32 spin16;
    /* 0x1F4 */ f32 r16[3];
    /* 0x200 */ f32 s16k[3];
    /* 0x20C */ u8 col16[4];
    /* 0x210 */ s32 rings10[10];
    /* 0x238 */ s32 rings10_rate;
    /* 0x23C */ s32 spin10;
    /* 0x240 */ f32 radius_base10[3];
    /* 0x24C */ f32 s10k[3];
    /* 0x258 */ u8 col10[4];
    /* 0x25C */ s32 cyls[16];
    /* 0x29C */ s32 cyls_rate;
    /* 0x2A0 */ s32 k2A0;
    /* 0x2A4 */ s32 cyl_spin;
    /* 0x2A8 */ f32 cyl_r;
    /* 0x2AC */ f32 cyl_h;
    /* 0x2B0 */ u8 cyl_col[4];
    /* 0x2B4 */ s32 sparks[160];
    /* 0x534 */ s32 sparks_rate;
    /* 0x538 */ s32 spark_spin;
    /* 0x53C */ f32 radius_base;
    /* 0x540 */ f32 radius_swing;
    /* 0x544 */ f32 k544;
    /* 0x548 */ f32 size_base;
    /* 0x54C */ f32 size_swing;
    /* 0x550 */ f32 k550;
    /* 0x554 */ u8 spark_c1[4];
    /* 0x558 */ u8 spark_c2[4];
    /* 0x55C */ f32 k55C;
    /* 0x560 */ f32 k560;
    /* 0x564 */ u8 c564[4];
    /* 0x568 */ u8 c568[4];
    /* 0x56C */ s32 k56C;
    /* 0x570 */ s32 k570;
    /* 0x574 */ s32 k574;
    /* 0x578 */ s32 k578;
    /* 0x57C */ s32 k57C;
    /* 0x580 */ s32 k580;
    /* 0x584 */ u8 c584[4];
    /* 0x588 */ u8 pad588[0x594 - 0x588];
} FxVz121Work; /* size 0x594 */

/* The per-frame scratch of fx_vz121_update (one region per part; the callees' views reach 0x5A7C). */
typedef struct FxVz121Scratch {
    /* 0x0000 */ Vec dir;
    /* 0x000C */ f32 unit;
    /* 0x0010 */ u8 pad10[0x1C - 0x10];
    /* 0x001C */ Vec band[16][13][2];   /* fx_vz121_band_place: lower and upper edge of each ring */
    /* 0x139C */ u8 pad139c[0x14D4 - 0x139C];
    /* 0x14D4 */ Vec band2[16][13][2];  /* the same points, x and z wobbled (the screen-copy lookup) */
    /* 0x2854 */ u8 pad2854[0x298C - 0x2854];
    /* 0x298C */ u8 band_alpha[16][2];
    /* 0x29AC */ u8 pad29ac[0x29B0 - 0x29AC];
    /* 0x29B0 */ Vec r16pos[16][12];    /* fx_vz121_rings_place: 8 orbs per ring are used */
    /* 0x32B0 */ f32 r16size[16][12];
    /* 0x35B0 */ u8 r16alpha[16];
    /* 0x35C0 */ Vec r10pos[10][8];     /* fx_orbrings16_place_z069_r2 */
    /* 0x3980 */ f32 r10size[10][8];
    /* 0x3AC0 */ u8 r10alpha[10];
    /* 0x3ACA */ u8 pad3aca[0x3ACC - 0x3ACA];
    /* 0x3ACC */ Vec cyl[16][9][2];     /* fx_cyls16_place_r2 */
    /* 0x484C */ u8 cyl_alpha[16];
    /* 0x485C */ Vec pair1[160];        /* fx_pairs160_place_r3 */
    /* 0x4FDC */ f32 pair_size[160];
    /* 0x525C */ u8 pair_alpha[160];
    /* 0x52FC */ Vec pair2[160];
    /* 0x5A7C */ u8 pad5a7c[0x5ADC - 0x5A7C];
} FxVz121Scratch; /* size 0x5ADC */

/* z069's work area (+0x30C; the start of fx_ten_init's work follows at +0x528): z121's layout with the water
 * surface's settings at +0x130, the second ring set of 8 rings and 128 spark pairs. */
typedef struct FxVz069Work {
    /* 0x000 */ GameTexBuf* tex[6];   /* band, (unused), ring orbs, cylinders, spark pairs, water */
    /* 0x018 */ u8 pad18[0x48 - 0x18];
    /* 0x048 */ Vec centre;
    /* 0x054 */ s32 phase;
    /* 0x058 */ s32 stage1;
    /* 0x05C */ s32 phase_rate;
    /* 0x060 */ f32 wobble;
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 stage;
    /* 0x06C */ s32 k6C;
    /* 0x070 */ s32 blend;
    /* 0x074 */ f32 k74;
    /* 0x078 */ Vec tgt[6];
    /* 0x0C0 */ Vec cur;
    /* 0x0CC */ s32 reached;
    /* 0x0D0 */ s32 prog_b;
    /* 0x0D4 */ s32 prog;
    /* 0x0D8 */ s32 moving;
    /* 0x0DC */ s32 seg;
    /* 0x0E0 */ s32 seg_rate;
    /* 0x0E4 */ Vec a;
    /* 0x0F0 */ Vec b;
    /* 0x0FC */ f32 kFC;
    /* 0x100 */ s32 k100;
    /* 0x104 */ s32 k104;
    /* 0x108 */ s32 level;
    /* 0x10C */ s32 level_rate;
    /* 0x110 */ s32 twist;
    /* 0x114 */ s32 twist_rate;
    /* 0x118 */ s32 twist_max;
    /* 0x11C */ s32 drift_ang;
    /* 0x120 */ s32 drift_spin;
    /* 0x124 */ f32 drift_r;
    /* 0x128 */ s32 drift_prog;
    /* 0x12C */ s32 drift_rate;
    /* 0x130 */ s32 wseed_x;          /* water: wave seed step per point */
    /* 0x134 */ s32 wseed_z;          /* water: wave seed step per row */
    /* 0x138 */ u8 wcol[4];           /* surface colour; [3] the alpha base */
    /* 0x13C */ u8 wamp;              /* surface alpha swing */
    /* 0x13D */ u8 wcol2[3];          /* screen-copy layer colour */
    /* 0x140 */ u8 walpha2;           /* its alpha base */
    /* 0x141 */ u8 wamp2;             /* its alpha swing */
    /* 0x142 */ u8 pad142[2];
    /* 0x144 */ f32 k144;
    /* 0x148 */ s32 wfade;            /* fades the water in (0..0x4000) */
    /* 0x14C */ s32 kC0;
    /* 0x150 */ s32 rC4;
    /* 0x154 */ f32 band_r0;
    /* 0x158 */ f32 band_r_grow;
    /* 0x15C */ s32 band[16];
    /* 0x19C */ s32 band_rate;
    /* 0x1A0 */ f32 rise;
    /* 0x1A4 */ s32 band_wrapped;
    /* 0x1A8 */ f32 sa;
    /* 0x1AC */ f32 sd;
    /* 0x1B0 */ f32 sb;
    /* 0x1B4 */ f32 sc;
    /* 0x1B8 */ s16 tw;
    /* 0x1BA */ s16 th;
    /* 0x1BC */ s16 du;
    /* 0x1BE */ s16 dv;
    /* 0x1C0 */ u8 band_c1[4];
    /* 0x1C4 */ u8 band_c2[4];
    /* 0x1C8 */ s32 rings16[16];
    /* 0x208 */ s32 rings16_rate;
    /* 0x20C */ s32 spin16;
    /* 0x210 */ f32 r16[3];
    /* 0x21C */ f32 s16k[3];
    /* 0x228 */ u8 col16[4];
    /* 0x22C */ s32 rings8[8];
    /* 0x24C */ s32 rings8_rate;
    /* 0x250 */ s32 spin8;
    /* 0x254 */ f32 r8[3];
    /* 0x260 */ f32 s8k[3];
    /* 0x26C */ u8 col8[4];
    /* 0x270 */ s32 cyls[16];
    /* 0x2B0 */ s32 cyls_rate;
    /* 0x2B4 */ s32 k2B4;
    /* 0x2B8 */ s32 cyl_spin;
    /* 0x2BC */ f32 cyl_r;
    /* 0x2C0 */ f32 cyl_h;
    /* 0x2C4 */ u8 cyl_col[4];
    /* 0x2C8 */ s32 sparks[128];
    /* 0x4C8 */ s32 sparks_rate;
    /* 0x4CC */ s32 spark_spin;
    /* 0x4D0 */ f32 radius_base;
    /* 0x4D4 */ f32 radius_swing;
    /* 0x4D8 */ f32 k4D8;
    /* 0x4DC */ f32 size_base;
    /* 0x4E0 */ f32 size_swing;
    /* 0x4E4 */ f32 k4E4;
    /* 0x4E8 */ u8 spark_c1[4];
    /* 0x4EC */ u8 spark_c2[4];
    /* 0x4F0 */ f32 k4F0;
    /* 0x4F4 */ f32 k4F4;
    /* 0x4F8 */ u8 c4F8[4];
    /* 0x4FC */ u8 c4FC[4];
    /* 0x500 */ s32 k500;
    /* 0x504 */ s32 k504;
    /* 0x508 */ s32 k508;
    /* 0x50C */ s32 k50C;
    /* 0x510 */ s32 k510;
    /* 0x514 */ s32 k514;
    /* 0x518 */ u8 c518[4];
    /* 0x51C */ u8 pad51c[0x528 - 0x51C];
} FxVz069Work; /* size 0x528 */

/* The per-frame scratch of fx_vz069_update (the callees' views reach 0x7338). */
typedef struct FxVz069Scratch {
    /* 0x0000 */ Vec dir;
    /* 0x000C */ f32 unit;
    /* 0x0010 */ u8 pad10[0x1C - 0x10];
    /* 0x001C */ Vec grid[17][17];      /* fx_vz069_water_place: the surface, rows of 17 points */
    /* 0x0DA8 */ Vec grid2[17][17];     /* the screen-copy layer */
    /* 0x1B34 */ u8 galpha[17][17];
    /* 0x1C55 */ u8 galpha2[17][17];
    /* 0x1D76 */ u8 lv[4];              /* wcol[3], wamp, walpha2, wamp2 times the fade (fx_vz069_update) */
    /* 0x1D7A */ u8 pad1d7a[0x1D7C - 0x1D7A];
    /* 0x1D7C */ Vec band[16][13][2];
    /* 0x30FC */ u8 pad30fc[0x3234 - 0x30FC];
    /* 0x3234 */ Vec band2[16][13][2];
    /* 0x45B4 */ u8 pad45b4[0x46EC - 0x45B4];
    /* 0x46EC */ u8 band_alpha[16][2];
    /* 0x470C */ u8 pad470c[0x4710 - 0x470C];
    /* 0x4710 */ Vec r16pos[16][12];
    /* 0x5010 */ f32 r16size[16][12];
    /* 0x5310 */ u8 r16alpha[16];
    /* 0x5320 */ Vec r8pos[8][8];       /* fx_orbrings16_place_z069 */
    /* 0x5620 */ f32 r8size[8][8];
    /* 0x5720 */ u8 r8alpha[8];
    /* 0x5728 */ Vec cyl[16][9][2];     /* fx_cyls16_place_r1 */
    /* 0x64A8 */ u8 cyl_alpha[16];
    /* 0x64B8 */ Vec pair1[128];        /* fx_pairs160_place_r2 */
    /* 0x6AB8 */ f32 pair_size[128];
    /* 0x6CB8 */ u8 pair_alpha[128];
    /* 0x6D38 */ Vec pair2[128];
    /* 0x7338 */ u8 pad7338[0x739C - 0x7338];
} FxVz069Scratch; /* size 0x739C */

#endif
