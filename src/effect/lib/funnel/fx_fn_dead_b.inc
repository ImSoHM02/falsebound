/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stripped start state of the funnel library's second part:
 * b002 carries the literals 1.05, 24, 16, 60, 1.3, 0.7, 32, 8, 48 after fx_funnel_mesh_r1's 0.125 and before fx_shells2_place's literals
 * (b000, b172 and b173 have 1.05, 16, 40, 60, 1.3, 0.7, 32, 8, 48 there: 24 is already in their pool), whichever start
 * values the module's own inits (compiled after `_unresolved`) use. One store order serves both. Nothing calls this
 * function; the linker drops it.
 */
static void fx_fn_dead_b(f32* k)
{
    k[0] = 1.05f;
    k[1] = 24.0f;
    k[2] = 16.0f;
    k[3] = 40.0f;
    k[4] = 60.0f;
    k[5] = 1.3f;
    k[6] = 0.7f;
    k[7] = 32.0f;
    k[8] = 8.0f;
    k[9] = 48.0f;
}
