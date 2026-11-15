/*
 * Places the nine points of the rite's guide line: point j lies j / 8 of the way along the line from the
 * centre (scaled by the progress of the line), i.e. at center + dir * progress * j / 8.
 */
static void fx_rite_l_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 progress;
    s32 j;
    f32 span_x;
    f32 span_y;
    f32 span_z;

    progress = w->prog_l;
    if (progress > 0x4000) {
        progress = 0x4000;
    }
    if (progress < 0) {
        progress = 0;
    }
    span_x = (s->dir.x * (f32)progress) / 16384.0f;
    span_y = (s->dir.y * (f32)progress) / 16384.0f;
    span_z = (s->dir.z * (f32)progress) / 16384.0f;
    for (j = 0; j <= 8; j++) {
        s->line_l[j].x = span_x * (f32)j / 8.0f;
        s->line_l[j].y = span_y * (f32)j / 8.0f;
        s->line_l[j].z = span_z * (f32)j / 8.0f;
        PSVECAdd(&w->center, &s->line_l[j], &s->line_l[j]);
    }
}
