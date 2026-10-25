/*
 * Stand-in for the literals of a stripped start of the 48-particle trail family (b084, b119; fakematch class,
 * docs/hard-functions.md). Both modules open their pool after the pool prefix with 16, 12, 8, 3, 24, 128, 64: the
 * module start's own store order (radius, ring_r0, ring_r2, ring_r1, spark_r0, tex_w, tex_h) with a ring radius of
 * 12 and a ring wobble of 3, which neither module's own start uses (theirs are 10 and 2, pooled after _unresolved).
 * Nothing calls this; the linker drops it, only the pool stays.
 */
static void fx_tr48_init_dead(f32* out)
{
    out[0] = 16.0f;
    out[1] = 12.0f;
    out[2] = 8.0f;
    out[3] = 3.0f;
    out[4] = 24.0f;
    out[5] = 0.5f;
    out[6] = 0.0f;
    out[7] = 128.0f;
    out[8] = 64.0f;
}
