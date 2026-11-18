/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "multi-target motes burst" effects (src/effect/lib/motes_burst_multi, z270 and z299): the motes burst of fxmotes_burst.h (a beam of
 * orbiting motes, a shell of rings, a swarm and a disc) at half the density (8 rings of 16 segments, 40 streams of
 * seven points, 48 motes, a 13-point disc) and played once for every target model of the second mask: the update
 * builds one transform per target (its attachment point, scaled by the model's size) and draws the shell, the
 * streams, the swarm and the disc for each, after placing the tables once. FxMzWork is the work area (at +0x30C of the
 * controller, FxOrb64Ctl); the flare part follows at +0xD00 and has the layout of fxflare.h.
 */
#ifndef EFFECT_LIB_FXMOTES_BURST_MULTI_H
#define EFFECT_LIB_FXMOTES_BURST_MULTI_H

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
    /* 0x0E8 */ f32 band2b_radius;
    /* 0x0EC */ f32 band2b_outer_scale;
    /* 0x0F0 */ s32 band2b_phase;
    /* 0x0F4 */ f32 band2b_amp;
    /* 0x0F8 */ s32 beam_prog;         /* progress of the band (grows from stage 1) */
    /* 0x0FC */ s32 beam_rate;
    /* 0x100 */ u8 centre_color[4];
    /* 0x104 */ u8 rim_color[4];
    /* 0x108 */ s32 mode;        /* non-zero: the shell uses the additive blend */
    /* 0x10C */ u8 pad10C[0x13C - 0x10C];
    /* 0x13C */ s32 band_prog;
    /* 0x140 */ s32 band_rate;
    /* 0x144 */ s32 shell_fade;         /* fade of the shell */
    /* 0x148 */ s32 shell_fade_rate;
    /* 0x14C */ f32 ta[8][17];   /* the shell's ring points: x of the outer edge, y, x of the inner edge, y */
    /* 0x36C */ f32 tb[8][17];
    /* 0x58C */ f32 tc[8][17];
    /* 0x7AC */ f32 td[8][17];
    /* 0x9CC */ s32 shell_wobble;       /* wobble phase of the shell */
    /* 0x9D0 */ s32 shell_wobble_max;
    /* 0x9D4 */ s32 shell_wobble_rate;
    /* 0x9D8 */ f32 shell_r;       /* radius of the shell at progress 1 */
    /* 0x9DC */ f32 shell_tex_r;
    /* 0x9E0 */ s32 shell_grow;       /* growth of the shell */
    /* 0x9E4 */ s32 shell_grow_max;
    /* 0x9E8 */ s32 shell_grow_rate;
    /* 0x9EC */ u8 shell_col[4]; /* the fourth byte is the largest alpha */
    /* 0x9F0 */ u8 ramp[9];      /* alpha of the 8 rings (and the one that closes them) */
    /* 0x9F9 */ u8 pad9F9[3];
    /* 0x9FC */ s32 prog40[40];     /* progress of the 40 streams */
    /* 0xA9C */ s32 laps40[40];     /* their laps */
    /* 0xB3C */ s32 stream_rate;       /* rate of the streams */
    /* 0xB40 */ s32 stream_step;       /* step between the seven points of a stream */
    /* 0xB44 */ f32 shell_radius;
    /* 0xB48 */ f32 orbit64_width;
    /* 0xB4C */ u8 orbit64_col[4];
    /* 0xB50 */ s32 w241c;
    /* 0xB54 */ s32 motes128e_prog48[48];     /* progress of the 48 motes */
    /* 0xC14 */ s16 l48[48];
    /* 0xC74 */ f32 motes128e_flicker;
    /* 0xC78 */ s32 swarm_flag;
    /* 0xC7C */ s32 swarm_rate;
    /* 0xC80 */ s32 swarm_step;
    /* 0xC84 */ s32 n2730;
    /* 0xC88 */ s32 swarm128f_spin;
    /* 0xC8C */ f32 motes128e_radius;
    /* 0xC90 */ f32 band_bob;
    /* 0xC94 */ f32 motes128e_size_base;
    /* 0xC98 */ f32 motes128e_size_swing;
    /* 0xC9C */ f32 motes128e_size_wobble;
    /* 0xCA0 */ s32 wobble_phase;
    /* 0xCA4 */ s32 wobble_rate;
    /* 0xCA8 */ f32 motes128e_size_wobble2;
    /* 0xCAC */ u8 swarm128f_col;
    /* 0xCAD */ u8 b2759;
    /* 0xCAE */ u8 b275a;
    /* 0xCAF */ u8 light;        /* current light level */
    /* 0xCB0 */ u8 light_max;
    /* 0xCB1 */ u8 light_rate;
    /* 0xCB2 */ u8 padCB2[2];
    /* 0xCB4 */ s32 swarm128f_ncell;
    /* 0xCB8 */ f32 swarm128f_tw;
    /* 0xCBC */ f32 swarm128f_th;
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
 * (the callees see it through their own types). The stream tables end at 0x15D4. */
typedef struct FxMzScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec pos;
    /* 0x010 */ u8 pad10[0xE4 - 0x10];
    /* 0x0E4 */ Vec org;
    /* 0x0F0 */ u8 padF0[0x15D4 - 0xF0];
} FxMzScratch; /* size 0x15D4 */

struct FxBand2bPlaceR2Work;
struct FxBand2bPlaceR2Scratch;
struct FxOrbit64bPlaceR5Work;
struct FxOrbit64bPlaceR5Scratch;
struct FxMotes128ePlaceR1Work;
struct FxMotes128ePlaceR1Scratch;
struct FxDiscDrawR1N1Work;
struct FxDiscDrawR1N1Scratch;
struct FxOrbit64DrawR2R5Work;
struct FxOrbit64DrawR2R5Scratch;
struct FxSwarm128fDrawR4Work;
struct FxSwarm128fDrawR4Scratch;
static void fx_band2b_place_r2(void* unused, struct FxBand2bPlaceR2Work* w, struct FxBand2bPlaceR2Scratch* s);
static void fx_orbit64b_place_r5(void* unused, struct FxOrbit64bPlaceR5Work* w, struct FxOrbit64bPlaceR5Scratch* s);
static void fx_motes128e_place_r1(void* unused, struct FxMotes128ePlaceR1Work* w, struct FxMotes128ePlaceR1Scratch* s);
static void fx_disc_draw_n1(void* unused, struct FxDiscDrawR1N1Work* w, void* sv);
static void fx_orbit64_draw_r5(FxWaveHost230* host, struct FxOrbit64DrawR2R5Work* w, struct FxOrbit64DrawR2R5Scratch* s);
static void fx_swarm128f_draw_r4(FxWaveHost230* host, struct FxSwarm128fDrawR4Work* w, struct FxSwarm128fDrawR4Scratch* s);
static void fx_mz_place(FxWaveCtl* ctl, FxMzWork* w, FxMzScratch* s);
static void fx_mz_draw(void* unused, FxMzWork* w, FxMzScratch* s);
static void fx_mz_update(void* arg, s32 unused, FxMzWork* w);
static s32 fx_mz_init(FxOrb64Ctl* ctl, s32 cmd, FxMzWork* w);

#endif /* EFFECT_LIB_FXMOTES_BURST_MULTI_H */
