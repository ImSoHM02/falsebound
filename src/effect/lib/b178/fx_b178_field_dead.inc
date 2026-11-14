/* Written this way to match the original build; see docs/hard-functions.md, fx_b178_field_dead. */
static void fx_b178_field_dead_a(f32* k)
{
    k[0] = 1.2f;
}

static void fx_b178_field_dead_b(Vec* out, f32* k)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    *out = zero;
    k[1] = 320.0f;
    k[2] = 240.0f;
    k[3] = 2.0f;
    k[4] = -320.0f;
    k[5] = -240.0f;
}
