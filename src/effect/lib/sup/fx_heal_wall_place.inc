/*
 * Places the wall of the healing aura (z273, fn_46_18FC): a ring of 17 points of radius `wall_r` on the ground, the alpha
 * values of the wall's two colours at the current alpha level, and the three heights of the wall's two rows (0, a half
 * and the whole of `wall_h` times the sine of the wall counter, clamped to 0..0x4000).
 */
static void fx_heal_wall_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f32 r0;
    f32 hh;
    f32 y;
    s32 g;
    s32 k;
    s32 a;
    s32 i;

    g = w->wall;
    if (g < 0) {
        g = 0;
    } else if (g > 0x4000) {
        g = 0x4000;
    }
    r0 = w->wall_r;
    y = 0.0f;
    hh = w->wall_h * fn_800A99F4(g);
    for (k = 0; k <= 16; k++) {
        a = (k * 0x10000) / 16;
        s->ring[k].x = r0 * fn_800A99F4(a);
        s->ring[k].y = y;
        s->ring[k].z = r0 * fn_800A99F4(a + 0x4000);
    }
    s->wa[0] = w->ca[0] * w->level / 16384;
    s->wa[1] = w->ca[1] * w->level / 16384;
    for (i = 0; i < 3; i++) {
        s->h[i] = hh * (f32)i / 2.0f;
    }
}
