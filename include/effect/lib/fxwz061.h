/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The wave effect of z061: FxWaveWork (fxwave.h) with a per-target block inserted at +0x2C (the target count, the
 * targets' points, one beam matrix per target and the target of each ring), so every later field sits 0x1AC
 * bytes further on; the scratch has the source, the beam directions and lengths in front, so the b018 scratch
 * follows 0x44 bytes later. Field names follow FxWaveWork (names with offsets in them keep b018's numbers).
 */
#ifndef EFFECT_LIB_FXWZ061_H
#define EFFECT_LIB_FXWZ061_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxwave.h>

/* Size of the update's scratch (the original frame's scratch area). */
#define FX_WZ061_SCRATCH 0x5E10

typedef struct FxWaveWork_z061 {
    /* 0x000 */ GameTexBuf* tex_a;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex_c;
    /* 0x00C */ u8 padc[4];
    /* 0x010 */ s32 age;
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;       /* 0: the first disc, 1.. the later parts, 4: helices, 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;       /* < 0: the phase follows the frame counter of the host */
    /* 0x02C */ s32 ntarg;        /* number of targets (written by fx_collect_targets_n_z061) */
    /* 0x030 */ Vec pts30[6];     /* attachment point of each target */
    /* 0x078 */ Mtx mtx[6];       /* the beam of each target (source to target point) */
    /* 0x198 */ s32 tgt16[16];    /* the target of each ring */
    /* 0x1D8 */ f32 size;        /* factor of the later parts' sizes */
    /* 0x1DC */ s32 fade;        /* closing fade, 0x4000 per step, done at 0x8000 */
    /* 0x1E0 */ s32 mode;        /* shape of the rings (fx_wave_rings16_pts): 0..3 */
    /* 0x1E4 */ s32 active[16];   /* 1 = source e is live (fx_wave_fields) */
    /* 0x224 */ u8 pad78[0x3A4 - 0x224];
    /* 0x3A4 */ s32 life16[16];   /* > 0: ring e is drawn by fx_wave_fields_draw */
    /* 0x3E4 */ s32 rate_life;   /* progress per frame of the rings' life16 */
    /* 0x3E8 */ s32 step;        /* progress step between the points of a ring */
    /* 0x3EC */ f32 k240;
    /* 0x3F0 */ f32 line_w;      /* half width of the lines of fx_wave_rings16_draw */
    /* 0x3F4 */ f32 line_k;      /* factor of the outer band */
    /* 0x3F8 */ f32 rr;          /* radius factor of the offset of each point */
    /* 0x3FC */ f32 amp_r;       /* radius factor of the ring */
    /* 0x400 */ s16 h254;
    /* 0x402 */ s16 h256;
    /* 0x404 */ s16 h258;
    /* 0x406 */ s16 h25a;
    /* 0x408 */ s16 h25c;
    /* 0x40A */ s16 h25e;
    /* 0x40C */ GXColor col0;    /* colour of the first end of the band, a = alpha */
    /* 0x410 */ GXColor col1;
    /* 0x414 */ Vec v268[16];     /* copied from the scratch records by fx_wave_rings16 */
    /* 0x4D4 */ f32 ra16[16];
    /* 0x514 */ f32 rb16[16];
    /* 0x554 */ f32 k0;
    /* 0x558 */ f32 k1;
    /* 0x55C */ f32 k2;
    /* 0x560 */ f32 k3;
    /* 0x564 */ u8 c2r;         /* colour 2 (alpha al0), colour 3 (alpha al1) of the disc draw */
    /* 0x565 */ u8 c2g;
    /* 0x566 */ u8 c2b;
    /* 0x567 */ u8 al0;
    /* 0x568 */ u8 pad3bc;
    /* 0x569 */ u8 c3r;
    /* 0x56A */ u8 c3g;
    /* 0x56B */ u8 c3b;
    /* 0x56C */ u8 al1;
    /* 0x56D */ u8 pad3c1[3];
    /* 0x570 */ s32 ph;          /* angle offset on odd frames */
    /* 0x574 */ f32 phamp;       /* radius factor on odd frames */
    /* 0x578 */ s32 prog16[16];  /* progress of each of the 16 rings */
    /* 0x5B8 */ s32 rate_prog;   /* progress per frame of prog16 */
    /* 0x5BC */ f32 kx;
    /* 0x5C0 */ f32 ky;
    /* 0x5C4 */ Vec pos418[16];   /* positions copied from the live scratch records */
    /* 0x684 */ s32 valid[16];
    /* 0x6C4 */ u8 cola_r[16];   /* per-ring colours of the shape draw: A inner, B outer */
    /* 0x6D4 */ u8 cola_g[16];
    /* 0x6E4 */ u8 cola_b[16];
    /* 0x6F4 */ u8 colb_r[16];
    /* 0x704 */ u8 colb_g[16];
    /* 0x714 */ u8 colb_b[16];
    /* 0x724 */ u8 al578[16];
    /* 0x734 */ s32 phase588;     /* angle offset used on odd frames */
    /* 0x738 */ s32 prog58c[16];
    /* 0x778 */ s32 rate_val;    /* progress per frame of prog58c */
    /* 0x77C */ Vec pos5d0[16];   /* positions copied from the live scratch records (fx_wave_helices) */
    /* 0x83C */ s32 n16[16];      /* progress of each helix */
    /* 0x87C */ s32 rate_n16;    /* progress per frame of n16 */
    /* 0x880 */ s16 mark[16];
    /* 0x8A0 */ s32 spin16;
    /* 0x8A4 */ f32 ab0;         /* base values of amp16 / wa16 / wb16 */
    /* 0x8A8 */ f32 ab1;
    /* 0x8AC */ f32 ab2;
    /* 0x8B0 */ f32 amp16[16];
    /* 0x8F0 */ f32 wa16[16];     /* strip widths of the helix draw: at the centre, at the point */
    /* 0x930 */ f32 wb16[16];
    /* 0x970 */ s16 h7c4[6];
    /* 0x97C */ u8 hela_r[16];    /* helix colours: A (with the helix alpha), B (alpha 0) */
    /* 0x98C */ u8 hela_g[16];
    /* 0x99C */ u8 hela_b[16];
    /* 0x9AC */ u8 helb_r[16];
    /* 0x9BC */ u8 helb_g[16];
    /* 0x9CC */ u8 helb_b[16];
    /* 0x9DC */ u8 pad830;
    /* 0x9DD */ u8 alpha31;
    /* 0x9DE */ u8 pad832[2];
    /* 0x9E0 */ Vec center2;      /* copy of center, made by fx_wave_table */
    /* 0x9EC */ f32 radius0;
    /* 0x9F0 */ f32 radius1;
    /* 0x9F4 */ f32 rbase0;      /* full size of radius0 / radius1, scaled by the progress */
    /* 0x9F8 */ f32 rbase1;
    /* 0x9FC */ u8 d0r;           /* colours of the table draw: centre (with alpha), rim (with alpha) */
    /* 0x9FD */ u8 d0g;
    /* 0x9FE */ u8 d0b;
    /* 0x9FF */ u8 d0a;
    /* 0xA00 */ u8 d0a_max;
    /* 0xA01 */ u8 d1r;
    /* 0xA02 */ u8 d1g;
    /* 0xA03 */ u8 d1b;
    /* 0xA04 */ u8 d1a;
    /* 0xA05 */ u8 d1a_max;
    /* 0xA06 */ u8 pad85a[2];
    /* 0xA08 */ s32 phase;        /* angle offset used on odd frames */
    /* 0xA0C */ f32 amp;          /* radius factor used on odd frames */
    /* 0xA10 */ s32 prog_a;      /* progress of the first disc */
    /* 0xA14 */ s32 rate_a;
    /* 0xA18 */ s32 n;            /* ring progress, clamped at 0 (fx_wave_ring) */
    /* 0xA1C */ s32 rate_n;
    /* 0xA20 */ s16 done_n;      /* a halfword (sth in the init and the update; fxwave.h says s32) */
    /* 0xA22 */ u8 padA22[2];
    /* 0xA24 */ s32 spin;
    /* 0xA28 */ f32 amp2_base;
    /* 0xA2C */ f32 swa0;        /* full strip widths of the ring draw */
    /* 0xA30 */ f32 swb0;
    /* 0xA34 */ f32 amp2;
    /* 0xA38 */ f32 swa;         /* strip widths of the ring draw */
    /* 0xA3C */ f32 swb;
    /* 0xA40 */ s16 h894[6];
    /* 0xA4C */ u8 sar;          /* strip colours of the ring draw: A (with the ring's flag as alpha), B (alpha 0) */
    /* 0xA4D */ u8 sag;
    /* 0xA4E */ u8 sab;
    /* 0xA4F */ u8 sbr;
    /* 0xA50 */ u8 sbg;
    /* 0xA51 */ u8 sbb;
    /* 0xA52 */ u8 flag;
    /* 0xA53 */ u8 flag_max;
    /* 0xA54 */ f32 ka;           /* cross-section radius factors (see fx_wave_shape) */
    /* 0xA58 */ f32 kb;
    /* 0xA5C */ u8 ca_r;          /* colours of the shape draw: A (with the shape alpha), B (alpha 0) */
    /* 0xA5D */ u8 ca_g;
    /* 0xA5E */ u8 ca_b;
    /* 0xA5F */ u8 cb_r;
    /* 0xA60 */ u8 cb_g;
    /* 0xA61 */ u8 cb_b;
    /* 0xA62 */ u8 alpha;
    /* 0xA64 */ s32 phase2;       /* angle offset used on odd frames */
    /* 0xA68 */ s32 t;            /* progress, 0..0x4000 */
    /* 0xA6C */ s32 rate_t;
    /* 0xA70 */ s32 light_lv;     /* light level, 0x4000 = full */
    /* 0xA74 */ s32 light_slot;
    /* 0xA78 */ s32 light_flags;
    /* 0xA7C */ u8 lr;
    /* 0xA7D */ u8 lg;
    /* 0xA7E */ u8 lb;
    /* 0xA7F */ u8 pad8d3;
    /* 0xA80 */ Vec light_pos;
} FxWaveWork_z061;

/* The update's scratch: the source, per target the beam direction and length, then the b018 scratch at +0x44. */
typedef struct FxWaveScratch_z061 {
    union {
        struct {
            /* 0x00 */ Vec src;
            /* 0x0C */ Vec dir[6];
            /* 0x54 */ f32 mag[6];
        } hdr;
        struct {
            /* 0x00 */ u8 pad0[0x44];
            /* 0x44 */ FxWaveScratch w;
        } b;
        u8 all[FX_WZ061_SCRATCH];
    } u;
} FxWaveScratch_z061;

/* The callees of fx_wave_update_z061 (defined later in z061.c, each with its own view of the work area). */
struct FxWaveWork_z061pts;
struct FxWaveScratch_z061pts;
struct FxWaveWork_fxwaverings16r1;
struct FxWaveScratch_fxwaverings16r1;
struct FxWaveWork_fxwavefieldsr1;
struct FxWaveScratch_fxwavefieldsr1;
struct FxWaveWork_fxwavehelicesr1;
struct FxWaveScratch_fxwavehelicesr1;
struct FxWaveTblWork;
struct FxWaveTblScratch;
struct FxWaveWork_z061ring;
struct FxWaveScratch_z061ring;
struct FxHalo33Work_fxhalo33placer4;
struct FxHalo33Scratch_fxhalo33placer4;
struct FxWaveWork_z061rd;
struct FxWaveScratch_z061rd;
struct FxWaveWork_fxwavediscsdrawz061;
struct FxWaveScratch_fxwavediscsdrawz061;
struct FxWaveWork_fxwavefieldsdrawz061;
struct FxWaveScratch_fxwavefieldsdrawz061;
struct FxWaveWork_fxwavehelicesdrawz061;
struct FxWaveScratch_fxwavehelicesdrawz061;
struct FxWaveWork_fxwavetabledrawr1;
struct FxWaveScratch_fxwavetabledrawr1;
struct FxWaveWork_fxwaveringdrawr1;
struct FxWaveScratch_fxwaveringdrawr1;
struct FxHalo33DrawWork_fxhalo33drawr5;
struct FxHalo33Scratch_fxhalo33drawr5;

static void fx_wave_rings16_pts_z061(void* unused, struct FxWaveWork_z061pts* w, struct FxWaveScratch_z061pts* s);
static void fx_wave_rings16_r1(void* unused, struct FxWaveWork_fxwaverings16r1* w, struct FxWaveScratch_fxwaverings16r1* s);
static void fx_wave_fields_r1(void* unused, struct FxWaveWork_fxwavefieldsr1* w, struct FxWaveScratch_fxwavefieldsr1* s);
static void fx_wave_helices_r1(void* unused, struct FxWaveWork_fxwavehelicesr1* w, struct FxWaveScratch_fxwavehelicesr1* s);
static void fx_wave_table_v(s32 unused, struct FxWaveTblWork* w, struct FxWaveTblScratch* s);
static void fx_wave_ring_z061(FxWaveOuter* a, struct FxWaveWork_z061ring* w, struct FxWaveScratch_z061ring* s);
static void fx_halo33_place_r4(void* unused, struct FxHalo33Work_fxhalo33placer4* w, struct FxHalo33Scratch_fxhalo33placer4* s);
static void fx_wave_rings16_draw_z061(FxWaveHost* host, struct FxWaveWork_z061rd* w, struct FxWaveScratch_z061rd* s);
static void fx_wave_discs_draw_z061(FxWaveHost* host, struct FxWaveWork_fxwavediscsdrawz061* w, struct FxWaveScratch_fxwavediscsdrawz061* s);
static void fx_wave_fields_draw_z061(FxWaveHost* host, struct FxWaveWork_fxwavefieldsdrawz061* w, struct FxWaveScratch_fxwavefieldsdrawz061* s);
static void fx_wave_helices_draw_z061(FxWaveHost* host, struct FxWaveWork_fxwavehelicesdrawz061* w, struct FxWaveScratch_fxwavehelicesdrawz061* s);
static void fx_wave_table_draw_r1(FxWaveHost230* host, struct FxWaveWork_fxwavetabledrawr1* w, struct FxWaveScratch_fxwavetabledrawr1* s);
static void fx_wave_ring_draw_r1(FxWaveHost230* host, struct FxWaveWork_fxwaveringdrawr1* w, struct FxWaveScratch_fxwaveringdrawr1* s);
static void fx_halo33_draw_r5(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr5* w, struct FxHalo33Scratch_fxhalo33drawr5* s);
static s32 fx_wave_init_z061(FxWaveCtl* ctl, s32 unused, FxWaveWork_z061* w);
static void fx_wave_update_z061(FxWaveCtl* ctl, s32 unused, FxWaveWork_z061* w);

#endif /* EFFECT_LIB_FXWZ061_H */
