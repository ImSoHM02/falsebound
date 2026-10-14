/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "multi-target motes burst" effects (src/effect/lib/mz, z270 and z299): the motes burst of fxmb.h (a beam of
 * orbiting motes, a shell of rings, a swarm and a disc) at half the density (8 rings of 16 segments, 40 streams of
 * seven points, 48 motes, a 13-point disc) and played once for every target model of the second mask: the update
 * builds one transform per target (its attachment point, scaled by the model's size) and draws the shell, the
 * streams, the swarm and the disc for each, after placing the tables once. FxMzWork is the work area (at +0x30C of the
 * controller, FxOrb64Ctl); the flare part follows at +0xD00 and has the layout of fxflare.h.
 */
#ifndef EFFECT_LIB_FXMZ_H
#define EFFECT_LIB_FXMZ_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/card_data.h>

typedef struct FxMzWork {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ u8 pad14[0x38 - 0x14];
    /* 0x038 */ s32 w38;
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 stage;       /* 1..6 while it runs, 0xFFFF starts the end */
    /* 0x044 */ Vec tgt[6];      /* attachment points of the second mask's models (filled every frame) */
    /* 0x08C */ Vec cur;         /* the point of the target being drawn */
    /* 0x098 */ s32 idx;         /* its index */
    /* 0x09C */ Mtx view;        /* the transform of the target being drawn */
    /* 0x0CC */ s32 nCC;
    /* 0x0D0 */ s32 nD0;
    /* 0x0D4 */ f32 fD4;
    /* 0x0D8 */ f32 fD8;
    /* 0x0DC */ Vec org;         /* copy of the scratch's origin (fx_band2b_place_r2 writes it) */
    /* 0x0E8 */ f32 fE8;
    /* 0x0EC */ f32 fEC;
    /* 0x0F0 */ s32 nF0;
    /* 0x0F4 */ f32 fF4;
    /* 0x0F8 */ s32 tF8;         /* progress of the band (grows from stage 1) */
    /* 0x0FC */ s32 rFC;
    /* 0x100 */ u8 col100[4];
    /* 0x104 */ u8 col104[4];
    /* 0x108 */ s32 mode;        /* non-zero: the shell uses the additive blend */
    /* 0x10C */ u8 pad10C[0x13C - 0x10C];
    /* 0x13C */ s32 tc0;
    /* 0x140 */ s32 rc4;
    /* 0x144 */ s32 tc8;         /* fade of the shell */
    /* 0x148 */ s32 rcc;
    /* 0x14C */ f32 ta[8][17];   /* the shell's ring points: x of the outer edge, y, x of the inner edge, y */
    /* 0x36C */ f32 tb[8][17];
    /* 0x58C */ f32 tc[8][17];
    /* 0x7AC */ f32 td[8][17];
    /* 0x9CC */ s32 s21d0;       /* wobble phase of the shell */
    /* 0x9D0 */ s32 m21d4;
    /* 0x9D4 */ s32 r21d8;
    /* 0x9D8 */ f32 f21dc;       /* radius of the shell at progress 1 */
    /* 0x9DC */ f32 f21e0;
    /* 0x9E0 */ s32 s21e4;       /* growth of the shell */
    /* 0x9E4 */ s32 m21e8;
    /* 0x9E8 */ s32 r21ec;
    /* 0x9EC */ u8 shell_col[4]; /* the fourth byte is the largest alpha */
    /* 0x9F0 */ u8 ramp[9];      /* alpha of the 8 rings (and the one that closes them) */
    /* 0x9F9 */ u8 pad9F9[3];
    /* 0x9FC */ s32 p40[40];     /* progress of the 40 streams */
    /* 0xA9C */ s32 l40[40];     /* their laps */
    /* 0xB3C */ s32 r2408;       /* rate of the streams */
    /* 0xB40 */ s32 n240c;       /* step between the seven points of a stream */
    /* 0xB44 */ f32 f2410;
    /* 0xB48 */ f32 f2414;
    /* 0xB4C */ u8 c2418[4];
    /* 0xB50 */ s32 w241c;
    /* 0xB54 */ s32 p48[48];     /* progress of the 48 motes */
    /* 0xC14 */ s16 l48[48];
    /* 0xC74 */ f32 f2720;
    /* 0xC78 */ s32 s2724;
    /* 0xC7C */ s32 r2728;
    /* 0xC80 */ s32 r272c;
    /* 0xC84 */ s32 n2730;
    /* 0xC88 */ s32 n2734;
    /* 0xC8C */ f32 f2738;
    /* 0xC90 */ f32 f273c;
    /* 0xC94 */ f32 f2740;
    /* 0xC98 */ f32 f2744;
    /* 0xC9C */ f32 f2748;
    /* 0xCA0 */ s32 s274c;
    /* 0xCA4 */ s32 r2750;
    /* 0xCA8 */ f32 f2754;
    /* 0xCAC */ u8 b2758;
    /* 0xCAD */ u8 b2759;
    /* 0xCAE */ u8 b275a;
    /* 0xCAF */ u8 light;        /* current light level */
    /* 0xCB0 */ u8 light_max;
    /* 0xCB1 */ u8 light_rate;
    /* 0xCB2 */ u8 padCB2[2];
    /* 0xCB4 */ s32 n2760;
    /* 0xCB8 */ f32 f2764;
    /* 0xCBC */ f32 f2768;
    /* 0xCC0 */ s16 cx[8];      /* texture cells of the mote sprites: x0[4], y0[4] */
    /* 0xCD0 */ s16 cw[8];      /* and their widths and heights */
    /* 0xCE0 */ s32 n278c;
    /* 0xCE4 */ s32 n2790;
    /* 0xCE8 */ s32 n2794;
    /* 0xCEC */ s32 n2798;
    /* 0xCF0 */ u8 b279c[3];
    /* 0xCF3 */ u8 padCF3[0xD00 - 0xCF3];
} FxMzWork; /* size 0xD00 */

/* The per-frame scratch of the update: the origin of the shell at +0xE4, whatever the place and draw bodies put in it
 * (the callees see it through their own types); the stream tables end at 0x15D4. */
typedef struct FxMzScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec pos;
    /* 0x010 */ u8 pad10[0xE4 - 0x10];
    /* 0x0E4 */ Vec org;
    /* 0x0F0 */ u8 padF0[0x15D4 - 0xF0];
} FxMzScratch; /* size 0x15D4 */

struct FxBand2bWork_fxband2bplacer2;
struct FxBand2bScratch_fxband2bplacer2;
struct FxOrbit64bWork_fxorbit64bplacer5;
struct FxOrbit64bScratch_fxorbit64bplacer5;
struct FxMotes128eWork_fxmotes128eplacer1;
struct FxMotes128eScratch_fxmotes128eplacer1;
struct FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1;
struct FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1;
struct FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5;
struct FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5;
struct FxSwarm128fWork_fxswarm128fdrawr4;
struct FxSwarm128fScratch_fxswarm128fdrawr4;
static void fx_band2b_place_r2(void* unused, struct FxBand2bWork_fxband2bplacer2* w, struct FxBand2bScratch_fxband2bplacer2* s);
static void fx_orbit64b_place_r5(void* unused, struct FxOrbit64bWork_fxorbit64bplacer5* w, struct FxOrbit64bScratch_fxorbit64bplacer5* s);
static void fx_motes128e_place_r1(void* unused, struct FxMotes128eWork_fxmotes128eplacer1* w, struct FxMotes128eScratch_fxmotes128eplacer1* s);
static void fx_disc_draw_n1(void* unused, struct FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1* w, struct FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1* s);
static void fx_orbit64_draw_r5(FxWaveHost230* host, struct FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5* w, struct FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5* s);
static void fx_swarm128f_draw_r4(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr4* w, struct FxSwarm128fScratch_fxswarm128fdrawr4* s);
static void fx_mz_place(FxWaveCtl* ctl, FxMzWork* w, FxMzScratch* s);
static void fx_mz_draw(void* unused, FxMzWork* w, FxMzScratch* s);
static void fx_mz_update(FxWaveCtl* ctl, s32 unused, FxMzWork* w);
static s32 fx_mz_init(FxOrb64Ctl* ctl, s32 cmd, FxMzWork* w);

#endif /* EFFECT_LIB_FXMZ_H */
