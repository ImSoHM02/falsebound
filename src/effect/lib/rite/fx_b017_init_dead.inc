/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of b017: the module's pool holds
 * 2.5 10 4 6 24 1.05 48 64 8 right after the pool prefix, ahead of fx_b017_update_a's 0.99f, and 2.5 has no reader in
 * the module. The run is the float-store order of b017's own first start (fx_b017_init_a, compiled after _unresolved):
 * size sag wlmax kl | ra_max rb_max amp rmax_w wamax_w wbmax_w | ka kb, 2 10 4 6 | 10 24 1.05 48 1 4 | 64 8, with
 * 2.5 for the size (the repeated 10 and 4 and the prefix's 1 leave no trace). So the stripped body is an earlier
 * start of the same work area (b022's fx_b022_init_dead is the same case). Nothing calls this copy; the linker
 * drops it, only the pool stays.
 */
static void fx_b017_init_dead(f32* out)
{
    out[0] = 2.5f;
    out[1] = 10.0f;
    out[2] = 4.0f;
    out[3] = 6.0f;
    out[4] = 24.0f;
    out[5] = 1.05f;
    out[6] = 48.0f;
    out[7] = 64.0f;
    out[8] = 8.0f;
}
