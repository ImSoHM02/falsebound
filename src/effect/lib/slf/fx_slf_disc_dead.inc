/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped Slifer library body between the discs draw and
 * the halo place: z163, z181 and z271 all carry 64.0f right before the halo's 320/240 (z181's own start uses 200 there
 * and z271 has no halo at all), so the literal comes from neither the module's own start nor a live body. Nothing calls
 * this function; the linker drops it.
 */
static void fx_slf_disc_dead(f32* k)
{
    k[0] = 64.0f;
}
