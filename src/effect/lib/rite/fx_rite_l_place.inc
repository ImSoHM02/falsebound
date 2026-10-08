/*
 * Places the nine points of the rite's guide line: point j lies j / 8 of the way along the line from the
 * centre (scaled by the progress of the line), i.e. at center + dir * progress * j / 8.
 */
static void fx_rite_l_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 t;
    s32 j;
    f32 fx;
    f32 fy;
    f32 fz;

    t = w->prog_l;
    if (t > 0x4000) {
        t = 0x4000;
    }
    if (t < 0) {
        t = 0;
    }
    fx = (s->dir.x * (f32)t) / 16384.0f;
    fy = (s->dir.y * (f32)t) / 16384.0f;
    fz = (s->dir.z * (f32)t) / 16384.0f;
    for (j = 0; j <= 8; j++) {
        s->line_l[j].x = fx * (f32)j * 0.125f;
        s->line_l[j].y = fy * (f32)j * 0.125f;
        s->line_l[j].z = fz * (f32)j * 0.125f;
        PSVECAdd(&w->center, &s->line_l[j], &s->line_l[j]);
    }
}
