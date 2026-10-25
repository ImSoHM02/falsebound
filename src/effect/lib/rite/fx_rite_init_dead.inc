/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped library start state of the rite effect: all five
 * rite modules (b046 b087 b089 b121 b175) carry 2.5, 6, 4, 10, 24, 1.05, 12, 2, 40, 5, 64 ahead of the update's light
 * template, the values of fx_rite_init with 5.0 in the helix widths and no 3.0 (each module's own start, compiled
 * after _unresolved, adds only its missing values). Nothing calls this function; the linker drops it.
 */
static void fx_rite_init_dead(f32* k)
{
    k[0] = 2.5f;
    k[1] = 6.0f;
    k[2] = 4.0f;
    k[3] = 10.0f;
    k[4] = 24.0f;
    k[5] = 1.05f;
    k[6] = 12.0f;
    k[7] = 2.0f;
    k[8] = 40.0f;
    k[9] = 5.0f;
    k[10] = 64.0f;
}
