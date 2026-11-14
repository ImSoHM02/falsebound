/* Written this way to match the original build; see docs/hard-functions.md, pool_prefix. */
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
