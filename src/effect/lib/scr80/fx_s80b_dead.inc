/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of b027's sprite column (the s80b family):
 * b027's pool holds 12.0f and 1.5f between the last literal of fx_scr80_orbit_draw (0.0078125) and _unresolved's
 * initialiser templates, and no code of the module reads them. b028, the same scr80 beam without the s80b family, has
 * no such pair, so the stripped body belongs to the s80b family (b027 is its only user, so its real code leaves no
 * other trace). Nothing calls this copy; the linker drops it, only the pool stays.
 */
static void fx_s80b_dead(f32* out)
{
    out[0] = 12.0f;
    out[1] = 1.5f;
}
