/* Written this way to match the original build; see docs/hard-functions.md, fx_dp1b_init_dead. */
static void fx_dp1b_init_dead(f32* k)
{
    k[0] = 24.0f;
    k[1] = 0.8f;
    k[2] = 128.0f;
    k[3] = 64.0f;
    k[4] = 8.0f;
    k[5] = 3.0f;
}
