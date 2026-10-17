/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Work area of b023's effect (src/effect/lib/scr23/): a member of the b032 family (FxScrMeshTop in fxmesh.h) with
 * another set of parts: the disc tables, 96 rising sparks, 48 orbiting streams, the eight discs of fx_model8_*, the
 * three rings of fx_scr9_place_r1 and 128 motes started at the two attachment points. Built by fx_scr23_init, advanced
 * by fx_scr23_step; the shared parts see it through their own types.
 */
#ifndef EFFECT_LIB_FXSCR23_H
#define EFFECT_LIB_FXSCR23_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxScr23Top {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ f32 prio;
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
    /* 0x0064 */ s32 k64;
    /* 0x0068 */ Mtx mtx;
    /* 0x0098 */ s32 fc;             /* sparks' centre: ctr + dir * fc / 16384 */
    /* 0x009C */ s32 rfc;
    /* 0x00A0 */ s32 fade;
    /* 0x00A4 */ s32 rfade;
    /* 0x00A8 */ f32 tabs[4][16][33];  /* the disc tables (fx_disc_tables_place_r1) */
    /* 0x21A8 */ s32 k21a8;
    /* 0x21AC */ f32 k21ac;
    /* 0x21B0 */ f32 k21b0;
    /* 0x21B4 */ s32 a21b4;          /* disc progress: rises by r1/r2/r3 up to lim1/lim2/lim3 by stage */
    /* 0x21B8 */ s32 lim1;
    /* 0x21BC */ s32 lim2;
    /* 0x21C0 */ s32 lim3;
    /* 0x21C4 */ s32 r1;
    /* 0x21C8 */ s32 r2;
    /* 0x21CC */ s32 r3;
    /* 0x21D0 */ u8 rgb[4];
    /* 0x21D4 */ u8 alpha[17];
    /* 0x21E5 */ u8 pad21e5[0x21E8 - 0x21E5];
    /* 0x21E8 */ s32 pa[96];         /* rising sparks */
    /* 0x2368 */ s16 lapa[96];
    /* 0x2428 */ s32 rate_a;
    /* 0x242C */ s32 rate_af;        /* progress += rate_a + rate_af * tick */
    /* 0x2430 */ s32 k2430;
    /* 0x2434 */ s32 spin_a;
    /* 0x2438 */ f32 rad_a;
    /* 0x243C */ f32 size_a0;
    /* 0x2440 */ f32 wob_a;
    /* 0x2444 */ f32 size_a1;
    /* 0x2448 */ u8 col_a[4];
    /* 0x244C */ f32 tex_w;
    /* 0x2450 */ f32 tex_h;
    /* 0x2454 */ s16 cell[4];        /* texture cell: x, y, w, h */
    /* 0x245C */ f32 rad_b;          /* the second set the sparks switch to at stage 5 */
    /* 0x2460 */ f32 size_b0;
    /* 0x2464 */ f32 wob_b;
    /* 0x2468 */ f32 size_b1;
    /* 0x246C */ f32 tex_wb;
    /* 0x2470 */ f32 tex_hb;
    /* 0x2474 */ s16 cellb[4];
    /* 0x247C */ s32 pb[48];         /* orbiting streams (fx_orbit64b_*_r1) */
    /* 0x253C */ s32 lapb[48];
    /* 0x25FC */ s32 rate_b;
    /* 0x2600 */ s32 k2600;
    /* 0x2604 */ f32 k2604;
    /* 0x2608 */ f32 k2608;
    /* 0x260C */ u8 col_b[4];
    /* 0x2610 */ s32 flag;
    /* 0x2614 */ Mtx disc_mtx[8];    /* fx_model8_*: eight discs */
    /* 0x2794 */ Vec disc_org[8];
    /* 0x27F4 */ Vec tb1[2][25];
    /* 0x2A4C */ Vec tb2[2][25];
    /* 0x2CA4 */ s32 pd[8];
    /* 0x2CC4 */ s32 rate_d;
    /* 0x2CC8 */ u8 cd[8];
    /* 0x2CD0 */ s32 k2cd0;          /* fx_scr9_place_r1: spins and fade */
    /* 0x2CD4 */ s32 k2cd4;
    /* 0x2CD8 */ s32 fade_e;
    /* 0x2CDC */ s32 rfade_e;
    /* 0x2CE0 */ u8 ce[8];
    /* 0x2CE8 */ Vec sel[2];         /* attachment points 0 and 1 of the first target */
    /* 0x2D00 */ Vec posm[128];      /* motes: start points */
    /* 0x3300 */ s32 pm[128];
    /* 0x3500 */ s16 lapm[128];
    /* 0x3600 */ f32 pulse;          /* non-zero: sizes grow by 1.4 on odd ticks */
    /* 0x3604 */ s32 flag_m;         /* set by the module: no more restarts */
    /* 0x3608 */ s32 rate_m;
    /* 0x360C */ s32 rate_mf;
    /* 0x3610 */ s32 k3610;
    /* 0x3614 */ s32 spin_m;
    /* 0x3618 */ f32 rad_m;
    /* 0x361C */ f32 size_m0;
    /* 0x3620 */ f32 size_m1;
    /* 0x3624 */ f32 wob_m;
    /* 0x3628 */ u8 col_m[4];
    /* 0x362C */ f32 tex_wm;
    /* 0x3630 */ f32 tex_hm;
    /* 0x3634 */ s16 cellm[4];
    /* 0x363C */ s32 light_state;
    /* 0x3640 */ s32 light_lv;
    /* 0x3644 */ s32 light_slot;
    /* 0x3648 */ s32 light_flags;
    /* 0x364C */ u8 lcol[3];
    /* 0x364F */ u8 pad364f;
} FxScr23Top; /* size 0x3650 */

/* The step's stack scratch (the parts' views end at 0x33B2: fx_scr9_place_r1's alphas). */
typedef struct FxScr23Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ u8 pad4[0x24 - 0x4];
    /* 0x0024 */ Vec pts_a[96];      /* rising sparks */
    /* 0x04A4 */ f32 size_a[96];
    /* 0x0624 */ u8 pad624[0x7A4 - 0x624];
    /* 0x07A4 */ u8 alpha_a[96];
    /* 0x0804 */ Vec pts_m[128];     /* motes */
    /* 0x0E04 */ f32 size_m[128];
    /* 0x1004 */ u8 alpha_m[128];
    /* 0x1084 */ u8 rest[0x33B8 - 0x1084];
} FxScr23Scratch;

/* Bodies the step calls that sit after it in the module (file-scope tags: see fxosb.h). */
struct FxDiscTabWork_fxdisctablesplacer1;
struct FxDiscTabScratch_fxdisctablesplacer1;
struct FxScrGridWork_fxscrgriddrawr1;
struct FxScrGridScratch_fxscrgriddrawr1;
struct FxModel8Work_fxmodel8mtxr2;
struct FxModel8Scratch_fxmodel8mtxr2;
struct FxModel8DrawWork_fxmodel8drawr1;
struct FxModel8Scratch_fxmodel8drawr1;
struct FxOrbs256Work_fxorbs256drawn2;
struct FxOrbs256Scratch_fxorbs256drawn2;
struct FxScr9Work_fxscr9placer1;
struct FxScr9Scratch_fxscr9placer1;
struct FxOrbit64bWork_fxorbit64bplacer1;
struct FxOrbit64bScratch_fxorbit64bplacer1;
struct FxOrbit64bDrawWork_fxorbit64bdrawr1;
struct FxOrbit64bScratch_fxorbit64bdrawr1;
static void fx_disc_tables_place_r1(void* unused, struct FxDiscTabWork_fxdisctablesplacer1* w, struct FxDiscTabScratch_fxdisctablesplacer1* s);
static void fx_scrgrid_draw_r1(void* unused, struct FxScrGridWork_fxscrgriddrawr1* w, struct FxScrGridScratch_fxscrgriddrawr1* s);
static void fx_model8_mtx_r2(FxWaveCtl* ctl, struct FxModel8Work_fxmodel8mtxr2* w, struct FxModel8Scratch_fxmodel8mtxr2* s);
static void fx_model8_draw_r1(void* unused, struct FxModel8DrawWork_fxmodel8drawr1* w, struct FxModel8Scratch_fxmodel8drawr1* s);
static void fx_orbs256_draw_n2(FxOrbView* view3d, struct FxOrbs256Work_fxorbs256drawn2* w, struct FxOrbs256Scratch_fxorbs256drawn2* sc);
static void fx_scr9_place_r1(void* unused, struct FxScr9Work_fxscr9placer1* w, struct FxScr9Scratch_fxscr9placer1* s);
static void fx_orbit64b_place_r1(void* unused, struct FxOrbit64bWork_fxorbit64bplacer1* w, struct FxOrbit64bScratch_fxorbit64bplacer1* s);
static void fx_orbit64b_draw_r1(FxWaveHost230* host, struct FxOrbit64bDrawWork_fxorbit64bdrawr1* w, struct FxOrbit64bScratch_fxorbit64bdrawr1* s);
static void fx_scr23_motes_place(void* unused, FxScr23Top* w, FxScr23Scratch* s);
static void fx_scr23_sparks_place(void* unused, FxScr23Top* w, FxScr23Scratch* s);
static void fx_scr23_sparks_draw(FxOrbView* view3d, FxScr23Top* w, FxScr23Scratch* s);

#endif /* EFFECT_LIB_FXSCR23_H */
