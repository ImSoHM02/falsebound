/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the 128-mote grid's library start state, which the linker
 * stripped: b136 carries 16, 2, 48, 32, 10, 12, 4 right after the common pool prefix, the run of fx_grid_init_p7, while
 * its own fx_grid_init_p7 (same values) sits in .text right after `_unresolved` and so is compiled after it (b150
 * includes the real fx_grid_init_p7 uncalled at the top for the same run; b136 cannot, its own init has that name).
 * Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_grid128_init_dead(f32* k)
{
    k[0] = 16.0f;
    k[1] = 2.0f;
    k[2] = 48.0f;
    k[3] = 32.0f;
    k[4] = 10.0f;
    k[5] = 12.0f;
    k[6] = 4.0f;
}
