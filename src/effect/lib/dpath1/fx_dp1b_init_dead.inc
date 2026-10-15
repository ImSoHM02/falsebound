/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stripped library start state of the second double-path
 * state (the two 128-mote clouds, FxDP1bWork): b141 and b150 carry the literals 24, 0.8, 128, 64, 8, 3 (b141: 24, 0.8,
 * 64, 8, its pool has 128 and 3 already) before fx_dp1b_place's literals, whichever start values the module's own
 * fx_dp1b_init / _p1 (compiled after `_unresolved`) uses. Nothing calls this function; the linker drops it.
 */
static void fx_dp1b_init_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 0.8f;
    k[2] = 128.0f;
    k[3] = 64.0f;
    k[4] = 8.0f;
    k[5] = 3.0f;
}
