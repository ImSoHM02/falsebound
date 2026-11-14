/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The wave work area of b137: FxWaveWork (fxwave.h) with twelve rings instead of sixteen and three halfwords after
 * col1, so the offsets differ from b018's (field names are FxWaveWork's; names with offsets in them keep b018's
 * numbers). The arc part (FxArcWork, fxarc.h) follows at +0x70C.
 */
#ifndef EFFECT_LIB_FXWB137_H
#define EFFECT_LIB_FXWB137_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxwave.h>

typedef struct FxWaveWork_b137 {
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
    /* 0x038 */ s32 active[12];   /* 1 = source e is live (fx_wave_fields) */
    /* 0x068 */ u8 pad68[288];
    /* 0x188 */ s32 life16[12];   /* > 0: ring e is drawn by fx_wave_fields_draw */
    /* 0x1B8 */ s32 rate_life;   /* progress per frame of the rings' life16 */
    /* 0x1BC */ s32 step;        /* progress step between the points of a ring */
    /* 0x1C0 */ f32 k240;
    /* 0x1C4 */ f32 line_w;      /* half width of the lines of fx_wave_rings16_draw */
    /* 0x1C8 */ f32 line_k;      /* factor of the outer band */
    /* 0x1CC */ f32 rr;          /* radius factor of the offset of each point */
    /* 0x1D0 */ f32 amp_r;       /* radius factor of the ring */
    /* 0x1D4 */ s16 h254;
    /* 0x1D6 */ s16 h256;
    /* 0x1D8 */ s16 h258;
    /* 0x1DA */ s16 h25a;
    /* 0x1DC */ s16 h25c;
    /* 0x1DE */ s16 h25e;
    /* 0x1E0 */ GXColor col0;    /* colour of the first end of the band, a = alpha */
    /* 0x1E4 */ GXColor col1;
    /* 0x1E8 */ s16 h1e8; /* b137: texture window of the arc part (fx_arc_draw_b137) */
    /* 0x1EA */ s16 h1ea;
    /* 0x1EC */ s16 h1ec;
    /* 0x1EE */ u8 pad1ee[2];
    /* 0x1F0 */ Vec v268[12];     /* copied from the scratch records by fx_wave_rings16 */
    /* 0x280 */ f32 ra16[12];
    /* 0x2B0 */ f32 rb16[12];
    /* 0x2E0 */ f32 k0;
    /* 0x2E4 */ f32 k1;
    /* 0x2E8 */ f32 k2;
    /* 0x2EC */ f32 k3;
    /* 0x2F0 */ u8 c2r;         /* colour 2 (alpha al0), colour 3 (alpha al1) of the disc draw */
    /* 0x2F1 */ u8 c2g;
    /* 0x2F2 */ u8 c2b;
    /* 0x2F3 */ u8 al0;
    /* 0x2F4 */ u8 pad3bc;
    /* 0x2F5 */ u8 c3r;
    /* 0x2F6 */ u8 c3g;
    /* 0x2F7 */ u8 c3b;
    /* 0x2F8 */ u8 al1;
    /* 0x2F9 */ u8 pad3c1[3];
    /* 0x2FC */ s32 ph;          /* angle offset on odd frames */
    /* 0x300 */ f32 phamp;       /* radius factor on odd frames */
    /* 0x304 */ s32 prog16[12];  /* progress of each of the 16 rings */
    /* 0x334 */ s32 rate_prog;   /* progress per frame of prog16 */
    /* 0x338 */ f32 kx;
    /* 0x33C */ f32 ky;
    /* 0x340 */ Vec pos418[12];   /* positions copied from the live scratch records */
    /* 0x3D0 */ s32 valid[12];
    /* 0x400 */ u8 cola_r[12];   /* per-ring colours of the shape draw: A inner, B outer */
    /* 0x40C */ u8 cola_g[12];
    /* 0x418 */ u8 cola_b[12];
    /* 0x424 */ u8 colb_r[12];
    /* 0x430 */ u8 colb_g[12];
    /* 0x43C */ u8 colb_b[12];
    /* 0x448 */ u8 al578[12];
    /* 0x454 */ s32 phase588;     /* angle offset used on odd frames */
    /* 0x458 */ s32 prog58c[12];
    /* 0x488 */ s32 rate_val;    /* progress per frame of prog58c */
    /* 0x48C */ Vec pos5d0[12];   /* positions copied from the live scratch records (fx_wave_helices) */
    /* 0x51C */ s32 n16[12];      /* progress of each helix */
    /* 0x54C */ s32 rate_n16;    /* progress per frame of n16 */
    /* 0x550 */ s16 mark[12];
    /* 0x568 */ s32 spin16;
    /* 0x56C */ f32 ab0;         /* base values of amp16 / wa16 / wb16 */
    /* 0x570 */ f32 ab1;
    /* 0x574 */ f32 ab2;
    /* 0x578 */ f32 amp16[12];
    /* 0x5A8 */ f32 wa16[12];     /* strip widths of the helix draw: at the centre, at the point */
    /* 0x5D8 */ f32 wb16[12];
    /* 0x608 */ s16 h7c4[6];
    /* 0x614 */ u8 hela_r[12];    /* helix colours: A (with the helix alpha), B (alpha 0) */
    /* 0x620 */ u8 hela_g[12];
    /* 0x62C */ u8 hela_b[12];
    /* 0x638 */ u8 helb_r[12];
    /* 0x644 */ u8 helb_g[12];
    /* 0x650 */ u8 helb_b[12];
    /* 0x65C */ u8 pad830;
    /* 0x65D */ u8 alpha31;
    /* 0x65E */ u8 pad832[2];
    /* 0x660 */ Vec center2;      /* copy of center, made by fx_wave_table */
    /* 0x66C */ f32 radius0;
    /* 0x670 */ f32 radius1;
    /* 0x674 */ f32 rbase0;      /* full size of radius0 / radius1, scaled by the progress */
    /* 0x678 */ f32 rbase1;
    /* 0x67C */ u8 d0r;           /* colours of the table draw: centre (with alpha), rim (with alpha) */
    /* 0x67D */ u8 d0g;
    /* 0x67E */ u8 d0b;
    /* 0x67F */ u8 d0a;
    /* 0x680 */ u8 d0a_max;
    /* 0x681 */ u8 d1r;
    /* 0x682 */ u8 d1g;
    /* 0x683 */ u8 d1b;
    /* 0x684 */ u8 d1a;
    /* 0x685 */ u8 d1a_max;
    /* 0x686 */ u8 pad85a[2];
    /* 0x688 */ s32 phase;        /* angle offset used on odd frames */
    /* 0x68C */ f32 amp;          /* radius factor used on odd frames */
    /* 0x690 */ s32 prog_a;      /* progress of the first disc */
    /* 0x694 */ s32 rate_a;
    /* 0x698 */ s32 n;            /* ring progress, clamped at 0 (fx_wave_ring) */
    /* 0x69C */ s32 rate_n;
    /* 0x6A0 */ s16 done_n;      /* a halfword (sth; fxwave.h says s32) */
    /* 0x6A2 */ u8 pad6a2[2];
    /* 0x6A4 */ s32 spin;
    /* 0x6A8 */ f32 amp2_base;
    /* 0x6AC */ f32 swa0;        /* full strip widths of the ring draw */
    /* 0x6B0 */ f32 swb0;
    /* 0x6B4 */ f32 amp2;
    /* 0x6B8 */ f32 swa;         /* strip widths of the ring draw */
    /* 0x6BC */ f32 swb;
    /* 0x6C0 */ s16 h894[6];
    /* 0x6CC */ u8 sar;          /* strip colours of the ring draw: A (with the ring's flag as alpha), B (alpha 0) */
    /* 0x6CD */ u8 sag;
    /* 0x6CE */ u8 sab;
    /* 0x6CF */ u8 sbr;
    /* 0x6D0 */ u8 sbg;
    /* 0x6D1 */ u8 sbb;
    /* 0x6D2 */ u8 flag;
    /* 0x6D3 */ u8 flag_max;
    /* 0x6D4 */ f32 ka;           /* cross-section radius factors (see fx_wave_shape) */
    /* 0x6D8 */ f32 kb;
    /* 0x6DC */ u8 ca_r;          /* colours of the shape draw: A (with the shape alpha), B (alpha 0) */
    /* 0x6DD */ u8 ca_g;
    /* 0x6DE */ u8 ca_b;
    /* 0x6DF */ u8 cb_r;
    /* 0x6E0 */ u8 cb_g;
    /* 0x6E1 */ u8 cb_b;
    /* 0x6E2 */ u8 alpha;
    /* 0x6E3 */ u8 pad6e3[1];
    /* 0x6E4 */ s32 phase2;       /* angle offset used on odd frames */
    /* 0x6E8 */ s32 t;            /* progress, 0..0x4000 */
    /* 0x6EC */ s32 rate_t;
    /* 0x6F0 */ s32 light_lv;     /* light level, 0x4000 = full */
    /* 0x6F4 */ s32 light_slot;
    /* 0x6F8 */ s32 light_flags;
    /* 0x6FC */ u8 lr;
    /* 0x6FD */ u8 lg;
    /* 0x6FE */ u8 lb;
    /* 0x6FF */ u8 pad8d3;
    /* 0x700 */ Vec light_pos;
} FxWaveWork_b137; /* size 0x70C */

/* The update's scratch: the b018 scratch layout (records of 0xCC bytes) sized like the original frame's area. */
typedef struct FxWaveScratch_b137 {
    union {
        struct {
            /* 0x00 */ Vec src;
            /* 0x0C */ Vec dst;
            /* 0x18 */ Vec dir;
            /* 0x24 */ f32 k24;
        } r0;
#ifdef TARGET_PC
        u8 all[0x5DB8]; /* PC: fx_wave_twist12_b137 and fx_arc_draw_b137 take the b018 FxWaveScratch view (0x5DB8 bytes) */
#else
        u8 all[0x47D0];
#endif
    } u;
} FxWaveScratch_b137;

/* The callees of fx_wave_update_b137 (defined later in b137.c, each with its own view of the work area). */
struct FxWaveWork_b137r;
struct FxWaveScratch_b137r;
struct FxWaveWork_b137f;
struct FxWaveScratch_b137f;
struct FxWaveWork_b137h;
struct FxWaveScratch_b137h;
struct FxWaveTblWork;
struct FxWaveTblScratch;
struct FxWaveWork_fxwaveringr1;
struct FxWaveScratch_fxwaveringr1;
struct FxHalo33Work_fxhalo33placer3;
struct FxHalo33Scratch_fxhalo33placer3;
struct FxB137DiscWork;
struct FxB137DiscScratch;
struct FxWaveWork_fxwavefieldsdrawr1;
struct FxWaveScratch_fxwavefieldsdrawr1;
struct FxRiteWork_fxritewdrawb137;
struct FxRiteScratch_fxritewdrawb137;
struct FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137;
struct FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137;
struct FxWaveWork_fxwaveringdrawr2;
struct FxWaveScratch_fxwaveringdrawr2;
struct FxHalo33DrawWork_fxhalo33drawr4;
struct FxHalo33Scratch_fxhalo33drawr4;

static void fx_wave_rings12_b137(void* unused, struct FxWaveWork_b137r* w, struct FxWaveScratch_b137r* s);
static void fx_wave_fields_b137(void* unused, struct FxWaveWork_b137f* w, struct FxWaveScratch_b137f* s);
static void fx_wave_helices_b137(void* unused, struct FxWaveWork_b137h* w, struct FxWaveScratch_b137h* s);
static void fx_wave_table_v(s32 unused, struct FxWaveTblWork* w, struct FxWaveTblScratch* s);
static void fx_wave_ring_r1(FxWaveOuter* a, struct FxWaveWork_fxwaveringr1* w, struct FxWaveScratch_fxwaveringr1* s);
static void fx_halo33_place_r3(void* unused, struct FxHalo33Work_fxhalo33placer3* w, struct FxHalo33Scratch_fxhalo33placer3* s);
static void fx_b7_disc_draw_b137(FxWaveHost* host, struct FxB137DiscWork* w, struct FxB137DiscScratch* s);
static void fx_wave_fields_draw_r1(FxWaveHost* host, struct FxWaveWork_fxwavefieldsdrawr1* w, struct FxWaveScratch_fxwavefieldsdrawr1* s);
static void fx_rite_w_draw_b137(FxWaveHost* host, struct FxRiteWork_fxritewdrawb137* w, struct FxRiteScratch_fxritewdrawb137* s);
static void fx_wave_table_draw_b137(FxWaveHost230* host, struct FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137* w, struct FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137* s);
static void fx_wave_ring_draw_r2(FxWaveHost230* host, struct FxWaveWork_fxwaveringdrawr2* w, struct FxWaveScratch_fxwaveringdrawr2* s);
static void fx_halo33_draw_r4(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr4* w, struct FxHalo33Scratch_fxhalo33drawr4* s);
static void fx_wave_twist12_b137(void* unused, FxWaveWork_b137* w, FxWaveScratch* s);
static void fx_arc_draw_b137(FxWaveHost* host, FxWaveWork_b137* w, FxWaveScratch* s);
/* fx_wave_init_b137 is declared in b137.c after the .init pragma (CodeWarrior uses the section current at the first
 * declaration). */
static void fx_wave_update_b137(FxWaveCtl* ctl, s32 unused, FxWaveWork_b137* w);

#endif /* EFFECT_LIB_FXWB137_H */
