/*
 * Places the four screen halo rings (z163, z181): each ring is the screen rectangle (320 x 240 at the screen plane,
 * z = -633) and a rectangle grown by grow * progress / 16384; the ring's alpha is the colour alpha scaled by its level.
 */
static void fx_slf_halo_place(void* unused, FxSlfHalo* w, FxSlfHaloScratch* s)
{
    s32 i;
    s32 progress;
    f32 half_w;
    f32 half_h;
    f32 grow_by;
    f32 grown_x;
    f32 grown_y;

    half_w = 320.0f;
    half_h = 240.0f;
    for (i = 0; i < 4; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        }
        grown_x = half_w;
        grown_y = half_h;
        s->screen[i][0].x = -half_w;
        s->screen[i][0].y = grown_y;
        s->screen[i][0].z = -633.0f;
        s->screen[i][1].x = grown_x;
        s->screen[i][1].y = grown_y;
        s->screen[i][1].z = -633.0f;
        s->screen[i][2].x = grown_x;
        s->screen[i][2].y = -half_h;
        s->screen[i][2].z = -633.0f;
        s->screen[i][3].x = -half_w;
        s->screen[i][3].y = -half_h;
        s->screen[i][3].z = -633.0f;
        grow_by = (w->grow * (f32)progress) / 16384.0f;
        grown_y += grow_by;
        grown_x += grow_by;
        s->grown[i][0].x = -grown_x;
        s->grown[i][0].y = grown_y;
        s->grown[i][0].z = -633.0f;
        s->grown[i][1].x = grown_x;
        s->grown[i][1].y = grown_y;
        s->grown[i][1].z = -633.0f;
        s->grown[i][2].x = grown_x;
        s->grown[i][2].y = -grown_y;
        s->grown[i][2].z = -633.0f;
        s->grown[i][3].x = -grown_x;
        s->grown[i][3].y = -grown_y;
        s->grown[i][3].z = -633.0f;
        s->alpha[i] = (w->color.a * w->level[i]) / 16384;
    }
}
