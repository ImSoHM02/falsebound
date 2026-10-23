/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped start state of b045's spark grid: the pool carries
 * 20, 16, 2, 48, 32, 10, 12, 4, 0.4 ahead of the grid bodies' own literals, a library copy of the grid start with other
 * values than b045's own (fx_gr45_init, compiled after _unresolved: 20, 12, 16, 48, 32, 6). Nothing calls this
 * function; the linker drops it.
 */
static void fx_gr45_init_dead(f32* k)
{
    k[0] = 20.0f;
    k[1] = 16.0f;
    k[2] = 2.0f;
    k[3] = 48.0f;
    k[4] = 32.0f;
    k[5] = 10.0f;
    k[6] = 12.0f;
    k[7] = 4.0f;
    k[8] = 0.4f;
}
