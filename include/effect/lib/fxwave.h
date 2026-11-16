/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "wave" effect family (src/effect/lib/wave, b018 and nine other modules): a ring of points that
 * the effect shapes with sine tables. FxWaveWork is the effect's work area, FxWaveScratch the per-frame
 * scratch; both are only partly known (the bodies in src/effect/lib/wave say what each field is).
 */
#ifndef EFFECT_LIB_FXWAVE_H
#define EFFECT_LIB_FXWAVE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxWaveWork {
    /* 0x000 */ GameTexBuf* tex_a;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex_c;
    /* 0x00C */ u8 padc[4];
    /* 0x010 */ s32 age;
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;       /* 0: the first disc, 1.. the later parts, 4: helices, 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;       /* < 0: the phase follows the frame counter of the host */
    /* 0x02C */ f32 size;        /* factor of the later parts' sizes */
    /* 0x030 */ s32 fade;        /* closing fade, 0x4000 per step, done at 0x8000 */
    /* 0x034 */ s32 mode;        /* shape of the rings (fx_wave_rings16_pts): 0..3 */
    /* 0x038 */ s32 active[16];   /* 1 = source e is live (fx_wave_fields) */
    /* 0x078 */ u8 pad78[0x1F8 - 0x78];
    /* 0x1F8 */ s32 life16[16];   /* > 0: ring e is drawn by fx_wave_fields_draw */
    /* 0x238 */ s32 rate_life;   /* progress per frame of the rings' life16 */
    /* 0x23C */ s32 step;        /* progress step between the points of a ring */
    /* 0x240 */ f32 k240;
    /* 0x244 */ f32 line_w;      /* half width of the lines of fx_wave_rings16_draw */
    /* 0x248 */ f32 line_k;      /* factor of the outer band */
    /* 0x24C */ f32 rr;          /* radius factor of the offset of each point */
    /* 0x250 */ f32 amp_r;       /* radius factor of the ring */
    /* 0x254 */ s16 h254;
    /* 0x256 */ s16 h256;
    /* 0x258 */ s16 h258;
    /* 0x25A */ s16 h25a;
    /* 0x25C */ s16 h25c;
    /* 0x25E */ s16 h25e;
    /* 0x260 */ GXColor col0;    /* colour of the first end of the band, a = alpha */
    /* 0x264 */ GXColor col1;
    /* 0x268 */ Vec disc_pos[16];     /* copied from the scratch records by fx_wave_rings16 */
    /* 0x328 */ f32 ra16[16];
    /* 0x368 */ f32 rb16[16];
    /* 0x3A8 */ f32 k0;
    /* 0x3AC */ f32 k1;
    /* 0x3B0 */ f32 k2;
    /* 0x3B4 */ f32 k3;
    /* 0x3B8 */ u8 c2r;         /* colour 2 (alpha al0), colour 3 (alpha al1) of the disc draw */
    /* 0x3B9 */ u8 c2g;
    /* 0x3BA */ u8 c2b;
    /* 0x3BB */ u8 al0;
    /* 0x3BC */ u8 pad3bc;
    /* 0x3BD */ u8 c3r;
    /* 0x3BE */ u8 c3g;
    /* 0x3BF */ u8 c3b;
    /* 0x3C0 */ u8 al1;
    /* 0x3C1 */ u8 pad3c1[3];
    /* 0x3C4 */ s32 ph;          /* angle offset on odd frames */
    /* 0x3C8 */ f32 phamp;       /* radius factor on odd frames */
    /* 0x3CC */ s32 prog16[16];  /* progress of each of the 16 rings */
    /* 0x40C */ s32 rate_prog;   /* progress per frame of prog16 */
    /* 0x410 */ f32 kx;
    /* 0x414 */ f32 ky;
    /* 0x418 */ Vec field_pos[16];   /* positions copied from the live scratch records */
    /* 0x4D8 */ s32 valid[16];
    /* 0x518 */ u8 cola_r[16];   /* per-ring colours of the shape draw: A inner, B outer */
    /* 0x528 */ u8 cola_g[16];
    /* 0x538 */ u8 cola_b[16];
    /* 0x548 */ u8 colb_r[16];
    /* 0x558 */ u8 colb_g[16];
    /* 0x568 */ u8 colb_b[16];
    /* 0x578 */ u8 field_alpha[16];
    /* 0x588 */ s32 field_phase;     /* angle offset used on odd frames */
    /* 0x58C */ s32 field_prog[16];
    /* 0x5CC */ s32 rate_val;    /* progress per frame of field_prog */
    /* 0x5D0 */ Vec helix_pos[16];   /* positions copied from the live scratch records (fx_wave_helices) */
    /* 0x690 */ s32 n16[16];      /* progress of each helix */
    /* 0x6D0 */ s32 rate_n16;    /* progress per frame of n16 */
    /* 0x6D4 */ s16 mark[16];
    /* 0x6F4 */ s32 spin16;
    /* 0x6F8 */ f32 ab0;         /* base values of amp16 / wa16 / wb16 */
    /* 0x6FC */ f32 ab1;
    /* 0x700 */ f32 ab2;
    /* 0x704 */ f32 amp16[16];
    /* 0x744 */ f32 wa16[16];     /* strip widths of the helix draw: at the centre, at the point */
    /* 0x784 */ f32 wb16[16];
    /* 0x7C4 */ s16 h7c4[6];
    /* 0x7D0 */ u8 hela_r[16];    /* helix colours: A (with the helix alpha), B (alpha 0) */
    /* 0x7E0 */ u8 hela_g[16];
    /* 0x7F0 */ u8 hela_b[16];
    /* 0x800 */ u8 helb_r[16];
    /* 0x810 */ u8 helb_g[16];
    /* 0x820 */ u8 helb_b[16];
    /* 0x830 */ u8 pad830;
    /* 0x831 */ u8 alpha31;
    /* 0x832 */ u8 pad832[2];
    /* 0x834 */ Vec center2;      /* copy of center, made by fx_wave_table */
    /* 0x840 */ f32 radius0;
    /* 0x844 */ f32 radius1;
    /* 0x848 */ f32 rbase0;      /* full size of radius0 / radius1, scaled by the progress */
    /* 0x84C */ f32 rbase1;
    /* 0x850 */ u8 d0r;           /* colours of the table draw: centre (with alpha), rim (with alpha) */
    /* 0x851 */ u8 d0g;
    /* 0x852 */ u8 d0b;
    /* 0x853 */ u8 d0a;
    /* 0x854 */ u8 d0a_max;
    /* 0x855 */ u8 d1r;
    /* 0x856 */ u8 d1g;
    /* 0x857 */ u8 d1b;
    /* 0x858 */ u8 d1a;
    /* 0x859 */ u8 d1a_max;
    /* 0x85A */ u8 pad85a[2];
    /* 0x85C */ s32 phase;        /* angle offset used on odd frames */
    /* 0x860 */ f32 amp;          /* radius factor used on odd frames */
    /* 0x864 */ s32 prog_a;      /* progress of the first disc */
    /* 0x868 */ s32 rate_a;
    /* 0x86C */ s32 n;            /* ring progress, clamped at 0 (fx_wave_ring) */
    /* 0x870 */ s32 rate_n;
    /* 0x874 */ s16 done_n;       /* a halfword (stored as one in the init and the update) */
    /* 0x876 */ u8 pad876[2];
    /* 0x878 */ s32 spin;
    /* 0x87C */ f32 amp2_base;
    /* 0x880 */ f32 swa0;        /* full strip widths of the ring draw */
    /* 0x884 */ f32 swb0;
    /* 0x888 */ f32 amp2;
    /* 0x88C */ f32 swa;         /* strip widths of the ring draw */
    /* 0x890 */ f32 swb;
    /* 0x894 */ s16 h894[6];
    /* 0x8A0 */ u8 sar;          /* strip colours of the ring draw: A (with the ring's flag as alpha), B (alpha 0) */
    /* 0x8A1 */ u8 sag;
    /* 0x8A2 */ u8 sab;
    /* 0x8A3 */ u8 sbr;
    /* 0x8A4 */ u8 sbg;
    /* 0x8A5 */ u8 sbb;
    /* 0x8A6 */ u8 flag;
    /* 0x8A7 */ u8 flag_max;
    /* 0x8A8 */ f32 ka;           /* cross-section radius factors (see fx_wave_shape) */
    /* 0x8AC */ f32 kb;
    /* 0x8B0 */ u8 ca_r;          /* colours of the shape draw: A (with the shape alpha), B (alpha 0) */
    /* 0x8B1 */ u8 ca_g;
    /* 0x8B2 */ u8 ca_b;
    /* 0x8B3 */ u8 cb_r;
    /* 0x8B4 */ u8 cb_g;
    /* 0x8B5 */ u8 cb_b;
    /* 0x8B6 */ u8 alpha;
    /* 0x8B8 */ s32 phase2;       /* angle offset used on odd frames */
    /* 0x8BC */ s32 t;            /* progress, 0..0x4000 */
    /* 0x8C0 */ s32 rate_t;
    /* 0x8C4 */ s32 light_lv;     /* light level, 0x4000 = full */
    /* 0x8C8 */ s32 light_slot;
    /* 0x8CC */ s32 light_flags;
    /* 0x8D0 */ u8 lr;
    /* 0x8D1 */ u8 lg;
    /* 0x8D2 */ u8 lb;
    /* 0x8D3 */ u8 pad8d3;
    /* 0x8D4 */ Vec light_pos;
} FxWaveWork;

/* The host work area as the wave draw functions see it: the camera's view matrix at +0x290. */
typedef struct FxWaveHost {
    u8 pad0[0x290];
    Mtx view;
} FxWaveHost;

/* Output of fx_line_quads: 16 vertices (four bands of four). */
typedef struct FxLineOut {
    Vec v[16];
} FxLineOut;

/* The host work area for the draws that look the view matrix up at +0x230. */
typedef struct FxWaveHost230 {
    u8 pad0[0x230];
    Mtx view;
} FxWaveHost230;

typedef struct FxWaveScratch {
    /* 0x0000 */ struct {
        Vec src;
        Vec dst;
        Vec dir;
        f32 k24;
        u8 pad28[0x34 - 0x28];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[16];
    /* 0x0CC0 */ u8 padcc0[0xCF4 - 0xCC0];
    /* 0x0CF4 */ f32 sin16[16][2][17];
    /* 0x1574 */ f32 cos16[16][2][17];
    /* 0x1DF4 */ u8 alpha16[16][2];
    /* 0x1E14 */ f32 shape_sin[16][2][33];
    /* 0x2E94 */ f32 shape_cos[16][2][33];
    /* 0x3F14 */ u8 shape_alpha16[16];
    /* 0x3F24 */ Vec helix[16][32];
    /* 0x5724 */ u8 pad5724[0x5764 - 0x5724];
    /* 0x5764 */ u8 helix_alpha[16];
    /* 0x5774 */ f32 sin_tab[2][17];
    /* 0x57FC */ f32 cos_tab[2][17];
    /* 0x5884 */ Vec origin[1]; /* one ring: the library body loops over N = 1 */
    /* 0x5890 */ Vec ring[1][64];
    /* 0x5B90 */ s32 live;
    /* 0x5B94 */ u8 flag;
    /* 0x5B95 */ u8 pad5b95[3];
    /* 0x5B98 */ Vec point0;
    /* 0x5BA4 */ f32 halo_sin[2][33]; /* [0] outer, [1] inner radius */
    /* 0x5CAC */ f32 halo_cos[2][33];
    /* 0x5DB4 */ u8 shape_alpha;
} FxWaveScratch;

/*
 * The effect's controller as the wave update (fx_wave_update) sees it: the host work area with the two end
 * points, the transform of the effect and the view matrices the draws use (+0x230 and +0x290). The users of this view
 * leave +0x2D0..+0x30C alone. The effect's own work area starts right after the controller, at +0x30C (`ctl + 1`, or
 * the member after `ctl` in a module's controller struct).
 */
typedef struct FxWaveCtl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ u8 pad4[0x38 - 0x4];
    /* 0x038 */ Vec src;
    /* 0x044 */ Vec p2;
    /* 0x050 */ Vec dir;
    /* 0x05C */ Vec dirs;
    /* 0x068 */ Vec mid0;
    /* 0x074 */ Vec dst;
    /* 0x080 */ Vec dir0;
    /* 0x08C */ Vec v8c;
    /* 0x098 */ u8 pad98[0x14C - 0x98];
    /* 0x14C */ Vec v14c;
    /* 0x158 */ u8 pad158[0x20C - 0x158];
    /* 0x20C */ Vec pos;
    /* 0x218 */ Vec scale;
    /* 0x224 */ s32 rx;
    /* 0x228 */ s32 ry;
    /* 0x22C */ s32 rz;
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ Mtx full;
    /* 0x2C0 */ s32 t;
    /* 0x2C4 */ u32 flags;      /* 1: use base, 2: scale it, 4: turn it round z */
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} FxWaveCtl; /* size 0x30C */

/* The outer work area as fx_wave_ring sees it: a position at +0x20C. */
typedef struct FxWaveOuter {
    u8 pad0[0x20C];
    Vec origin;
} FxWaveOuter;

#endif /* EFFECT_LIB_FXWAVE_H */
