/*
 * Places the 128 impact sparks of the volley family as pairs of points (the head and a tail 0xD00 of progress
 * behind it) on a sphere round the spark's start point (reset to the target while the progress is 0 or less) whose
 * radius grows with the progress; the glow size is a base plus sin(progress) times a wobbling rate, the alpha fades
 * over the second half.
 */
static void fx_volley_sparks_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc)
{
    s32 i;
    s32 k;
    s32 p;
    s32 q;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 f;
    f32 r;
    f32 y;

    for (i = 0; i < 128; i++) {
        p = w->prog_m[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->start_m[i] = w->dst;
        }
        f = w->m2568 + w->m256c * fn_800A99F4(c);
        r = fn_800A99F4(p);
        r = r * f;
        sc->size_m[i] = w->m2564 + r;
        q = p;
        for (k = 0; k < 2; k++, q -= 0xD00) {
            r = (w->m2560 * (f32)q) / 16384.0f;
            if (q < 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            sc->pts_m[i][k].x = r * fn_800A99F4(b);
            sc->pts_m[i][k].y = y;
            sc->pts_m[i][k].z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&w->start_m[i], &sc->pts_m[i][k], &sc->pts_m[i][k]);
        }
        if (p < 0x2000) {
            sc->alpha_m[i] = w->col_m[3];
        } else {
            sc->alpha_m[i] = (w->col_m[3] * (0x4000 - p)) / 8192;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
