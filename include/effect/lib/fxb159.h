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
    /* 0x04 */ f32 k4;       /* set to 1 by the start, not read by the step */
    /* 0x08 */ f32 size;      /* half size of the square at each end */
    /* 0x0C */ GXColor color_b; /* edge vertices */
    /* 0x10 */ GXColor color_a; /* middle vertices */
    /* 0x14 */ Vec a;
    /* 0x20 */ Vec b;
} FxB159Bridge; /* size 0x2C */

static inline s16 fx_find_free_stripb(FxStripB* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_b159_bridge(FxB159Bridge* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * The work area of b159 (the whole effect state; cleared at the start, built at run time). The pools are stepped every
 * frame by the library steps; the spawns are in the module's _unresolved.
 */
typedef struct B159Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;       /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;       /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;        /* -1 or 1 by the side the target stands on */
    /* 0x0010 */ GameTexBuf* tex[6];
    /* 0x0028 */ FxHist hist[20];  /* history of the spline */
    /* 0x0168 */ FxRibbon2 rb[2];  /* only the first is used */
    /* 0x01F8 */ FxDebris debris[100];
    /* 0x1648 */ FxDisc discs[3];
    /* 0x1708 */ FxRing rings[4];
    /* 0x1868 */ FxBeam beams[8];
    /* 0x1A88 */ FxB159Bridge bridges[20];
    /* 0x1DF8 */ FxStripB strips[20];
    /* 0x2208 */ Vec pts[20];      /* the line of points from the source towards the target */
    /* 0x22F8 */ FxLoop loops[20];   /* the start searches 23 entries (an original slip; at most 20 are ever used) */
    /* 0x2938 */ FxCamShake shake;
    /* 0x295C */ FxBurst burst;
    /* 0x3C54 */ FxLight light;
    /* 0x3C78 */ u8 noise[256];
} B159Work; /* size 0x3D78 */

static s32 fx_strips_step_b159(FxStripB* strip, GfxOT* ot, s32 count);
static s32 fx_b159_bridges_step(FxB159Bridge* e, GfxOT* ot, s32 count);

#endif /* EFFECT_LIB_FXB159_H */
