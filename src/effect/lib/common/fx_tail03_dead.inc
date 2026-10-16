/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body whose only new literal is 0.3: about twenty
 * pool-prefix modules (b018, b020, b021, b024, b029, b030, b046, b087, b089, b098, b101, b110, b121, b152, b153, b158,
 * b175, z061, ...) carry a lone 0.3 between their last body's literals and the `_unresolved` template block
 * (00FF00FF ...), which no function of the module loads. Nothing calls this function; the linker drops it, only the
 * pool entry stays.
 */
static void fx_tail03_dead(f32* k)
{
    *k = 0.3f;
}
