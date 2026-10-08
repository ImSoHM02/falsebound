/*
 * Stand-in for the literals of the common effect library (fakematch class,
 * docs/hard-functions.md). 157 of the 233 modules start their .rodata with
 * the same 0x50 bytes of float constants that belong to library functions the
 * linker stripped (the live library functions of a module are real code, see
 * lib/*.inc, and reuse these entries). Nothing calls these functions; the
 * linker drops them like the original's dead ones, only the pool stays.
 *
 * Pool image (offset, value): 00 pi, 04 32768.0f, 08 (f64 2^52 + 2^31, the
 * int-to-float conversion constant), 10 633.0f, 14 640.0f, 18 480.0f, 1C 0.0f,
 * 20 pi/2, 24 -pi/2, 28 0.5f, 2C 100.0f, 30 0.5 (f64), 38 3.0 (f64), 40 1.0f,
 * 44 0.25f, 48 -633.0f, 4C 0.15f.
 */
static void fxlib_pool_dead_a(f32* out, s32 n)
{
    out[0] = 3.1415927f;
    out[1] = 32768.0f;
    out[2] = (f32)n;
}

static void fxlib_pool_dead_b(f32* out)
{
    out[0] = 633.0f;
    out[1] = 640.0f;
    out[2] = 480.0f;
    out[3] = 0.0f;
    out[4] = 1.5707964f;
    out[5] = -1.5707964f;
    out[6] = 0.5f;
    out[7] = 100.0f;
}

static void fxlib_pool_dead_c(f64* out)
{
    out[0] = 0.5;
    out[1] = 3.0;
}

static void fxlib_pool_dead_d(f32* out)
{
    out[0] = 1.0f;
    out[1] = 0.25f;
    out[2] = -633.0f;
    out[3] = 0.15f;
}
