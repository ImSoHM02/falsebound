/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Module z298 (Polymerization; src/effect/z298.c, src/effect/lib/polymerization/): screen-space parts in front of the camera
 * (z = -633) round the centre of the screen, in one work area at +0x30C of the controller (FxOrb64Ctl):
 *  - the screen swirl: a 64 x 32 grid of quads that shows the screen texture twisted by an angle that grows from the
 *    centre outwards (fx_z298_swirl_place / _draw);
 *  - a two-ring disc at the centre (fx_z298_disc_place / _draw);
 *  - a ball of 48 strips round the centre (fx_z298_ball_place / _draw);
 *  - 128 sparks that spiral out of the centre (fx_z298_sparks_place / _draw);
 *  - a full-screen grey quad that fades in at the end (fx_z298_fade_draw).
 * Not a file image (built by the start).
 */
#ifndef EFFECT_LIB_FXPOLYMERIZATION_H
#define EFFECT_LIB_FXPOLYMERIZATION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxZ298Work {
    /* 0x000 */ GameTexBuf* tex[4];       /* bank 4: 0x17 (swirl), 0x25 (ball), 0x28, 0x2D (sparks) */
    /* 0x010 */ u8 pad10[0xC];
    /* 0x01C */ s32 famax;                /* alpha of the fade quad at full progress */
    /* 0x020 */ s32 fade;                 /* 0..0x4000 once the twist passed 0x14000; back to 0 when closing */
    /* 0x024 */ s32 closing;              /* set at frame 0x32: the parts stop and the fade runs out */
    /* 0x028 */ Vec bpos[6];              /* attachment points of the second targets (first frame) */
    /* 0x070 */ u8 pad70[4];
    /* 0x074 */ s32 frame;
    /* 0x078 */ s32 stage;                /* 4 from frame 0xA, 0xFFFF from 0x32, 0x10000 done */
    /* 0x07C */ s32 twist;                /* swirl twist, +0x1000 per frame up to 0x20000 */
    /* 0x080 */ s32 k80;
    /* 0x084 */ s32 k84;
    /* 0x088 */ Vec dcenter;              /* disc centre (the screen centre) */
    /* 0x094 */ f32 drad;                 /* disc radius at full progress */
    /* 0x098 */ f32 dscale;               /* outer ring / inner ring (the start writes 100, then 2) */
    /* 0x09C */ s32 dphase;               /* ring angle offset on odd frames */
    /* 0x0A0 */ f32 dwob;                 /* ring scale on odd frames */
    /* 0x0A4 */ s32 dprog;
    /* 0x0A8 */ s32 drate;
    /* 0x0AC */ u8 dcol0[4];              /* centre colour */
    /* 0x0B0 */ u8 dcol1[4];              /* ring colour (the outer ring has alpha 0) */
    /* 0x0B4 */ s32 bprog;                /* ball growth */
    /* 0x0B8 */ s32 brate;
    /* 0x0BC */ s16 bdone;
    /* 0x0BE */ u8 padBE[2];
    /* 0x0C0 */ s32 bfade;                /* ball strip narrowing after stage 0xFFFF */
    /* 0x0C4 */ s32 bspin;
    /* 0x0C8 */ f32 kC8;
    /* 0x0CC */ f32 bw1;
    /* 0x0D0 */ f32 bw2;
    /* 0x0D4 */ f32 brad;
    /* 0x0D8 */ s16 kD8[6];
    /* 0x0E4 */ u8 bcol0[3];              /* strip colour at the centre */
    /* 0x0E7 */ u8 bcol1[3];              /* strip colour at the end (alpha 0) */
    /* 0x0EA */ u8 balpha;
    /* 0x0EB */ u8 kEB;
    /* 0x0EC */ Vec spos[128];            /* spark origins (the centre while the spark's progress is 0) */
    /* 0x6EC */ s32 sprog[128];
    /* 0x8EC */ u8 pad8EC[0x9EC - 0x8EC];
    /* 0x9EC */ f32 sflicker;             /* non-zero: on odd frames sparks are 1.2 x larger and 0.7 x as bright */
    /* 0x9F0 */ s32 srate;
    /* 0x9F4 */ s32 k9f4;
    /* 0x9F8 */ s32 sspin;                /* sprite turn per frame */
    /* 0x9FC */ f32 srad0;
    /* 0xA00 */ f32 srad1;
    /* 0xA04 */ f32 kA04;
    /* 0xA08 */ f32 ssize0;
    /* 0xA0C */ f32 ssize1;
    /* 0xA10 */ f32 ssize2;
    /* 0xA14 */ u8 scol[4];
    /* 0xA18 */ s32 ncells;               /* sparks take texture cell i % ncells */
    /* 0xA1C */ f32 texw;
    /* 0xA20 */ f32 texh;
    /* 0xA24 */ s16 cu[4];                /* texture cells in texels: position and size */
    /* 0xA2C */ s16 cv[4];
    /* 0xA34 */ s16 cw[4];
    /* 0xA3C */ s16 ch[4];
} FxZ298Work;

/* The per-frame scratch of fx_z298_step (0xD514 bytes at sp + 0xC of its 0xD538-byte frame). */
typedef struct FxZ298Scratch {
    /* 0x0000 */ Vec org;                 /* (0, 0, -633): the screen centre */
    /* 0x000C */ Vec twisted[65][33];     /* swirl grid, twisted (drawn) */
    /* 0x6498 */ Vec plain[65][33];       /* swirl grid, untwisted (texture coordinates) */
    /* 0xC924 */ f32 drad2[1];
    /* 0xC928 */ f32 dsn[2][17];          /* disc rings */
    /* 0xC9B0 */ f32 dcs[2][17];
    /* 0xCA38 */ Vec bcenter[1];
    /* 0xCA44 */ Vec bpts[1][48];
    /* 0xCC84 */ u8 padCC84[4];
    /* 0xCC88 */ u8 balpha[1];
    /* 0xCC89 */ u8 padCC89[3];
    /* 0xCC8C */ f32 bw1;
    /* 0xCC90 */ f32 bw2;
    /* 0xCC94 */ Vec spos[128];
    /* 0xD294 */ f32 ssize[128];
    /* 0xD494 */ u8 salpha[128];
} FxZ298Scratch;

/* The step calls its place and draw bodies before their definitions. */
static void fx_z298_swirl_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_swirl_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_ball_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_ball_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_disc_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_disc_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_sparks_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_sparks_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);
static void fx_z298_fade_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s);

#endif /* EFFECT_LIB_FXPOLYMERIZATION_H */
