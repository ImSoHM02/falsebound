/*
 * Places the rising rings of the support aura (z261, fn_41_1AE4): ring i (0..7) is three circles of 17 points
 * (radius `rradius + (j - 1) * rstep`) at the height `rheight * (1 - progress / 0x4000)`, so each ring starts at the
 * top and sinks to the ground as its progress counter (clamped to 0..0x4000) runs; plus the two alpha values of the
 * rings' colours at the current alpha level.
 */
static void fx_sup_rings_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    Vec v;
    f32 r;
    f32 h;
    s32 a;
    s32 p;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    u8 a0;
    u8 a1;

    a0 = w->rc0[3] * w->level / 16384;
    a1 = w->rc1[3] * w->level / 16384;
    for (i = 0; i < 8; i++) {
        p = w->rprog[i];
        if (p <= 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        h = (w->rheight * (f32)(0x4000 - p)) / 16384.0f;
        for (j = 0, n = -1; j <= 2; j++, n++) {
            r = w->rradius + (f32)n * w->rstep;
            for (k = 0; k <= 16; k++) {
                a = (k * 0x10000) / 16;
                v.x = r * fn_800A99F4(a);
                v.y = h;
                v.z = r * fn_800A99F4(a + 0x4000);
                s->rings[i][j][k] = v;
            }
        }
    }
    s->ra[0] = a0;
    s->ra[1] = a1;
}
