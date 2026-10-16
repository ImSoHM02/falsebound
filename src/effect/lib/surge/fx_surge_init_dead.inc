/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the surge family's library start state, which the linker
 * stripped: b129 and b132 carry 12, 8, 3, 15, 2, 2.5, 0.2, 20, 10, 24, 1.2, 6, 1.5 right after the common pool prefix
 * (the run of fx_surge_init's part constants from rad1 on, with start values of the three pulse constants that are
 * already in the pool), whichever start values the module's own init uses. The modules' own inits (fx_surge_init,
 * fx_surge_init_p1) are compiled after `_unresolved`: their new literals (0.8, 5, and b129's 1.4) end the pool.
 * Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_surge_init_dead(f32* k)
{
    k[0] = 12.0f;
    k[1] = 8.0f;
    k[2] = 3.0f;
    k[3] = 15.0f;
    k[4] = 2.0f;
    k[5] = 2.5f;
    k[6] = 0.2f;
    k[7] = 20.0f;
    k[8] = 10.0f;
    k[9] = 24.0f;
    k[10] = 1.2f;
    k[11] = 6.0f;
    k[12] = 1.5f;
}
