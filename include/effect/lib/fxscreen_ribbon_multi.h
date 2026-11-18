/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Effect z267 (src/effect/lib/screen_ribbon_multi): the screen-ribbon effect of b009/b079 (src/effect/lib/screen_ribbon) aimed at up to six
 * targets at once, with two ring groups at the two ends, a helix at the source, twelve model shells and 64 sparks
 * that start once per target. The work area sits at +0x30C of the controller (FxOrb64Ctl), the scratch on the step's
 * stack. Both are built at run time (not file images). Only the fields the bodies use are named.
 */
#ifndef EFFECT_LIB_FXSCREEN_RIBBON_MULTI_H
#define EFFECT_LIB_FXSCREEN_RIBBON_MULTI_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The controller (FxOrb64Ctl with the transform part of FxWaveCtl named). */
typedef struct FxZ267Ctl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6];   /* model slots of the first target mask */
    /* 0x01C */ s32 b[6];   /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;    /* attachment point of a[0] */
    /* 0x044 */ Vec p2;     /* the mean of the target points */
    /* 0x050 */ Vec dir;    /* p2 - src */
    /* 0x05C */ Vec dirs;   /* dir scaled by t / 65536 */
    /* 0x068 */ Vec src0;   /* first-frame copies */
    /* 0x074 */ Vec p20;
    /* 0x080 */ Vec dir0;
    /* 0x08C */ u8 pad8c[0x20C - 0x8C];
    /* 0x20C */ Vec pos;
    /* 0x218 */ Vec scale;
    /* 0x224 */ s32 rx;
    /* 0x228 */ s32 ry;
    /* 0x22C */ s32 rz;
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ Mtx full;
    /* 0x2C0 */ s32 t;
    /* 0x2C4 */ u32 flags;  /* 1: use base, 2: scale it, 4: turn it round z */
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} FxZ267Ctl; /* size 0x30C */

typedef struct FxZ267Work {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ f32 ribbon_k;       /* 4 times this is the ribbon pass's sort key (the depth of a when it is nearer) */
    /* 0x0018 */ Vec a;              /* the source end (follows the source until the effect closes) */
    /* 0x0024 */ Vec b;              /* the target end (the mean of the target points) */
    /* 0x0030 */ Vec dir;            /* b - a */
    /* 0x003C */ s32 cur;            /* the target whose sparks are being drawn */
    /* 0x0040 */ Vec bpos[6];        /* the target points */
    /* 0x0088 */ s32 n88;
    /* 0x008C */ s32 frame;
    /* 0x0090 */ s32 stage;          /* 1..3 while it runs, 0xFFFE/0xFFFF start the end, 0x10000 means over */
    /* 0x0094 */ Vec src;            /* the source point of this frame */
    /* 0x00A0 */ s32 nA0;
    /* 0x00A4 */ s32 nA4;
    /* 0x00A8 */ f32 fA8;
    /* 0x00AC */ f32 fAC;
    /* 0x00B0 */ s32 nB0;
    /* 0x00B4 */ s32 nB4;
    /* 0x00B8 */ Vec org[2];         /* origins of the two ring groups (a and b) */
    /* 0x00D0 */ f32 ka[2];          /* ring radii */
    /* 0x00D8 */ f32 ring2_scale;           /* the second ring of a group is this much larger */
    /* 0x00DC */ s32 odd_base;       /* odd frames: phase offset and radius factor */
    /* 0x00E0 */ f32 odd_mul;
    /* 0x00E4 */ s32 kb[2];          /* ring growth 0..0x4000 */
    /* 0x00EC */ s32 rate_k;
    /* 0x00F0 */ u8 ring_ca[4];
    /* 0x00F4 */ u8 ring_cb[4];
    /* 0x00F8 */ s32 hx_prog;        /* helix */
    /* 0x00FC */ s32 hx_rate;
    /* 0x0100 */ s16 hx_full;         /* set once the helix has grown in */
    /* 0x0102 */ u8 pad102[2];
    /* 0x0104 */ s32 hx_fade;
    /* 0x0108 */ s32 hx_spin;
    /* 0x010C */ f32 hx_len;
    /* 0x0110 */ f32 hx_k110;
    /* 0x0114 */ f32 hx_k114;
    /* 0x0118 */ f32 hx_r;
    /* 0x011C */ s16 hx_cell[6];
    /* 0x0128 */ u8 hx_ca[4];        /* the fourth byte is the largest alpha */
    /* 0x012C */ u8 hx_cb[4];
    /* 0x0130 */ s32 fade_c;         /* fade of the shell (fx_mb_place_r2) */
    /* 0x0134 */ s32 rate_c;
    /* 0x0138 */ f32 ta[16][33];     /* the shell's point tables */
    /* 0x0978 */ f32 tb[16][33];
    /* 0x11B8 */ f32 tc[16][33];
    /* 0x19F8 */ f32 td[16][33];
    /* 0x2238 */ s32 spin_m;
    /* 0x223C */ f32 shell_ra;
    /* 0x2240 */ f32 shell_rb;
    /* 0x2244 */ f32 radius_grow;
    /* 0x2248 */ s32 grow;           /* growth of the shell */
    /* 0x224C */ s32 rate_g;
    /* 0x2250 */ u8 shell_col[4];   /* the fourth byte is the largest alpha */
    /* 0x2254 */ u8 ramp[17];
    /* 0x2265 */ u8 pad2265[0x2268 - 0x2265];
    /* 0x2268 */ Mtx mtx12[12];      /* matrices of the twelve model shells */
    /* 0x24A8 */ Vec org12[12];      /* their origins */
    /* 0x2538 */ Vec outer[2][25];  /* rings of the model shells: radius 150 and 182 */
    /* 0x2790 */ s32 prog12[12];
    /* 0x27C0 */ s32 rate12;
    /* 0x27C4 */ u8 mcol[3][2];     /* colours of the model shells, two layers */
    /* 0x27CA */ u8 mamax[2];
    /* 0x27CC */ s32 spin1;          /* angular speeds of the two wobbles of the ribbon */
    /* 0x27D0 */ s32 spin2;
    /* 0x27D4 */ s32 fade;           /* fade of the ribbon, 0..0x4000 */
    /* 0x27D8 */ s32 rate_f;
    /* 0x27DC */ u8 col_a[3];        /* colour of the ribbon's first layer */
    /* 0x27DF */ u8 amax_a;
    /* 0x27E0 */ u8 col_b[3];        /* colour of the second layer */
    /* 0x27E3 */ u8 amax_b;
    /* 0x27E4 */ Mtx tmtx[6];        /* the controller's matrix at each target point */
    /* 0x2904 */ Vec pos64[64];      /* 64 sparks: origin, progress, laps */
    /* 0x2C04 */ s32 prog64[64];
    /* 0x2D04 */ s16 lap64[64];
    /* 0x2D84 */ f32 flicker;
    /* 0x2D88 */ s32 rate_a;
    /* 0x2D8C */ s32 rate_b;
    /* 0x2D90 */ s32 n2d90;
    /* 0x2D94 */ s32 spin;
    /* 0x2D98 */ f32 radius;
    /* 0x2D9C */ f32 size_base;
    /* 0x2DA0 */ f32 size_swing;
    /* 0x2DA4 */ f32 size_wobble;
    /* 0x2DA8 */ u8 col64[4];
    /* 0x2DAC */ f32 f2dac;
    /* 0x2DB0 */ f32 f2db0;
    /* 0x2DB4 */ s16 h2db4[4];
    /* 0x2DBC */ s32 light_mode;     /* 1: fading in, 2: fading out */
    /* 0x2DC0 */ s32 light_lv;
    /* 0x2DC4 */ s32 light_slot;
    /* 0x2DC8 */ s32 light_flags;
    /* 0x2DCC */ u8 lr;
    /* 0x2DCD */ u8 lg;
    /* 0x2DCE */ u8 lb;
    /* 0x2DCF */ u8 pad2dcf;
    /* 0x2DD0 */ Vec light_pos;
} FxZ267Work; /* size 0x2DDC */

/* Per-frame scratch of the step (on its stack). */
typedef struct FxZ267Scratch {
    /* 0x0000 */ f32 len;            /* length of the line a..b */
    /* 0x0004 */ f32 rad[2];         /* radius of the second ring of each group */
    /* 0x000C */ f32 x[2][2][17];   /* ring points (cos, sin) per group and ring */
    /* 0x011C */ f32 z[2][2][17];
    /* 0x022C */ Vec hx_org;         /* helix */
    /* 0x0238 */ Vec hx_pts[32];
    /* 0x03B8 */ s32 hx_live;
    /* 0x03BC */ u8 hx_alpha;
    /* 0x03BD */ u8 pad3bd[3];
    /* 0x03C0 */ f32 hx_ka;
    /* 0x03C4 */ f32 hx_kb;
    /* 0x03C8 */ u8 pad3c8[0x3DC - 0x3C8];
    /* 0x03DC */ Vec pts64[64];      /* sparks */
    /* 0x06DC */ f32 size64[64];
    /* 0x07DC */ u8 alpha64[64];
    /* 0x081C */ u8 alpha12[12][2]; /* model shells */
    /* 0x0834 */ Vec p0[3][33];      /* the ribbon (see fx_scr9_place) */
    /* 0x0CD8 */ Vec p1[3][33];
    /* 0x117C */ Vec p2[3][33];
    /* 0x1620 */ u8 alpha_a;
    /* 0x1621 */ u8 alpha_b;
#ifdef TARGET_PC
    /* 0x1622 */ u8 pad1622[0x2000 - 0x1622]; /* PC: room for the views of the other bodies */
#else
    /* 0x1622 */ u8 pad1622[0x1624 - 0x1622];
#endif
} FxZ267Scratch;

#endif /* EFFECT_LIB_FXSCREEN_RIBBON_MULTI_H */
