/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * game/sin.c (0x800A99F4-0x800A9AB8): the game's fast sine,
 * math_sin. The 4 KB table it reads is defined in game/sin_table.c.
 *
 * The table is a unit of its own (docs/matching-notes.md,
 * "game/sin.c").
 */
#include <game/sin.h>

/* Fast table sine of a 16-bit angle (0x10000 a full turn, 0x4000 a right angle). */
f32 math_sin(s32 angle)
{
    s16 x = angle;
    f32 sign = 1.0f;
    s32 ang = x;
    s32 frac, idx;
    f32 t0, t1, val;

    if (x < 0) {
        sign = -1.0f;
        ang = -x;
    }
    if (ang > 0x4000) {
        ang = 0x8000 - ang;
    }
    if ((ang & 0x3FFF) == 0) {
        if (ang == 0x4000) {
            return sign;
        }
        return 0.0f;
    }
    idx = ang >> 4;
    frac = ang & 0xF;
    t0 = math_sin_table[idx];
    t1 = math_sin_table[idx + 1];
    val = t0 * (f32) (16 - frac) + t1 * (f32) frac;
    return sign * val / 16.0f;
}

/*
 * Placeholder for code of the original that the linker stripped: only its
 * double constant 0.0 (0x80179278) remains. Nothing calls it.
 * Matching shape: docs/hard-functions.md, sin16_dead.
 */
s32 sin16_dead(f32 a)
{
    f64 zero = 0.0;

    if ((f64) a < zero) {
        return 0;
    }
    return 1;
}
