/*
 * Stand-in (fakematch class, docs/hard-functions.md, ruled 2026-10-27) for the literal of a stripped orbit-place
 * variant of the osb17 module (z269): its pool holds a lone 768.0f that no instruction loads, between
 * fx_orbit64_draw_r4's 0.0078125 and fx_cyls16_draw_r1's 0.125. In z257/z299 the same slot holds
 * fx_orbit16_place's amplitudes (1280, 512), so the 768 is inferred to be the one new amplitude of an uncalled
 * orbit-place body whose other literals were already pooled (no such body is known; lanes SL95, SL119).
 * Nothing calls this function; the linker drops it.
 */
static void fx_osb_orbit_dead(f32* k)
{
    k[0] = 768.0f;
}
