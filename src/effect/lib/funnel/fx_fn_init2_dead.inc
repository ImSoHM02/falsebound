/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the library start state of the funnel's second part as the
 * vortex modules had it, which the linker stripped: b078 and b106 carry 24, 3, 1.05, 40, 60, 1.3, 0.7, 32, 128, 48
 * after the vortex update's literals, the run of fx_fn_init2 with 32 stored before 128 and without its 30, 80 and 0.8
 * (those are new in the modules' own fx_fn_init2, which is compiled after `_unresolved`, and end the pool). b000's
 * fx_fn_dead_b.inc stores the same part in another order. Nothing calls this function; the linker drops it, only the
 * pool entries stay.
 */
static void fx_fn_init2_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 3.0f;
    k[2] = 1.05f;
    k[3] = 40.0f;
    k[4] = 60.0f;
    k[5] = 1.3f;
    k[6] = 0.7f;
    k[7] = 32.0f;
    k[8] = 128.0f;
    k[9] = 48.0f;
}
