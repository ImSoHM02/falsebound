/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The b007 family (b007, b010, b011; src/effect/lib/b7): three effects in one work area (+0x30C of the controller):
 *  - part A (FxB7AWork, 0x15D8 bytes): ten beams that run from the source to the target; each carries a two-ring disc,
 *    and once it arrives a burst of three rings of 24 points (fx_b7_rings_place/_draw) and a five-row band
 *    (fx_b7_band_place/_draw) grow round the point where it arrived, lit by a point light;
 *  - part B (FxB7BWork, 0x1D4 bytes at +0x15D8);
 *  - part C: the particle swarm of src/effect/lib/part (FxPartWork, at +0x17AC), started by fx_b7_part_init.
 * The update and step bodies call their place and draw bodies before their definitions, so their prototypes are here.
 */
#ifndef EFFECT_LIB_FXB7_H
#define EFFECT_LIB_FXB7_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A colour with a separate maximum alpha (the init writes `c[3] = amax = K`). */
typedef struct FxB7Col5 {
    /* 0x0 */ u8 c[4];
    /* 0x4 */ u8 amax;
} FxB7Col5;

/* One of the three rings of the burst (rate, wobble amplitude and base radius, spin, size growth, colour). */
typedef struct FxB7Ring {
    /* 0x00 */ s32 rate;
    /* 0x04 */ f32 amp;
    /* 0x08 */ f32 base;
    /* 0x0C */ f32 spin;
    /* 0x10 */ f32 amp2;
    /* 0x14 */ f32 base2;
    /* 0x18 */ u8 col[4];
} FxB7Ring;

typedef struct FxB7AWork {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[0x2C - 0x10];
    /* 0x02C */ Vec dir;
    /* 0x038 */ Vec src;
    /* 0x044 */ u32 flags;
    /* 0x048 */ s32 frame;
    /* 0x04C */ s32 stage;
    /* 0x050 */ s32 state[10];      /* 0 idle, 1 flying, 2 arrived (rings running), 3 rings done */
    /* 0x078 */ Vec org[10];        /* start point of each beam */
    /* 0x0F0 */ s32 prog[10];
    /* 0x118 */ s32 rate;
    /* 0x11C */ s32 sub[10];        /* 1 on the first frame of the flight, 2 then, 3 when the band ended */
    /* 0x144 */ f32 r1[10];
    /* 0x16C */ f32 r2[10];
    /* 0x194 */ f32 k194;
    /* 0x198 */ f32 k198;
    /* 0x19C */ FxB7Col5 dc0;       /* disc centre colour */
    /* 0x1A1 */ FxB7Col5 dc1;       /* disc rim colour */
    /* 0x1A6 */ u8 pad1A6[2];
    /* 0x1A8 */ s32 dspin;          /* added to the disc's angles on odd frames */
    /* 0x1AC */ f32 dwob;           /* scales the disc's radii on odd frames */
    /* 0x1B0 */ s32 k1b0[10];
    /* 0x1D8 */ s32 k1d8;
    /* 0x1DC */ Vec org2[10][24];
    /* 0xD1C */ s32 prog2[10][24];
    /* 0x10DC */ s32 phase2[10][24];
    /* 0x149C */ FxB7Ring ring[3];
    /* 0x14F0 */ u8 pad14F0[4];
    /* 0x14F4 */ Vec org3[10];
    /* 0x156C */ s32 prog3[10];
    /* 0x1594 */ s32 rate3;
    /* 0x1598 */ f32 rad3;
    /* 0x159C */ f32 off3a;
    /* 0x15A0 */ f32 off3b;
    /* 0x15A4 */ FxB7Col5 bc0;
    /* 0x15A9 */ FxB7Col5 bc1;
    /* 0x15AE */ u8 pad15AE[2];
    /* 0x15B0 */ s32 bspin;
    /* 0x15B4 */ f32 bwob;
    /* 0x15B8 */ s32 light_mode;
    /* 0x15BC */ s32 light_lv;
    /* 0x15C0 */ s32 light_slot;
    /* 0x15C4 */ s32 light_flags;
    /* 0x15C8 */ u8 light_rgb[3];
    /* 0x15CB */ u8 pad15CB;
    /* 0x15CC */ Vec light_pos;
} FxB7AWork;

/* The points of one ring of the burst for all beams. */
typedef struct FxB7RingOut {
    /* 0x000 */ Vec pos[10][24];
    /* 0xB40 */ f32 scale[10][24];
    /* 0xF00 */ u8 alpha[10][24];
} FxB7RingOut;

/* The per-frame scratch of fx_b7_update. */
typedef struct FxB7AScratch {
    /* 0x0000 */ Vec pos[10];               /* where each beam is */
    /* 0x0078 */ f32 sn[10][2][17];         /* disc rims */
    /* 0x05C8 */ f32 cs[10][2][17];
    /* 0x0B18 */ FxB7RingOut out[3];
    /* 0x3AE8 */ u8 pad3AE8[0x4AD8 - 0x3AE8];
    /* 0x4AD8 */ f32 bsn[10][5][33];        /* band rows */
    /* 0x64A0 */ f32 bcs[10][5][33];
    /* 0x7E68 */ u8 balpha[2][10];
} FxB7AScratch;

struct FxB7AWork;
struct FxB7AScratch;
static void fx_b7_disc_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);
static void fx_b7_disc_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);
static void fx_b7_rings_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);
static void fx_b7_rings_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);
static void fx_b7_band_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);
static void fx_b7_band_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s);

#endif /* EFFECT_LIB_FXB7_H */
