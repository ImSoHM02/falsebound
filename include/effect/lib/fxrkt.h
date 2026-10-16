/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The rocket family (b120, b161, z175; src/effect/lib/rkt): pool steps of the self-contained "pool_head_a" modules
 * that b120 and z175 (Rocket Warrior's special attack) share with b161:
 *  - fx_rkt_tubes_step: elliptic tubes from a target's attachment point along the line to a second point (or along a
 *    fixed direction), FxRktTube;
 *  - fx_rkt_sparks_step: falling sparks drawn as short textured line strips, FxRktSpark.
 * Pool entries live in each module's work area (built by the module's start, not a file image).
 */
#ifndef EFFECT_LIB_FXRKT_H
#define EFFECT_LIB_FXRKT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Prim with three coloured, textured vertices and 8 bytes of tail (tag 0x60, vertex program 9 DB 9D B9 DB). */
typedef struct FxTri60 {
    GfxPrim hdr;
    FxVtx v[3];
    u8 pad[8];
} FxTri60;

/*
 * Pool entry of the tube effects (0x34 bytes), see src/effect/lib/rkt/fx_rkt_tubes_step.inc: an open tube of
 * 4 * nseg (clamped to 9) quads around the axis from attachment point `joint_a` of `target`, `len` long, with the
 * elliptic cross-section rad_x, rad_z.
 */
typedef struct FxRktTube {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: drawn twice, 0x02: axis along `dir` (else towards joint_b), 0x04: grows and shrinks over 4 frames */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8 nseg;     /* quarter-circle segments, clamped to 9 */
    /* 0x09 */ u8 joint_a;  /* attachment point of the tube's foot */
    /* 0x0A */ u8 joint_b;  /* attachment point the tube points at */
    /* 0x0B */ u8 pad0b;
    /* 0x0C */ s32 target;  /* target mask of fn_800ACE40 */
    /* 0x10 */ f32 rad_x;
    /* 0x14 */ f32 rad_z;
    /* 0x18 */ f32 len;
    /* 0x1C */ f32 vscroll; /* texture v offset on even lives (0 on odd ones) */
    /* 0x20 */ GXColor color_a; /* far end */
    /* 0x24 */ GXColor color_b; /* foot */
    /* 0x28 */ Vec dir;
} FxRktTube; /* size 0x34 */

/*
 * Pool entry of the falling sparks (0x20 bytes), see src/effect/lib/rkt/fx_rkt_sparks_step.inc. The line width of
 * the whole pool is the first entry's `width`.
 */
typedef struct FxRktSpark {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: bounces off the ground, 0x02: falls through it */
    /* 0x04 */ u8 width; /* line width (fn_800A0298) */
    /* 0x05 */ u8 grav;  /* vel.y -= grav / 100 per frame */
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec vel;
} FxRktSpark; /* size 0x20 */

/*
 * Pool entry of the homing prisms (0x24 bytes), see src/effect/lib/rkt/fx_rkt_hprisms_step.inc: a light prism whose
 * head flies to attachment point `joint` of `target` in `life` frames.
 */
typedef struct FxRktPrism {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02: starts twice the step behind the head, 0x40: no fade-out */
    /* 0x04 */ s32 target; /* target mask of fn_800ACE40 */
    /* 0x08 */ s32 joint;
    /* 0x0C */ f32 half;   /* half width of the cross */
    /* 0x10 */ GXColor c2; /* head end */
    /* 0x14 */ GXColor c1; /* tail end */
    /* 0x18 */ Vec head;
} FxRktPrism; /* size 0x24 */

/* The ten points of a prism (the cross and its axis at the foot, then at the head). */
typedef struct FxRktVec5 {
    Vec v[5];
} FxRktVec5;

typedef struct FxRktPrismPts {
    FxRktVec5 lo;
    FxRktVec5 hi;
} FxRktPrismPts;

static s32 fx_rkt_tubes_step(FxRktTube* t, GfxOT* ot, s32 count);
static s32 fx_rkt_sparks_step(FxRktSpark* s, GfxOT* ot, s32 count);
static s32 fx_rkt_hprisms_step(FxRktPrism* e, GfxOT* ot, s32 count);

#endif /* EFFECT_LIB_FXRKT_H */
