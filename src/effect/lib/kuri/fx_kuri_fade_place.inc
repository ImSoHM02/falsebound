/*
 * Places Kuriboh's screen fade (z034, fn_12_4280): one ring of fx_slf_halo_place: the screen rectangle (320 x 240 at
 * the screen plane, z = -633) and the rectangle grown by f20 * w24 / 16384; the alpha is the colour alpha scaled by
 * the two levels w30 and w38.
 */
static void fx_kuri_fade_place(FxSlfCtl* unused, FxFadeWork* w, FxKuriFadeScratch* s)
{
    s32 i;
    u8 a;
    s32 p;
    f32 hw;
    f32 hh;
    f32 f;
    f32 x;
    f32 y;

    hw = 320.0f;
    hh = 240.0f;
    for (i = 0; i < 1; i++) {
        a = (w->col[3] * w->w30) / 16384;
        p = w->w24;
        if (p < 0) {
            p = 0;
        }
        x = hw;
        y = hh;
        s->screen[0].x = -hw;
        s->screen[0].y = y;
        s->screen[0].z = -633.0f;
        s->screen[1].x = x;
        s->screen[1].y = y;
        s->screen[1].z = -633.0f;
        s->screen[2].x = x;
        s->screen[2].y = -hh;
        s->screen[2].z = -633.0f;
        s->screen[3].x = -hw;
        s->screen[3].y = -hh;
        s->screen[3].z = -633.0f;
        f = (w->f20 * (f32)p) / 16384.0f;
        y += f;
        x += f;
        s->grown[0].x = -x;
        s->grown[0].y = y;
        s->grown[0].z = -633.0f;
        s->grown[1].x = x;
        s->grown[1].y = y;
        s->grown[1].z = -633.0f;
        s->grown[2].x = x;
        s->grown[2].y = -y;
        s->grown[2].z = -633.0f;
        s->grown[3].x = -x;
        s->grown[3].y = -y;
        s->grown[3].z = -633.0f;
        s->alpha = a * w->w38 / 16384;
    }
}
