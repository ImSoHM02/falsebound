/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * game/sin.c (0x800A99F4-0x800A9AB8): the game's fast sine,
 * math_sin. The 4 KB table it reads is defined in game/sin_table.c.
 *
 * Why two files: the function reaches the table through its own symbol
 * (lis/addi math_sin_table), not through the unit's pool anchor, and the table
 * sits behind this unit's float pool in .rodata (1.0, -1.0, 0.0, 0.0625, the
 * signed int-to-float double, then a double 0.0). With the table defined in
 * the same file, either the table comes first in .rodata (defined before the
 * function) or the compiler puts it in .data (referenced before its definition), and
 * the code addresses it through the pool anchor.
 */
#include <game/sin.h>

/* Fast table sine of a 16-bit angle (0x10000 a full turn, 0x4000 a right angle). */
f32 math_sin(s32 angle)
{
    s16 x = angle;
    f32 sign = 1.0f;
    s32 a = x;
    s32 frac, idx;
    f32 t0, t1, r;

    if (x < 0) {
        sign = -1.0f;
        a = -x;
    }
    if (a > 0x4000) {
        a = 0x8000 - a;
    }
    if ((a & 0x3FFF) == 0) {
        if (a == 0x4000) {
            return sign;
        }
        return 0.0f;
    }
    idx = a >> 4;
    frac = a & 0xF;
    t0 = math_sin_table[idx];
    t1 = math_sin_table[idx + 1];
    r = t0 * (f32) (16 - frac) + t1 * (f32) frac;
    return sign * r / 16.0f;
}

/*
 * Not referenced by the retail binary (the linker dropped it). Recreates the
 * double 0.0 that ends the unit's .rodata pool (0x80179278), 8 bytes that
 * nothing in main.dol loads. Without it the table would not land at
 * 0x80179280.
 * Written this way to match the original build; see docs/hard-functions.md, sin16_dead.
 */
s32 sin16_dead(f32 a)
{
    f64 zero = 0.0;

    if ((f64) a < zero) {
        return 0;
    }
    return 1;
}
