/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Pool entries of effect z168 (the special attack of the three Harpie Ladies): bodies in src/effect/lib/harpie/. They
 * live in the module's work area (built by its start, not a file image).
 */
#ifndef EFFECT_LIB_FXHARPIE_H
#define EFFECT_LIB_FXHARPIE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrocket.h>

/*
 * Pool entry of the homing prisms of z168 (0x1C bytes), see src/effect/lib/harpie/fx_hrp_hprisms_step.inc: FxRktPrism
 * without the target; the head flies to a point the caller passes.
 */
typedef struct FxHrpPrism {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02: starts twice the step behind the head, 0x40: no fade-out */
    /* 0x04 */ f32 half;   /* half width of the cross */
    /* 0x08 */ GXColor c2; /* head end */
    /* 0x0C */ GXColor c1; /* tail end */
    /* 0x10 */ Vec head;
} FxHrpPrism; /* size 0x1C */

/* The ten points of a prism (the cross and its axis at the foot, then at the head). */
typedef struct FxHrpVec5 {
    Vec v[5];
} FxHrpVec5;

typedef struct FxHrpPrismPts {
    FxHrpVec5 lo;
    FxHrpVec5 hi;
} FxHrpPrismPts;

/* Pool entry of the glows of z168 (0x14 bytes), see src/effect/lib/harpie/fx_hrp_glows_step.inc. */
typedef struct FxHrpGlow {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x40: no fade-out, 0x80: priority 0 */
    /* 0x04 */ f32 size; /* largest half size, reached at half the life */
    /* 0x08 */ Vec pos;
} FxHrpGlow; /* size 0x14 */

/*
 * Pool entry of the light bars of z168 (0x2C bytes), see src/effect/lib/harpie/fx_hrp_prisms_step.inc: FxPrism with a
 * float the step does not read at +4 (the start writes 1.0 there) where FxPrism has its priority.
 */
typedef struct FxHrpBar {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 half;  /* half width of the cross section */
    /* 0x0C */ GXColor c2; /* colour of the far vertices */
    /* 0x10 */ GXColor c1; /* colour of the near vertices */
    /* 0x14 */ Vec start;
    /* 0x20 */ Vec end;
} FxHrpBar; /* size 0x2C */

static inline s16 fx_find_free_hrp_bar(FxHrpBar* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_hrp_prism(FxHrpPrism* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_hrp_glow(FxHrpGlow* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

#endif /* EFFECT_LIB_FXHARPIE_H */
