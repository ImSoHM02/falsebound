/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the swirl family's library start state, which the linker
 * stripped: every swirl module (b037, b114, b116, b117, b118, b140, b142) carries the same run of start-value literals
 * 30, 2.5, 10, 6, 15, 4, 2, 5, 24, 16, 48, 32, 20, 8 (b117: 30, 2.5, 10, 8, 6, 15, ...) right after the common pool
 * prefix, whichever start values the module's own init uses; values its init does not use (6, 5 or 8) are in it too.
 * The module's own init is compiled after `_unresolved` (its new literals end the pool), so these literals belong to
 * a library default init that nothing calls. Nothing calls this function either; the linker drops it, only the pool
 * entries stay (docs/effect-lib.md, "Swirl family pool").
 */
static void fx_swirl_init_dead(f32* k)
{
    k[0] = 30.0f;
    k[1] = 2.5f;
    k[2] = 10.0f;
    k[3] = 6.0f;
    k[4] = 15.0f;
    k[5] = 4.0f;
    k[6] = 2.0f;
    k[7] = 5.0f;
    k[8] = 24.0f;
    k[9] = 16.0f;
    k[10] = 48.0f;
    k[11] = 32.0f;
    k[12] = 20.0f;
    k[13] = 8.0f;
}
