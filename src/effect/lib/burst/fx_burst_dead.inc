/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of the burst modules (b091, b093, b147): their
 * retail pools carry 0.3 and 1.5 between part Q's light literals and the dual256 start's 12.0/8.0, and no function of
 * the module loads them. Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_burst_dead(f32* k)
{
    k[0] = 0.3f;
    k[1] = 1.5f;
}
