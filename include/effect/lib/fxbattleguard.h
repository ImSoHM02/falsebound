/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Pool entries and work area of effect z008 (the special attack of Swamp Battleguard and Lava Battleguard): bodies in
 * src/effect/lib/battleguard/. They live in the module's work area (built by its start, not a file image).
 */
#ifndef EFFECT_LIB_FXBATTLEGUARD_H
#define EFFECT_LIB_FXBATTLEGUARD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb159.h>
#include <effect/lib/fxrocket.h>

/*
 * Pool entry of the ground cracks (0x20 bytes), see src/effect/lib/battleguard/fx_bgd_cracks_step.inc: a path through the
 * points (xs[k], 0.1, zs[k]). Each segment is drawn as three textured quads between camera-facing diamonds of half
 * size `size` at its two ends.
 */
typedef struct FxBgdCrack {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02: draw only as many segments as frames have passed, 0x40: no fade, 0x80: priority 1 */
    /* 0x04 */ u8 npts;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 dsize;
    /* 0x10 */ GXColor color_b; /* edge vertices */
    /* 0x14 */ GXColor color_a; /* middle vertices */
    /* 0x18 */ f32* FX_P32 xs;
    /* 0x1C */ f32* FX_P32 zs;
} FxBgdCrack; /* size 0x20 */

/*
 * Pool entry of the rising chips (0x28 bytes), see src/effect/lib/battleguard/fx_bgd_chips_step.inc: a textured flat quad that
 * rises by `vy` per frame and turns by `spin` degrees per frame about each axis.
 */
typedef struct FxBgdChip {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags;   /* 0x01: screen-copy flag on the prim */
    /* 0x04 */ u8 spin[3]; /* degrees per frame about x, y, z */
    /* 0x07 */ u8 shape;   /* 0, 1 slivers, 2..4 squares, 5..7 rectangles (texture 0x16, 0x17, 0x18 in turn) */
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 vy;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} FxBgdChip; /* size 0x28 */

/*
 * The screen fade at the end of effect z008 (4 bytes in its work area): after `delay` frames a black screen quad
 * fades out over `life_max` frames (alpha 0x80 / life_max * life).
 */
typedef struct FxBgdFade {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 pad3;
} FxBgdFade; /* size 0x4 */

static inline s16 fx_find_free_bgd_crack(FxBgdCrack* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_bgd_strip(FxStripB* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_bgd_chip(FxBgdChip* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

#endif /* EFFECT_LIB_FXBATTLEGUARD_H */
