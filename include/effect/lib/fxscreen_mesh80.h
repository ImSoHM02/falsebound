/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The scr80 family (b027, b028; src/effect/lib/screen_mesh80): a relative of the b032 family's screen-space effect
 * (FxScrMeshTop in fxmesh.h) with 80 bands instead of 64 (every field after them sits 0x80 bytes further on), a sixth
 * texture where the b032 family keeps its sort depth, and a point light at the destination (its position at the end of
 * the work area). The shared single parts (fx_mb_draw_r2, fx_model8_mtx_r3, fx_fnscreen_draw_r2, fx_swarm128_*,
 * fx_orbit64b_place_r2, fx_helix64_place, fx_wave_pair, fx_disc_draw, fx_sparks128_draw, fx_disc_tables_place) see
 * the same area through their own views. Member names follow FxScrMeshTop (their numbers are its offsets).
 */
#ifndef EFFECT_LIB_FXSCREEN_MESH80_H
#define EFFECT_LIB_FXSCREEN_MESH80_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxScr80Top {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec dir;
    /* 0x003C */ s32 w3c;
    /* 0x0040 */ s32 tick;
    /* 0x0044 */ s32 stage;
    /* 0x0048 */ Vec ctr;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ f32 k60;
    /* 0x0064 */ Vec pt;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ f32 rscale;
    /* 0x0078 */ s32 phase;
    /* 0x007C */ f32 amp;
    /* 0x0080 */ s32 ramp;
    /* 0x0084 */ s32 ramp_rate;
    /* 0x0088 */ u8 ca[4];
    /* 0x008C */ u8 cb[4];
    /* 0x0090 */ s32 burst_prog;
    /* 0x0094 */ s32 burst_rate;
    /* 0x0098 */ s16 burst_full;
    /* 0x009A */ s16 k9a;
    /* 0x009C */ s32 burst_fade;
    /* 0x00A0 */ s32 helix_spin;
    /* 0x00A4 */ f32 burst_base_size;
    /* 0x00A8 */ f32 ka8;
    /* 0x00AC */ f32 kac;
    /* 0x00B0 */ f32 burst_size;
    /* 0x00B4 */ s16 hb4[6];
    /* 0x00C0 */ u8 cc0[8];
    /* 0x00C8 */ s32 kc8;
    /* 0x00CC */ Mtx mtx;
    /* 0x00FC */ s32 head_prog;
    /* 0x0100 */ s32 head_rate;
    /* 0x0104 */ s32 fade;
    /* 0x0108 */ s32 fade_rate;
    /* 0x010C */ u8 pad10c[0x220C - 0x10C];
    /* 0x220C */ s32 k220c;
    /* 0x2210 */ f32 k2210;
    /* 0x2214 */ f32 k2214;
    /* 0x2218 */ s32 grow;
    /* 0x221C */ s32 grow_max;
    /* 0x2220 */ s32 grow_max2;
    /* 0x2224 */ s32 scale_den;
    /* 0x2228 */ s32 grow_rate;
    /* 0x222C */ s32 grow_rate2;
    /* 0x2230 */ s32 k2230;
    /* 0x2234 */ u8 rgb[4];
    /* 0x2238 */ u8 alpha[17];
    /* 0x2249 */ u8 pad2249[0x224C - 0x2249];
    /* 0x224C */ s32 pb[80];
    /* 0x238C */ s32 lapb[80];
    /* 0x24CC */ s32 rate_b;
    /* 0x24D0 */ s32 rate;
    /* 0x24D4 */ f32 shell_radius;
    /* 0x24D8 */ f32 scr80orbit_width;
    /* 0x24DC */ u8 scr80orbit_col[4];
    /* 0x24E0 */ s32 flag;
    /* 0x24E4 */ u8 pad24e4[0x2664 - 0x24E4];
    /* 0x2664 */ Vec posd[8];
    /* 0x26C4 */ Vec tb1[2][25];
    /* 0x291C */ Vec tb2[2][25];
    /* 0x2B74 */ s32 pd[8];
    /* 0x2B94 */ s32 rate_d;
    /* 0x2B98 */ u8 cd[8];
    /* 0x2BA0 */ s32 k2b20;
    /* 0x2BA4 */ s32 k2b24;
    /* 0x2BA8 */ s32 k2b28;
    /* 0x2BAC */ s32 k2b2c;
    /* 0x2BB0 */ u8 ce[8];
    /* 0x2BB8 */ Vec sel[2];
    /* 0x2BD0 */ Vec posa[128];
    /* 0x31D0 */ s32 pa[128];
    /* 0x33D0 */ s16 lapa[128];
    /* 0x34D0 */ f32 swarm128_flick;
    /* 0x34D4 */ s32 flag_a;
    /* 0x34D8 */ s32 rate_a;
    /* 0x34DC */ s32 step_a;
    /* 0x34E0 */ s32 k3460;
    /* 0x34E4 */ s32 swarm128_spin;
    /* 0x34E8 */ f32 swarm128_radius_grow;
    /* 0x34EC */ f32 swarm128_size_base;
    /* 0x34F0 */ f32 swarm128_size_grow;
    /* 0x34F4 */ f32 swarm128_size_wobble;
    /* 0x34F8 */ u8 swarm128_col[4];
    /* 0x34FC */ s32 swarm128_ncell;
    /* 0x3500 */ f32 swarm128_tw;
    /* 0x3504 */ f32 swarm128_th;
    /* 0x3508 */ s16 h3488[16];
    /* 0x3528 */ Vec posc[128];
    /* 0x3B28 */ s32 pc[128];
    /* 0x3D28 */ s16 lapc[128];
    /* 0x3E28 */ f32 swarm128b_flick;
    /* 0x3E2C */ s32 flag_c;
    /* 0x3E30 */ s32 rate_c;
    /* 0x3E34 */ s32 step_c;
    /* 0x3E38 */ s32 k3db8;
    /* 0x3E3C */ s32 swarm128b_spin;
    /* 0x3E40 */ f32 swarm128b_radius_base;
    /* 0x3E44 */ f32 swarm128b_radius_grow;
    /* 0x3E48 */ f32 swarm128b_flag_scale;
    /* 0x3E4C */ f32 swarm128b_size_base;
    /* 0x3E50 */ f32 swarm128b_size_grow;
    /* 0x3E54 */ f32 swarm128b_size_wobble;
    /* 0x3E58 */ u8 swarm128b_col[4];
    /* 0x3E5C */ s32 k3ddc;
    /* 0x3E60 */ f32 f3de0;
    /* 0x3E64 */ f32 f3de4;
    /* 0x3E68 */ s16 h3de8[16];
    /* 0x3E88 */ s32 light_ph;
    /* 0x3E8C */ s32 light_lv;
    /* 0x3E90 */ s32 light_slot;
    /* 0x3E94 */ s32 light_flags;
    /* 0x3E98 */ u8 lcol[4];
    /* 0x3E9C */ Vec light_pos;
} FxScr80Top; /* size 0x3EA8 */

/* The step's scratch: the length of the line and the trail head, then the parts' own areas. */
typedef struct FxScr80Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 rest[0x50B0 - 0x10];
} FxScr80Scratch;

/*
 * b027's second part (right after FxScr80Top, at +0x30C + 0x3EA8 of the controller): a column of 16 rings of ten
 * sprites (ring C, each with a glint, ring D) that rises from the first attachment point (col_start) towards the second
 * (col_end) as `rise` grows, ring i starting once rise passes i/16 of the way. Plus 12 x 20 timers of a third ring
 * (ring B) that the step advances but nothing places or draws. The sprite atlas (atlas_c) scrolls by one cell width per
 * frame.
 */
typedef struct FxS80BWork {
    /* 0x0000 */ GameTexBuf* tex[4];  /* unused, ring C atlas sprite, glint sprite, unused */
    /* 0x0010 */ s32 flags;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ s32 stage;           /* 1: ring B runs, 2: ring B ends, 3, 0xFFFF fade-out, 0x10000 over */
    /* 0x001C */ s32 sub;             /* ring C runs while >= 0 */
    /* 0x0020 */ Vec dst;             /* the host's destination (copied every frame) */
    /* 0x002C */ Vec col_start;       /* attachment point 1 of the first target: the column's start */
    /* 0x0038 */ Vec col_end;         /* attachment point 0: the column's end */
    /* 0x0044 */ u8 pad44[0x50 - 0x44];
    /* ring B: 12 x 20 timers */
    /* 0x0050 */ s32 n_b;
    /* 0x0054 */ s32 base_b;
    /* 0x0058 */ s32 span_b;
    /* 0x005C */ s32 ang_b[12][20];
    /* 0x041C */ u8 pad41c[0x1A9C - 0x41C];
    /* 0x1A9C */ s16 live_b[12][20];
    /* 0x1C7C */ s32 b1c7c[12][20];
    /* 0x203C */ s32 prog_b[12][20];
    /* 0x23FC */ s32 rate_b;
    /* 0x2400 */ f32 b0;
    /* 0x2404 */ f32 b1;
    /* 0x2408 */ f32 b2;
    /* 0x240C */ f32 b3;
    /* 0x2410 */ u8 col_b[4];
    /* ring C: 16 rings of 10 sprites */
    /* 0x2414 */ s32 blend_c;         /* blend mode of ring C, -1 = none */
    /* 0x2418 */ s32 rise;            /* 0..0x4000: how far the column has risen */
    /* 0x241C */ s32 rise_rate;
    /* 0x2420 */ f32 f2420;
    /* 0x2424 */ f32 f2424;
    /* 0x2428 */ f32 f2428;
    /* 0x242C */ f32 f242c;
    /* 0x2430 */ Vec org_c[16][10];
    /* 0x2BB0 */ s16 live_c[16][10];
    /* 0x2CF0 */ s32 prog_c[16][10];
    /* 0x2F70 */ s32 rate_c;
    /* 0x2F74 */ f32 c0;              /* radius at the start and its growth */
    /* 0x2F78 */ f32 c1;
    /* 0x2F7C */ f32 c2;              /* size at the start and its growth */
    /* 0x2F80 */ f32 c3;
    /* 0x2F84 */ u8 col_c[4];
    /* 0x2F88 */ s16 atlas_c[6];      /* width, height, first cell u, v, cell width, height (texels) */
    /* 0x2F94 */ f32 d0;              /* glint size at the start and its growth */
    /* 0x2F98 */ f32 d1;
    /* 0x2F9C */ u8 col_d[4];
} FxS80BWork; /* size 0x2FA0 */

typedef struct FxS80BScratch {
    /* 0x0000 */ u8 pad0[0xFF0];
    /* 0x0FF0 */ Vec pos_c[16][10];
    /* 0x1770 */ f32 size_c[16][10];
    /* 0x19F0 */ u8 alpha_c[16][10];
    /* 0x1A90 */ Vec pos_d[16][10];
    /* 0x2210 */ f32 size_d[16][10];
    /* 0x2490 */ u8 alpha_d[16][10];
} FxS80BScratch; /* size 0x2530 */

/* b027's controller and its two work areas. */
typedef struct FxB027Top {
    /* 0x0000 */ FxWaveCtl ctl;
    /* 0x030C */ FxScr80Top beam;
    /* 0x41B4 */ FxS80BWork part;
} FxB027Top;

static void fx_s80b_place(FxWaveCtl* ctl, FxS80BWork* w, FxS80BScratch* sc);
static void fx_s80b_draw(FxWaveCtl* ctl, FxS80BWork* w, FxS80BScratch* sc);

#endif /* EFFECT_LIB_FXSCREEN_MESH80_H */
