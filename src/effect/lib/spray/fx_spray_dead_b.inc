/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of the spray modules (b004, b005, b016,
 * b088, b122): their retail pools carry 30.0, 0.8, 12.0, 64.0 and 80.0 between fx_spray_a_draw48's 1.2 and part B's
 * light literals, and no function of the module loads them (most likely the library's own part B start, whose values
 * the modules' starts replace). Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_spray_dead_b(f32* k)
{
    k[0] = 30.0f;
    k[1] = 0.8f;
    k[2] = 12.0f;
    k[3] = 64.0f;
    k[4] = 80.0f;
}
