/*
 * Places the nine stacked rings of the rite: ring j (17 points, a full turn in 16 steps) of radius
 * `radius_u` at the height base * progress * j / 8.
 */
static void fx_rite_u_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 t;
    s32 j;
    s32 k;
    s32 a;
    f32 r;
    f32 h;
    f32 y;

    t = w->prog_u;
    if (t > 0x4000) {
        t = 0x4000;
    }
    if (t < 0) {
        t = 0;
    }
    r = w->radius_u;
    h = (s->k24 * (f32)t) / 16384.0f;
    for (j = 0; j <= 8; j++) {
        y = h * (f32)j / 8.0f;
        for (k = 0; k <= 16; k++) {
            a = (k * 0x10000) / 16;
            s->ring_u[j][k].x = r * fn_800A99F4(a);
            s->ring_u[j][k].y = y;
            s->ring_u[j][k].z = r * fn_800A99F4(a + 0x4000);
        }
    }
}
