/*
 * Stand-in for the literals of library functions the linker stripped from
 * the modules that start their .rodata with the texture atlas table instead
 * of pool_prefix.inc (fakematch class, docs/hard-functions.md). Nothing calls
 * these functions; the linker drops them like the original's dead ones, only
 * the pool stays.
 *
 * Pool image after the atlas (offset, value): F0 16 zero words, 130 0.0f,
 * 138 0.5 (f64), 140 3.0 (f64), 148 pi/2, 4C -pi/2, 150 2.0f, 154 3.0f, 158 1.0f,
 * 160 (f64 2^52 + 2^31, the int-to-float conversion constant), 168 200.0f,
 * 16C 100.0f, 170 180.0f, 174 pi.
 */
#include "effect/lib/atlas_tbl.inc"
static void fxlib_pool_head_a(f32* out, s32 n, f32 x)
{
    f32 z[16] = { 0.0f };

    out[13] = fx_atlas_tbl.c[n][1];
    out[0] = z[n];
    out[1] = 0.0f;
    out[2] = fx_sqrtf(x);
    out[3] = 1.5707964f;
    out[4] = -1.5707964f;
    out[5] = 2.0f;
    out[6] = 3.0f;
    out[7] = 1.0f;
    out[8] = (f32)n;
}

static void fxlib_pool_head_a2(f32* out)
{
    out[9] = 200.0f;
    out[10] = 100.0f;
    out[11] = 180.0f;
    out[12] = 3.1415927f;
}
