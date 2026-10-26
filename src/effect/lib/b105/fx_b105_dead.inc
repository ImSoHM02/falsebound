/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped start state of b105: the run of literals
 * 16, 12, 2, 6, 10, 40, 1.5, 43107, 8, 3, 16384, 4, 0.6, 0.3, 8192, 30838, 37238, 24, 20, 0.2 right after the common
 * pool prefix interleaves the values of five live functions (fx_b105_init, fx_b7_part_init_b105,
 * fx_b105_streams_place, fx_b105_sparks_place, fx_b105_sparks_draw) and holds two (24, 0.2) no live code reads, so it
 * belongs to a body the linker stripped. Nothing calls this copy; the linker drops it, only the pool stays.
 */
static void fx_b105_dead(f32* out)
{
    out[0] = 16.0f;
    out[1] = 12.0f;
    out[2] = 2.0f;
    out[3] = 6.0f;
    out[4] = 10.0f;
    out[5] = 40.0f;
    out[6] = 1.5f;
    out[7] = 43107.0f;
    out[8] = 8.0f;
    out[9] = 3.0f;
    out[10] = 16384.0f;
    out[11] = 4.0f;
    out[12] = 0.6f;
    out[13] = 0.3f;
    out[14] = 8192.0f;
    out[15] = 30838.0f;
    out[16] = 37238.0f;
    out[17] = 24.0f;
    out[18] = 20.0f;
    out[19] = 0.2f;
}
