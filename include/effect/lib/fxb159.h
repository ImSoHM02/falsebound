/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Pool entries of effect b159's own steps (src/effect/lib/strip/fx_strips_step_b159.inc). They live in the module's
 * work area (built by its start, not a file image).
 */
#ifndef EFFECT_LIB_FXB159_H
#define EFFECT_LIB_FXB159_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* FxStrip without its texture pointer (0x34 bytes): the step uses texture id 0x2D for every strip. */
typedef struct FxStripB {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag, 0x02: half the texture's v range, 0x40: no fade-out */
    /* 0x04 */ u8 nseg;
    /* 0x05 */ u8 seed;  /* start index into the segment table */
    /* 0x06 */ u8 pad6;
    /* 0x07 */ u8 variant; /* 0 = whole texture, 1..14 = atlas cell */
    /* 0x08 */ u8* FX_P32 table;  /* 6 bytes per segment */
    /* 0x0C */ f32 scale_a;
    /* 0x10 */ f32 scale_b;
    /* 0x14 */ f32 half;
    /* 0x18 */ GXColor color;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec rot;
} FxStripB; /* size 0x34 */

/* Pool entry of the bridges (0x2C bytes), see src/effect/lib/strip/fx_b159_bridges_step.inc. */
typedef struct FxB159Bridge {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x40: no fade, 0x80: priority 1 */
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ f32 size;      /* half size of the square at each end */
    /* 0x0C */ GXColor color_b; /* edge vertices */
    /* 0x10 */ GXColor color_a; /* middle vertices */
    /* 0x14 */ Vec a;
    /* 0x20 */ Vec b;
} FxB159Bridge; /* size 0x2C */

static s32 fx_strips_step_b159(FxStripB* strip, GfxOT* ot, s32 count);
static s32 fx_b159_bridges_step(FxB159Bridge* e, GfxOT* ot, s32 count);

#endif /* EFFECT_LIB_FXB159_H */
