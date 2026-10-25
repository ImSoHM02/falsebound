/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the start state of the second-kind path stream library that
 * the linker stripped: z037 and z048 carry the literals 32, 4, 8, 16, 2, 2.5, 20 at the head of the pool (before
 * fx_path2_update's), whichever start values the module's own init (compiled after `_unresolved`) uses.
 * Nothing calls this function; the linker drops it.
 */
static void fx_path2_init_dead(f32* k)
{
    k[0] = 32.0f;
    k[1] = 4.0f;
    k[2] = 8.0f;
    k[3] = 16.0f;
    k[4] = 2.0f;
    k[5] = 2.5f;
    k[6] = 20.0f;
}
