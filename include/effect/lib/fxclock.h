/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The b019 family (b019, z010; src/effect/lib/clock): the clock effect. One work area at +0x30C of the controller holds
 *  - the clock: a running time of day (seconds) that advances towards an end time (midnight in both modules), three
 *    hands (minute, hour, second) and a centre plate that shows the last digit of the remaining count
 *    (fx_b19_clock_place / fx_b19_hands_draw);
 *  - a 13 x 13 grid of textured cells under the clock (fx_b19_grid_place / fx_b19_grid_draw);
 *  - 128 streams from the first target's attachment point 1 (fx_b19_swarm_place, fx_swarm128_draw_r1), the orbit
 *    shell (fx_b19_orbit_place, fx_orbit64c_draw_r1), two flat rings (fx_rings2x2b_place, fx_b19_rings_draw), the
 *    helix (fx_helix64b_*_r1) and the halo (fx_halo33_*).
 * The place and draw bodies have their own views of the work area (in their .inc files); FxB19Work names what the
 * step, the clock, the hands, the grid draw and the start use. Not a file image (built by the start).
 */
#ifndef EFFECT_LIB_FXCLOCK_H
#define EFFECT_LIB_FXCLOCK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxB19Work {
    /* 0x000 */ GameTexBuf* tex[6];   /* 0: hands, 3: grid, 5: digits (bank 0), 1, 2, 4: the other parts */
    /* 0x018 */ Vec center;           /* the source point, every frame */
    /* 0x024 */ s32 frame;
    /* 0x028 */ s32 stage;
    /* 0x02C */ s32 k2c;
    /* 0x030 */ f32 size;
    /* 0x034 */ s32 k34;
    /* 0x038 */ s32 k38;
    /* 0x03C */ s32 plate;            /* draw the centre plate with the digit */
    /* 0x040 */ s32 sec_hand;         /* draw the second hand */
    /* 0x044 */ s32 step_h;           /* 5: the hand jumps in twelve steps; n: in 60 / n steps; 0: smooth */
    /* 0x048 */ s32 step_m;
    /* 0x04C */ s32 step_s;
    /* 0x050 */ s32 time;             /* seconds of the day */
    /* 0x054 */ s32 hour;
    /* 0x058 */ s32 min;
    /* 0x05C */ s32 sec;
    /* 0x060 */ s32 time_rate;        /* seconds per frame */
    /* 0x064 */ s32 spin;             /* added to every hand once the clock breaks up (mode 2) */
    /* 0x068 */ s32 hand[4];          /* angles: plate, minute, hour, second */
    /* 0x078 */ u8 pad78[0x88 - 0x78];
    /* 0x088 */ f32 width[4];
    /* 0x098 */ f32 len[4];
    /* 0x0A8 */ s32 alpha_prog;
    /* 0x0AC */ s32 alpha_rate;
    /* 0x0B0 */ s32 end_time;
    /* 0x0B4 */ s32 end_h;
    /* 0x0B8 */ s32 end_m;
    /* 0x0BC */ s32 end_s;
    /* 0x0C0 */ u8 col[4];            /* [3]: maximum alpha of the hands */
    /* 0x0C4 */ s32 kc4;
    /* 0x0C8 */ s32 count;            /* minutes (or 5-minute steps) left; the plate shows count % 10 */
    /* 0x0CC */ f32 tex_w;            /* size of the digit texture */
    /* 0x0D0 */ f32 tex_h;
    /* 0x0D4 */ s16 dig_u;            /* texel window of digit 0; digit n is n cell widths to the right */
    /* 0x0D6 */ s16 dig_v;
    /* 0x0D8 */ s16 dig_w;
    /* 0x0DA */ s16 dig_h;
    /* 0x0DC */ Vec org;              /* centre of the clock and the grid (the destination point) */
    /* 0x0E8 */ Vec cell;             /* cell size of the grid */
    /* 0x0F4 */ s32 prog;
    /* 0x0F8 */ s32 prog_rate;
    /* 0x0FC */ s32 shake_angle;
    /* 0x100 */ s32 fade_rate;
    /* 0x104 */ f32 amp;
    /* 0x108 */ s32 spin2;            /* seed step of the grid cells' wobble */
    /* 0x10C */ s32 spin2_rate;
    /* 0x110 */ s32 mode;             /* 0 running, 1 at the end time, 2 breaking up */
    /* 0x114 */ f32 k114;
    /* 0x118 */ f32 amp2;
    /* 0x11C */ s32 seed;
    /* 0x120 */ s32 seed_rate;
    /* 0x124 */ s32 wave;
    /* 0x128 */ f32 hx;
    /* 0x12C */ f32 hy;
    /* 0x130 */ u8 gcol[4];           /* grid colour, [3] = maximum alpha */
    /* 0x134 */ u8 gcol2[4];
    /* 0x138 */ Vec tip;              /* attachment point 1 of the first target (from the effect function) */
    /* 0x144 */ Vec sorg[128];        /* start of each stream */
    /* 0x744 */ s32 sprog[128];
    /* 0x944 */ s16 slap[128];
    /* 0xA44 */ f32 swarm128_flick;
    /* 0xA48 */ s32 stop;             /* streams stop restarting */
    /* 0xA4C */ s32 srate;
    /* 0xA50 */ s32 sacc;             /* rate increase per frame */
    /* 0xA54 */ s32 ka54;
    /* 0xA58 */ s32 swarm128_spin;
    /* 0xA5C */ f32 swarm128_radius_base[3];
    /* 0xA68 */ f32 swarm128_size_base[3];
    /* 0xA74 */ u8 scol[4];
    /* 0xA78 */ s32 swarm128_ncell;
    /* 0xA7C */ f32 swarm128_tw;
    /* 0xA80 */ f32 swarm128_th;
    /* 0xA84 */ s16 cells[4][4];      /* u, v, du, dv texel windows of the stream sprites */
    /* 0xAA4 */ s32 oprog[96];        /* the orbit shell */
    /* 0xC24 */ s32 olap[96];
    /* 0xDA4 */ s32 orate;
    /* 0xDA8 */ s32 kda8;
    /* 0xDAC */ f32 kdac;
    /* 0xDB0 */ f32 kdb0;
    /* 0xDB4 */ u8 ocol[4];
    /* 0xDB8 */ Vec rorg[2];          /* the two flat rings */
    /* 0xDD0 */ f32 rrad[3];
    /* 0xDDC */ s32 kddc;
    /* 0xDE0 */ f32 kde0;
    /* 0xDE4 */ s32 rprog;
    /* 0xDE8 */ s32 rprog2;
    /* 0xDEC */ s32 rrate;
    /* 0xDF0 */ u8 rcol_a[4];
    /* 0xDF4 */ u8 rcol_b[4];
    /* 0xDF8 */ Mtx mtx;              /* the effect matrix of the second set-up */
    /* 0xE28 */ Vec p;                /* the source point again */
    /* 0xE34 */ Vec d;                /* destination - source */
    /* 0xE40 */ f32 dlen;
    /* 0xE44 */ s32 ke44;             /* the helix */
    /* 0xE48 */ s32 ke48;
    /* 0xE4C */ s32 ke4c;
    /* 0xE50 */ s32 ke50;
    /* 0xE54 */ f32 ke54;
    /* 0xE58 */ f32 ke58;
    /* 0xE5C */ u8 hcol[4];
    /* 0xE60 */ s32 hprog;            /* the halo */
    /* 0xE64 */ s32 hrate;
    /* 0xE68 */ s16 hdone;
    /* 0xE6A */ u8 padE6A[2];
    /* 0xE6C */ s32 hprog2;
    /* 0xE70 */ s32 helix64b_spin;
    /* 0xE74 */ f32 hrad_max;
    /* 0xE78 */ f32 helix64b_width_a;
    /* 0xE7C */ f32 helix64b_width_b;
    /* 0xE80 */ f32 hrad[1];
    /* 0xE84 */ s16 hcell[6];
    /* 0xE90 */ u8 hcol_a[4];
    /* 0xE94 */ u8 hcol_b[4];
    /* 0xE98 */ f32 halo33_radius;             /* the swarm */
    /* 0xE9C */ f32 halo33_width;
    /* 0xEA0 */ u8 wcol_a[4];
    /* 0xEA4 */ u8 wcol_b[4];
    /* 0xEA8 */ s32 kea8;
    /* 0xEAC */ s32 wprog;
    /* 0xEB0 */ s32 wrate;
    /* 0xEB4 */ s32 keb4;
    /* 0xEB8 */ s32 keb8;
    /* 0xEBC */ s32 kebc;
    /* 0xEC0 */ u8 kec0[3];
    /* 0xEC3 */ u8 padEC3;
} FxB19Work;

/*
 * The per-frame scratch of fx_b19_step on its stack (frame offset 0x1F0): the source, the destination, their difference
 * and its length, then the views of the place and draw bodies. The original frame has 0x43C8 bytes from the scratch to
 * the int-to-float temporaries (0x45B8).
 */
typedef struct FxB19Scratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 pad28[0x34 - 0x28];
    /* 0x0034 */ Vec hpos[4];         /* centre of the plate and of each hand */
    /* 0x0064 */ u8 halpha[4];
    /* 0x0068 */ Vec gorg;            /* the grid (fx_b19_grid_place) */
    /* 0x0074 */ Vec pts[13][13];
    /* 0x0860 */ f32 ghx;
    /* 0x0864 */ f32 ghy;
    /* 0x0868 */ u8 galpha;
    /* 0x0869 */ u8 rest[0x43C8 - 0x869];
} FxB19Scratch;

static void fx_b19_clock_place(void* unused, FxB19Work* w, FxB19Scratch* s);
static void fx_b19_hands_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s);
static void fx_b19_grid_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s);

#endif
