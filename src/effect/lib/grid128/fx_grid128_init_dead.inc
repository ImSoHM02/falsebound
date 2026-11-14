/* Written this way to match the original build; see docs/hard-functions.md, fx_grid128_init_dead. */
static void fx_grid128_init_dead(f32* k)
{
    k[0] = 16.0f;
    k[1] = 2.0f;
    k[2] = 48.0f;
    k[3] = 32.0f;
    k[4] = 10.0f;
    k[5] = 12.0f;
    k[6] = 4.0f;
}
