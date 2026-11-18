/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Pool entries of effect b177's own steps (src/effect/lib/obelisk_summon/). They live in the module's work area (built by its
 * start, not a file image).
 */
#ifndef EFFECT_LIB_FXOBELISK_SUMMON_H
#define EFFECT_LIB_FXOBELISK_SUMMON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxlib.h>

/*
 * Pool entry of the screen squares (0x30 bytes), see src/effect/lib/obelisk_summon/fx_b177_squares_step.inc: a turning square
 * in screen coordinates (`pos` from the top left corner, 640 x 480) of half diagonal 2 * size.
 */
typedef struct FxB177Square {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: texture 0 and blend mode 1 (else texture 0x3A, mode 0), 0x40: no fade */
    /* 0x04 */ GXColor color;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 dsize;
    /* 0x10 */ f32 ang;  /* degrees */
    /* 0x14 */ f32 dang;
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec vel;
} FxB177Square; /* size 0x30 */

/* Pool entry of the model zoom blurs (0x14 bytes), see src/effect/lib/obelisk_summon/fx_b177_zoom_step.inc. */
typedef struct FxB177Zoom {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: `target` is a model slot (else a handle mask), 0x02: screen-copy flag, 0x04: doubled, priority 0x14 */
    /* 0x04 */ u8 count; /* layers */
    /* 0x05 */ u8 blend;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ s32 target;
    /* 0x0C */ f32 step; /* texture window shrink per layer */
    /* 0x10 */ GXColor color;
} FxB177Zoom; /* size 0x14 */

/* Pool entry of the turning tiles (0x34 bytes), see src/effect/lib/obelisk_summon/fx_b177_tiles_step.inc. */
typedef struct FxB177Tile {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: texture 0 / blend 1, 0x02: screen-copy flag, 0x40: no fade, 0x80: priority 1 */
    /* 0x04 */ s32 move;  /* frames during which the tile moves (eased) */
    /* 0x08 */ GXColor color;
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 dsize;
    /* 0x14 */ f32 ang;   /* degrees */
    /* 0x18 */ f32 dang;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
} FxB177Tile; /* size 0x34 */

/* Pool entry of the shell pieces (0x44 bytes), see src/effect/lib/obelisk_summon/fx_b177_shells_step.inc. */
typedef struct FxB177Shell {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 screen copy, 0x02 texture along u, 0x04 fade in, 0x08 alpha graded down the bands, 0x40 no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color_b; /* vertices 1 and 2 */
    /* 0x0C */ GXColor color_a; /* vertices 0 and 3 */
    /* 0x10 */ u8 nseg;  /* steps of the quarter circle (at most 9) */
    /* 0x11 */ u8 nband; /* bands drawn */
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ f32 radius;
    /* 0x18 */ f32 half;
    /* 0x1C */ f32 v;
    /* 0x20 */ f32 v_span;
    /* 0x24 */ f32 dv;
    /* 0x28 */ f32 spin; /* degrees about y */
    /* 0x2C */ Vec pos;
    /* 0x38 */ Vec rot;
} FxB177Shell; /* size 0x44 */

/* Free-slot searches of b177's _unresolved (inlined in the original; the index is an s16). */
static inline s16 fx_find_free_b177_tile(FxB177Tile* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_b177_square(FxB177Square* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

#endif /* EFFECT_LIB_FXOBELISK_SUMMON_H */
