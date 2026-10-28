/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the literals of a stripped body between b178's step and its
 * orbit place: the original pool has 16384.0f and 0.0625f at 0xA0/0xA4, ahead of the orbit place's own 1000, 5000,
 * 1792, 336, 1536 (the place divides by 16384.0f, which reuses the first entry; nothing in the module loads 0.0625f).
 * The pair is the opening of the fx_ch125_mb_place shape (b179's fx_b179_shell_place: shell radii over 16384, ring steps
 * divided by 16), so the stripped body is probably b178's unused copy of the shell place.
 * Nothing calls this function; the linker drops it, only the pool entries stay.
 */
static void fx_b178_orbit_dead(f32* k)
{
    k[0] = 16384.0f;
    k[1] = 0.0625f;
}
