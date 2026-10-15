/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "flare" part of the stream burst modules b048 and its family (src/effect/lib/flare): ten flat quads that
 * follow the screen position of the first target. Each quad is a rectangle round the projected point; its size grows
 * with its progress (0..0x4000), its corners wobble on two sines and it is shifted by a fraction of the point's
 * distance from the screen centre (a parallax). FxFlareWork is the part's work area (at +0xD2C of the burst's
 * controller, behind the stream work area at +0x30C), FxFlareScratch the per-frame scratch (the position and the ten
 * alphas) that the effect function builds on its stack.
 */
#ifndef EFFECT_LIB_FXFLARE_H
#define EFFECT_LIB_FXFLARE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFlareWork {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ s32 mask;      /* handle mask of the first target (the attachment mask), popped once per frame */
    /* 0x10 */ s32 side;
    /* 0x14 */ s32 mon;
    /* 0x18 */ s32 slot;      /* model slot of that monster */
    /* 0x1C */ u8 pad1c[0xC];
    /* 0x28 */ s32 phase_rate; /* how far the wobble phase moves per frame */
    /* 0x2C */ u8 pad2c[4];
    /* 0x30 */ s32 frame;     /* frames since the fade-in started */
    /* 0x34 */ s32 stage;     /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x38 */ f32 bias[10];  /* priority bias of every quad (added to the depth) */
    /* 0x60 */ f32 half_w;    /* half size of the quad that the corner points (pts) describe */
    /* 0x64 */ f32 half_h;
    /* 0x68 */ s32 fade_rate; /* step of the fade (0..0x4000) per frame */
    /* 0x6C */ f32 grow_x;    /* size of a quad at progress 0x4000 */
    /* 0x70 */ f32 grow_y;
    /* 0x74 */ s32 prog[10];  /* progress of every quad; a negative value has not started */
    /* 0x9C */ f32 wob_x;     /* amplitude of the sine wobble of the corners */
    /* 0xA0 */ f32 wob_y;
    /* 0xA4 */ s32 phase;     /* wobble phase */
    /* 0xA8 */ u8 col[3];
    /* 0xAB */ u8 alpha;      /* alpha at the current fade: alpha_max * fade / 0x4000 */
    /* 0xAC */ u8 alpha_max;
    /* 0xAD */ u8 padad[3];
    /* 0xB0 */ s32 fade;
} FxFlareWork; /* size 0xB4 */

/* The flare work area of z257 and z269: a count and a blend mode before the phase rate (everything from there on sits 8 bytes later). */
typedef struct FxFlareWorkC {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ s32 mask;
    /* 0x10 */ s32 side;
    /* 0x14 */ s32 mon;
    /* 0x18 */ s32 slot;
    /* 0x1C */ s32 count;
    /* 0x20 */ s32 blend;
    /* 0x24 */ u8 pad24[0xC];
    /* 0x30 */ s32 phase_rate;
    /* 0x34 */ u8 pad34[4];
    /* 0x38 */ s32 frame;
    /* 0x3C */ s32 stage;
    /* 0x40 */ f32 bias[10];
    /* 0x68 */ f32 half_w;
    /* 0x6C */ f32 half_h;
    /* 0x70 */ s32 fade_rate;
    /* 0x74 */ f32 grow_x;
    /* 0x78 */ f32 grow_y;
    /* 0x7C */ s32 prog[10];
    /* 0xA4 */ f32 wob_x;
    /* 0xA8 */ f32 wob_y;
    /* 0xAC */ s32 phase;
    /* 0xB0 */ u8 col[3];
    /* 0xB3 */ u8 alpha;
    /* 0xB4 */ u8 alpha_max;
    /* 0xB5 */ u8 padb5[3];
    /* 0xB8 */ s32 fade;
} FxFlareWorkC; /* size 0xBC */

/* FxProjSlot with 8 bytes behind the point (the original's frame has 4 more bytes there than the 0x14-byte slot). */
typedef struct FxProjSlot24 {
    f32 pre;
    Vec pos;
    f32 post[2];
} FxProjSlot24;

typedef struct FxFlareScratch {
    /* 0x00 */ Vec pos;       /* world position of the flares */
    /* 0x0C */ u8 alpha[10];
    /* 0x16 */ u8 pad16[0x90 - 0x16]; /* the effect function's local is 0x90 bytes (its frame says so); only the first 0x16 are used */
} FxFlareScratch;

static s32 fx_flare_init(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p1(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p2(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p4(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p5(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p6(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static s32 fx_flare_init_p7(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
static void fx_flare_draw(FxWaveHost230* host, FxFlareWork* w, FxFlareScratch* s);
static void fx_flare_draw_n1(FxWaveHost230* host, FxFlareWorkC* w, FxFlareScratch* s);

#endif /* EFFECT_LIB_FXFLARE_H */
