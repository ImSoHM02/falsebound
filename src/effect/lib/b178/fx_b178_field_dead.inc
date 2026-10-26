/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the literals of a stripped body that b178's original
 * compiled between the spark draw and the field step: 1.2f, a 12-byte zero initialiser template (a Vec), then
 * 320, 240, 2.0, -320, -240 (the screen-quad corners and scale of a full-screen pass) at .rodata 0xC4..0xE4. A
 * function's initialiser templates are pooled when it is parsed and its literals when it is compiled, so 1.2f sits in
 * a function of its own ahead of the template. Nothing calls these functions; the linker drops them, only the pool
 * entries stay.
 */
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
