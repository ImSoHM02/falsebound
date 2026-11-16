/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "stream burst" effects (src/effect/lib/streams, b099, b100 and the modules that share their library): rings of
 * glowing streams (100 and 80 streams of 7 points, 32 of 11 points), orbs, bands and halos round a beam between two
 * targets. FxStreamsWork is the effect's work area (at +0x30C of its controller; the library bodies each see part
 * of it through their own types), FxStreamsScratch the per-frame scratch that the update builds on its stack.
 * Only the fields that the bodies in src/effect/lib/streams use are named.
 */
#ifndef EFFECT_LIB_FXSTREAMS_H
#define EFFECT_LIB_FXSTREAMS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxStreamsWork {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec src;       /* the beam's start */
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;     /* 1.. while the effect runs, 0xFFFE/0xFFFF while it ends, 0x10000 when it is over */
    /* 0x028 */ s32 w28;
    /* 0x02C */ f32 size;
    /* 0x030 */ s32 fade;      /* grows to 0x4000 at the end, which finishes the effect */
    /* 0x034 */ s32 rate_end;
    /* 0x038 */ s32 w38;
    /* stream set G: 100 streams of 7 points */
    /* 0x03C */ s32 prog_g[100];
    /* 0x1CC */ s32 laps_g[100];
    /* 0x35C */ s32 rate_g;
    /* 0x360 */ s32 lag_g;
    /* 0x364 */ f32 k_g;
    /* 0x368 */ f32 orbit64c_width;
    /* 0x36C */ u8 col_g[4];
    /* 0x370 */ Vec org_s;     /* origin of the streams S */
    /* stream set S: 80 streams of 7 points */
    /* 0x37C */ s32 prog_s[80];
    /* 0x4BC */ s32 laps_s[80];
    /* 0x5FC */ s32 rate_s;
    /* 0x600 */ s32 lag_s;
    /* 0x604 */ f32 k_s;
    /* 0x608 */ f32 width_s;
    /* 0x60C */ u8 col_s[4];
    /* 0x610 */ u8 pad610[0x628 - 0x610];
    /* 0x628 */ f32 w628;
    /* 0x62C */ f32 w62c;
    /* 0x630 */ f32 band2c_outer_scale;
    /* 0x634 */ s32 band2c_ph;
    /* 0x638 */ f32 band2c_amp;
    /* 0x63C */ s32 band2c_prog;
    /* 0x640 */ s32 w640;
    /* 0x644 */ s32 rate_w;
    /* 0x648 */ u8 band2_centre_color[8];
    /* 0x650 */ u8 pad650[0x710 - 0x650];
    /* 0x710 */ f32 rings16x2_radius[16];
    /* 0x750 */ f32 rings16x2_outer_scale;
    /* 0x754 */ s32 rings16x2_odd_base;
    /* 0x758 */ f32 rings16x2_odd_mul;
    /* 0x75C */ s32 prog_h[16];
    /* 0x79C */ s32 rate_h;
    /* 0x7A0 */ s32 laps_h[16];
    /* 0x7E0 */ u8 discs16_centre_color[8];
    /* 0x7E8 */ Mtx mat[2];    /* the beam's two end frames */
    /* 0x848 */ Vec a[2];      /* start of the two segments */
    /* 0x860 */ Vec b[2];      /* end of the two segments */
    /* 0x878 */ Vec dir[2];
    /* 0x890 */ f32 len[2];
    /* stream set I: 32 streams of 11 points */
    /* 0x898 */ s32 prog_i[32];
    /* 0x918 */ s32 laps_i[32];
    /* 0x998 */ s32 rate_i;
    /* 0x99C */ s32 lag_i;
    /* 0x9A0 */ f32 k_i;
    /* 0x9A4 */ f32 width_i;
    /* 0x9A8 */ u8 col_i[4];   /* colour of set I; the fourth byte is its largest alpha */
    /* 0x9AC */ s32 burst_prog;
    /* 0x9B0 */ s32 burst_rate;
    /* 0x9B4 */ s16 burst_full;
    /* 0x9B6 */ s16 w9b6;
    /* 0x9B8 */ s32 burst_fade;
    /* 0x9BC */ s32 helix_spin;
    /* 0x9C0 */ f32 burst_base_size;
    /* 0x9C4 */ f32 size_a;
    /* 0x9C8 */ f32 size_b;
    /* 0x9CC */ f32 burst_size;
    /* 0x9D0 */ s16 w9d0[6];
    /* 0x9DC */ u8 col_a[4];
    /* 0x9E0 */ u8 w9e0[4];
    /* 0x9E4 */ f32 halo33b_radius;
    /* 0x9E8 */ f32 halo33b_width;
    /* 0x9EC */ u8 w9ec[4];
    /* 0x9F0 */ u8 w9f0[4];
    /* 0x9F4 */ s32 halo33b_ph;
    /* 0x9F8 */ s32 stage3_prog;
    /* 0x9FC */ s32 stage3_rate;
    /* the light */
    /* 0xA00 */ s32 light_level;
    /* 0xA04 */ s32 wa04;
    /* 0xA08 */ s32 light_slot;
    /* 0xA0C */ s32 light_type;
    /* 0xA10 */ u8 light_rgb[4];
    /* 0xA14 */ Vec light_pos;
} FxStreamsWork;

/* The per-frame scratch of the update: the beam, then the points, sizes and alphas of every set. */
typedef struct FxStreamsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 pad28[0x2C58 - 0x28];
    /* 0x2C58 */ Vec pts_s[80][7];
    /* 0x4698 */ f32 lag_s[80][7];
    /* 0x4F58 */ u8 alpha_s[80];
    /* 0x4FA8 */ u8 pad4fa8[0x6330 - 0x4FA8];
    /* 0x6330 */ Vec pts_i[32][11];
    /* 0x73B0 */ f32 size_i[32][11];
    /* 0x7930 */ u8 alpha_i[32];
    /* 0x7950 */ s32 seg_i[32];  /* which end frame of the beam a stream is drawn in */
    /* 0x79D0 */ u8 pad79d0[0x7F0C - 0x79D0];
} FxStreamsScratch;

#endif /* EFFECT_LIB_FXSTREAMS_H */
