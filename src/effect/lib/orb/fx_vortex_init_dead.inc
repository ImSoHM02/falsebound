/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the vortex family's library start state, which the linker
 * stripped: b078, b106 and b164 carry 1.5, 1.1, 20, 8, 10, 150, 4, 2, 12, 16, 64 right after the common pool prefix,
 * whichever start values the module's own init uses (fx_vortex_init, _p1, _p2 are compiled after `_unresolved`; their
 * new literals end the pool). Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_vortex_init_dead(f32* k)
{
    k[0] = 1.5f;
    k[1] = 1.1f;
    k[2] = 20.0f;
    k[3] = 8.0f;
    k[4] = 10.0f;
    k[5] = 150.0f;
    k[6] = 4.0f;
    k[7] = 2.0f;
    k[8] = 12.0f;
    k[9] = 16.0f;
    k[10] = 64.0f;
}
