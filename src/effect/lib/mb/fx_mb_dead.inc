/*
 * Stand-in (fakematch class, docs/hard-functions.md): the literals 12 and 1.4 sit in the pool of b096 between the
 * flare draw's and the `_unresolved` template's (no function of the module loads them). Nothing calls this function;
 * the linker drops it.
 */
static void fx_mb_dead(f32* k)
{
    k[0] = 12.0f;
    k[1] = 1.4f;
}
