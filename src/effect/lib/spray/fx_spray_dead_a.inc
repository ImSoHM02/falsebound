/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of the spray modules (b004, b005, b016,
 * b088, b122): their retail pools carry 8.0, 20.0, 10.0, 16.0, 3.0 and 2.0 between fx_strip_quad's place and part
 * A's light literals, and no function of the module loads them (most likely the library's own part A start, whose
 * values the modules' starts replace). Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_spray_dead_a(f32* k)
{
    k[0] = 8.0f;
    k[1] = 20.0f;
    k[2] = 10.0f;
    k[3] = 16.0f;
    k[4] = 3.0f;
    k[5] = 2.0f;
}
