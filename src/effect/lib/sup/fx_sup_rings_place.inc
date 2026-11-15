/*
 * Places the rising rings of the support aura (z261, fn_41_1AE4): ring i (0..7) is three circles of 17 points
 * (radius `rradius + (j - 1) * rstep`) at the height `rheight * (1 - progress / 0x4000)`, so each ring starts at the
 * top and sinks to the ground as its progress counter (clamped to 0..0x4000) runs; plus the two alpha values of the
 * rings' colours at the current alpha level.
 */
static void fx_sup_rings_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    Vec pt;
    f32 radius;
    f32 height;
    s32 angle;
    s32 progress;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    u8 alpha0;
    u8 alpha1;

    alpha0 = w->rc0[3] * w->level / 16384;
    alpha1 = w->rc1[3] * w->level / 16384;
    for (i = 0; i < 8; i++) {
        progress = w->rprog[i];
        if (progress <= 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        height = (w->rheight * (f32)(0x4000 - progress)) / 16384.0f;
        for (j = 0, n = -1; j <= 2; j++, n++) {
            radius = w->rradius + (f32)n * w->rstep;
            for (k = 0; k <= 16; k++) {
                angle = (k * 0x10000) / 16;
                pt.x = radius * math_sin(angle);
                pt.y = height;
                pt.z = radius * math_sin(angle + 0x4000);
                s->rings[i][j][k] = pt;
            }
        }
    }
    s->ra[0] = alpha0;
    s->ra[1] = alpha1;
}
