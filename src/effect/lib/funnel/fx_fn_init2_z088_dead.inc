/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped library start state of the funnel's second part
 * in z088: the retail pool carries 24, 16, 60, 1.3, 0.7, 32, 8, 48 after the path funnel update's literals and before
 * the orbs' 1.2, i.e. the run of fx_fn_init2_z088's mode-0 literals without its 30 (30 is new in the module's own
 * fx_fn_init2_z088, which is compiled after `_unresolved` and ends the pool). Same class as fx_fn_init2_dead.inc
 * (b078, b106). Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_fn_init2_z088_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 16.0f;
    k[2] = 60.0f;
    k[3] = 1.3f;
    k[4] = 0.7f;
    k[5] = 32.0f;
    k[6] = 8.0f;
    k[7] = 48.0f;
}
