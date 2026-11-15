/*
 * Places the wall of the healing aura (z273, fn_46_18FC): a ring of 17 points of radius `wall_r` on the ground, the alpha
 * values of the wall's two colours at the current alpha level, and the three heights of the wall's two rows (0, a half
 * and the whole of `wall_h` times the sine of the wall counter, clamped to 0..0x4000).
 */
static void fx_heal_wall_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f32 base_r;
    f32 height;
    f32 ring_y;
    s32 wall_c;
    s32 k;
    s32 angle;
    s32 i;

    wall_c = w->wall;
    if (wall_c < 0) {
        wall_c = 0;
    } else if (wall_c > 0x4000) {
        wall_c = 0x4000;
    }
    base_r = w->wall_r;
    ring_y = 0.0f;
    height = w->wall_h * math_sin(wall_c);
    for (k = 0; k <= 16; k++) {
        angle = (k * 0x10000) / 16;
        s->ring[k].x = base_r * math_sin(angle);
        s->ring[k].y = ring_y;
        s->ring[k].z = base_r * math_sin(angle + 0x4000);
    }
    s->wa[0] = w->ca[0] * w->level / 16384;
    s->wa[1] = w->ca[1] * w->level / 16384;
    for (i = 0; i < 3; i++) {
        s->h[i] = height * (f32)i / 2.0f;
    }
}
