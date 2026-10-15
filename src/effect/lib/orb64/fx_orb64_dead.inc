/*
 * Stand-in (fakematch class, docs/hard-functions.md): z276 and z278 carry the literals 2.0, -100.0, 320.0, 240.0 and
 * 16384.0 between fx_orbs64_draw_b's and the `_unresolved` template block (no function of either module loads them), so
 * the original had a library body here that the linker stripped. Nothing calls this function; the linker drops it.
 */
static void fx_orb64_dead(f32* k)
{
    k[0] = 2.0f;
    k[1] = -100.0f;
    k[2] = 320.0f;
    k[3] = 240.0f;
    k[4] = 16384.0f;
}
