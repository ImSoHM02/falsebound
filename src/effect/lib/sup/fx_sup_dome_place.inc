/*
 * Places the dome of the support aura (z261, fn_41_1F64): 9 rows of 11 points; the dome's height is `dome_h` times the
 * sine of the dome counter (clamped to 0..0x4000), row i sits at the angle `dome - i * 0x800` (clamped) of that
 * quarter circle with the radius `dome_r` times its cosine. Then the two alpha values of the dome's colours.
 */
static void fx_sup_dome_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    f32 r0;
    f32 hh;
    f32 rr;
    f32 y;
    s32 i;
    s32 k;
    s32 j;
    s32 g;
    s32 a;

    g = w->dome;
    if (g < 0) {
        g = 0;
    } else if (g > 0x4000) {
        g = 0x4000;
    }
    r0 = w->dome_r;
    hh = w->dome_h * math_sin(g);
    for (i = 0; i <= 8; i++) {
        j = g - (i * 0x4000) / 8;
        if (j < 0) {
            j = 0;
        } else if (j > 0x4000) {
            j = 0x4000;
        }
        y = hh * math_sin(j);
        rr = r0 * math_sin(j + 0x4000);
        for (k = 0; k <= 10; k++) {
            a = (k * 0x10000) / 10;
            s->dome[i][k].x = rr * math_sin(a);
            s->dome[i][k].y = y;
            s->dome[i][k].z = rr * math_sin(a + 0x4000);
        }
    }
    s->doa[0] = w->ca[0] * w->level / 16384;
    s->doa[1] = w->ca[1] * w->level / 16384;
}
