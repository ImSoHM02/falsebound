/*
 * Places the four screen halo rings (z163, z181): each ring is the screen rectangle (320 x 240 at the screen plane,
 * z = -633) and a rectangle grown by grow * progress / 16384; the ring's alpha is the colour alpha scaled by its level.
 */
static void fx_slf_halo_place(void* unused, FxSlfHalo* w, FxSlfHaloScratch* s)
{
    s32 i;
    s32 p;
    f32 hw;
    f32 hh;
    f32 f;
    f32 x;
    f32 y;

    hw = 320.0f;
    hh = 240.0f;
    for (i = 0; i < 4; i++) {
        p = w->prog[i];
        if (p < 0) {
            p = 0;
        }
        x = hw;
        y = hh;
        s->screen[i][0].x = -hw;
        s->screen[i][0].y = y;
        s->screen[i][0].z = -633.0f;
        s->screen[i][1].x = x;
        s->screen[i][1].y = y;
        s->screen[i][1].z = -633.0f;
        s->screen[i][2].x = x;
        s->screen[i][2].y = -hh;
        s->screen[i][2].z = -633.0f;
        s->screen[i][3].x = -hw;
        s->screen[i][3].y = -hh;
        s->screen[i][3].z = -633.0f;
        f = (w->grow * (f32)p) / 16384.0f;
        y += f;
        x += f;
        s->grown[i][0].x = -x;
        s->grown[i][0].y = y;
        s->grown[i][0].z = -633.0f;
        s->grown[i][1].x = x;
        s->grown[i][1].y = y;
        s->grown[i][1].z = -633.0f;
        s->grown[i][2].x = x;
        s->grown[i][2].y = -y;
        s->grown[i][2].z = -633.0f;
        s->grown[i][3].x = -x;
        s->grown[i][3].y = -y;
        s->grown[i][3].z = -633.0f;
        s->alpha[i] = (w->color.a * w->level[i]) / 16384;
    }
}
