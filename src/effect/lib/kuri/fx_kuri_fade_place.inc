/*
 * Places Kuriboh's screen fade (z034, fn_12_4280): one ring of fx_slf_halo_place: the screen rectangle (320 x 240 at
 * the screen plane, z = -633) and the rectangle grown by grow * grow_prog / 16384; the alpha is the colour alpha scaled
 * by the two levels level_a and level_b.
 */
static void fx_kuri_fade_place(FxSlfCtl* unused, FxFadeWork* w, FxKuriFadeScratch* s)
{
    s32 i;
    u8 base_alpha;
    s32 grow_prog;
    f32 half_w;
    f32 half_h;
    f32 grow;
    f32 x;
    f32 y;

    half_w = 320.0f;
    half_h = 240.0f;
    for (i = 0; i < 1; i++) {
        base_alpha = (w->col[3] * w->level_a) / 16384;
        grow_prog = w->grow_prog;
        if (grow_prog < 0) {
            grow_prog = 0;
        }
        x = half_w;
        y = half_h;
        s->screen[0].x = -half_w;
        s->screen[0].y = y;
        s->screen[0].z = -633.0f;
        s->screen[1].x = x;
        s->screen[1].y = y;
        s->screen[1].z = -633.0f;
        s->screen[2].x = x;
        s->screen[2].y = -half_h;
        s->screen[2].z = -633.0f;
        s->screen[3].x = -half_w;
        s->screen[3].y = -half_h;
        s->screen[3].z = -633.0f;
        grow = (w->grow * (f32)grow_prog) / 16384.0f;
        y += grow;
        x += grow;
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
        s->alpha = base_alpha * w->level_b / 16384;
    }
}
