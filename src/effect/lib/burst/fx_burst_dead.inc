/* Written this way to match the original build; see docs/hard-functions.md, fx_burst_dead. */
static void fx_burst_dead(f32* k)
{
    k[0] = 0.3f;
    k[1] = 1.5f;
}
