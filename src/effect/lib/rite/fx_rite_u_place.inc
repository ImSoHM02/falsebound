/*
 * Places the nine stacked rings of the rite: ring j (17 points, a full turn in 16 steps) of radius
 * `radius_u` at the height base * progress * j / 8.
 */
static void fx_rite_u_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 progress;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 height;
    f32 ring_y;

    progress = w->prog_u;
    if (progress > 0x4000) {
        progress = 0x4000;
    }
    if (progress < 0) {
        progress = 0;
    }
    radius = w->radius_u;
    height = (s->height * (f32)progress) / 16384.0f;
    for (j = 0; j <= 8; j++) {
        ring_y = height * (f32)j / 8.0f;
        for (k = 0; k <= 16; k++) {
            angle = (k * 0x10000) / 16;
            s->ring_u[j][k].x = radius * math_sin(angle);
            s->ring_u[j][k].y = ring_y;
            s->ring_u[j][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
