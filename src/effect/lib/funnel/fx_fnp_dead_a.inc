/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the start states of the path funnel library that the linker
 * stripped: z064, z154 and z068 carry the literals 1.5, 1.1, 5, 10, 20, 128, 4, 2, 3, 24, 64 in the pool before
 * fx_fnp_update's light descriptor, whichever start values the module's own init (compiled after `_unresolved`) uses.
 * Nothing calls this function; the linker drops it.
 */
static void fx_fnp_dead_a(f32* k)
{
    k[0] = 1.5f;
    k[1] = 1.1f;
    k[2] = 5.0f;
    k[3] = 10.0f;
    k[4] = 20.0f;
    k[5] = 128.0f;
    k[6] = 4.0f;
    k[7] = 2.0f;
    k[8] = 3.0f;
    k[9] = 24.0f;
    k[10] = 64.0f;
}
