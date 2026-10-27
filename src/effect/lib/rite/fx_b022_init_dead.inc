/*
 * Stand-in (fakematch class, docs/hard-functions.md) for a stripped body of b022: the module's pool holds
 * 6 5 10 1280 12 1.05 4 8 32 3 64 16 right after the pool prefix, ahead of fx_b022_update's 2.0f, and 1280, 32 and 3
 * have no reader in the module. The run follows the float stores of b022's own start (fx_b022_init, compiled after
 * _unresolved) with other values: rmax_u kl rad_c spin_c | ra_d rb_d amp_d | r0_r r1_r w0_r w1_r rad_h k0_l k1_l,
 * the start's 2 4 6 2048 | 5 12 1.05 | 2 16 4 8 24 64 10 (two of the fourteen stores reuse a value already in the
 * pool and leave no trace). So the stripped body is an earlier start of the same work area. Nothing calls this
 * copy; the linker drops it, only the pool stays.
 */
static void fx_b022_init_dead(f32* out)
{
    out[0] = 6.0f;
    out[1] = 5.0f;
    out[2] = 10.0f;
    out[3] = 1280.0f;
    out[4] = 12.0f;
    out[5] = 1.05f;
    out[6] = 4.0f;
    out[7] = 8.0f;
    out[8] = 32.0f;
    out[9] = 3.0f;
    out[10] = 64.0f;
    out[11] = 16.0f;
}
