/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Module b105 (src/effect/b105.c, src/effect/lib/wire_ball/): two parts in one work area at +0x30C of the controller:
 *  - the main part (B105Work, 0xC9C bytes): 64 streams of 49 points that run from the source to the target, wobbling
 *    on the way, and coil into a ball round the target once they arrive (fx_b105_streams_place / _draw). Then 12 x 16
 *    sparks rise in a cone over the target's foot point (fx_b105_sparks_place / _draw);
 *  - the particle swarm of src/effect/lib/particle_swarm (FxPartWork / FxB7PartInitWork at +0xC9C, started by
 *    fx_b7_part_init_b105), which runs until the stage leaves 0.
 * Not a file image (built by the start).
 */
#ifndef EFFECT_LIB_FXWIRE_BALL_H
#define EFFECT_LIB_FXWIRE_BALL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct B105Work {
    /* 0x000 */ GameTexBuf* tex[3];   /* 0: sparks (bank 4, 0x29); 1, 2: bank 4, 8 */
    /* 0x00C */ Vec target;           /* the controller's end point with y = 0, every frame */
    /* 0x018 */ u32 flags;
    /* 0x01C */ s32 frame;
    /* 0x020 */ s32 stage;            /* 1..4, pushed by the module's effect function */
    /* 0x024 */ s32 prog[64];         /* stream progress: 0..0x4000 flight, then the coil until 0x18000 */
    /* 0x124 */ u8 col[4];            /* stream colour; [3] fades from stage 2 */
    /* 0x128 */ f32 coil;             /* coil radius */
    /* 0x12C */ f32 k12c;
    /* 0x130 */ Vec org[64];          /* where each stream starts (the source while its progress is 0) */
    /* 0x430 */ s32 lag;              /* progress lag from one point of a stream to the next */
    /* 0x434 */ s32 rate;             /* stream progress per frame */
    /* 0x438 */ s32 sprog[16][32];    /* spark progress; rows 0..11, columns 0..15 used */
    /* 0xC38 */ u8 scol[4];           /* spark colour; [3] the maximum alpha */
    /* 0xC3C */ f32 sgrow;            /* spark size growth over the progress */
    /* 0xC40 */ f32 ssize;            /* spark base size (pulses with the angle) */
    /* 0xC44 */ f32 swob;             /* radius growth over the progress */
    /* 0xC48 */ f32 srad;             /* cone base radius */
    /* 0xC4C */ f32 shgt;             /* height reached at the end of the progress */
    /* 0xC50 */ s32 srate;            /* spark progress per frame */
    /* 0xC54 */ s32 sspin;            /* spark turn per frame */
    /* 0xC58 */ u8 padC58[0xC9C - 0xC58];
} B105Work;

/* The per-frame scratch of fx_b105_step (0xAD00 bytes; the step's frame is 0xAD20). */
typedef struct B105Scratch {
    /* 0x0000 */ Vec pts[64][49];      /* stream points */
    /* 0x9300 */ u8 pad9300[0xA040 - 0x9300];
    /* 0xA040 */ Vec spos[12][16];     /* spark positions */
    /* 0xA940 */ f32 ssize[12][16];
    /* 0xAC40 */ u8 salpha[12][16];
} B105Scratch;

/* The step calls its place and draw bodies before their definitions. */
static void fx_b105_streams_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s);
static void fx_b105_streams_draw(FxWaveCtl* ctl, B105Work* w, B105Scratch* s);
static void fx_b105_sparks_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s);
static void fx_b105_sparks_draw(FxWaveCtl* ctl, B105Work* w, B105Scratch* s);

#endif /* EFFECT_LIB_FXWIRE_BALL_H */
