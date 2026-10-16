/*
 * Places the disc of the support aura (z261, fn_41_1640): five rings of 17 points on the ground round the target,
 * radius `radius + (j - 2) * step`, all scaled by the sine of the grow counter (clamped to 0..0x4000), and the two
 * alpha values of the disc's colours at the current alpha level.
 */
static void fx_sup_disc_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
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
        for (k = 0; k <= 16; k++) {
            a = (k * 0x10000) / 16;
            v.x = r * fn_800A99F4(a);
            v.y = y;
            v.z = r * fn_800A99F4(a + 0x4000);
            s->disc[j][k] = v;
        }
    }
    s->da[0] = a0;
    s->da[1] = a1;
}
