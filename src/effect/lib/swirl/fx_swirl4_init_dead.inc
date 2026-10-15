/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the library start state of b117's swirl variant (FxSwirl4Work:
 * one more float at 0x48), which the linker stripped: b117's pool carries 30, 2.5, 10, 8, 6, 15, 4, 2, 5, 24, 16, 48,
 * 32, 20 right after the common pool prefix, the run of fx_swirl_init_dead.inc with the 8 of the extra float early.
 * The module's own init (fx_swirl_init_p4) is compiled after `_unresolved` (its new literals 3.5 and 0.8 end the pool).
 * Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_swirl4_init_dead(f32* k)
{
    k[0] = 30.0f;
    k[1] = 2.5f;
    k[2] = 10.0f;
    k[3] = 8.0f;
    k[4] = 6.0f;
    k[5] = 15.0f;
    k[6] = 4.0f;
    k[7] = 2.0f;
    k[8] = 5.0f;
    k[9] = 24.0f;
    k[10] = 16.0f;
    k[11] = 48.0f;
    k[12] = 32.0f;
    k[13] = 20.0f;
}
