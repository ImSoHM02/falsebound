/* Written this way to match the original build; see docs/hard-functions.md, pool_head_a. */
#include "effect/lib/atlas_tbl.inc"
static void fxlib_pool_head_a(f32* out, s32 n, f32 x)
{
    out[13] = fx_atlas_tbl.c[n][1];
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
