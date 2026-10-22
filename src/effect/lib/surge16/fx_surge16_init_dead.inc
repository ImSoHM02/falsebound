/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the rest of the stripped library start state of z151's surge:
 * the pool carries the module init's literals (from the library copy included above it) followed by 6.0, which no
 * surge16 init stores (the b123 family's fx_surge_init stores 6.0 as k98). Nothing calls this function; the linker
 * drops it.
 */
static void fx_surge16_init_dead(f32* k)
{
    k[0] = 6.0f;
}
