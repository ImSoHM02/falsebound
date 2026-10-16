/*
 * Places the disc of the healing aura (z273, fn_46_1468): five rings of 33 points on the ground round the target, radius
 * `radius + (j - 2) * step` scaled by the sine of the grow counter (clamped to 0..0x4000), and the alpha values of the
 * disc's two colours at the current alpha level (as fx_sup_disc_place with twice the points).
 */
static void fx_heal_disc_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    Vec v;
    f32 r;
    f32 y;
    s32 g;
    s32 j;
    s32 n;
    s32 k;
    s32 a;
    u8 a0;
    u8 a1;

    a0 = w->dc0[3] * w->level / 16384;
    a1 = w->dc1[3] * w->level / 16384;
    g = w->grow;
    if (g <= 0) {
        g = 0;
    } else if (g > 0x4000) {
        g = 0x4000;
    }
    y = 0.0f;
    for (j = 0, n = -2; j <= 4; j++, n++) {
        r = (w->radius + (f32)n * w->step) * fn_800A99F4(g);
        for (k = 0; k <= 32; k++) {
            a = (k * 0x10000) / 32;
            v.x = r * fn_800A99F4(a);
            v.y = y;
            v.z = r * fn_800A99F4(a + 0x4000);
            s->disc[j][k] = v;
        }
    }
    s->da[0] = a0;
    s->da[1] = a1;
}
