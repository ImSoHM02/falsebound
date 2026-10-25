/*
 * Places the disc of every shot of the volley family in the shot's own frame (the aim matrix looks along the line to
 * the target): over the flight (progress 0..0x4000) the disc travels the shot's length along y as 1 - cos, swings
 * sideways by arc_r sin(2p) round a per-shot angle and rises by arc_h sin(2p); over the impact (0x4000..0x8000) both
 * rings widen by `grow` and fade out over the last quarter. On odd frames the rings are scaled by `flicker`.
 */
static void fx_volley_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc)
{
    Vec off;
    s32 n;
    s32 k;
    s32 p;
    s32 q;
    s32 a;
    s32 i;
    f32 r;
    f32 h;

    n = w->count;
    for (i = 0; i < n; i++) {
        p = w->hit[i];
        q = w->hit[i] - 0x4000;
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
        }
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
        }
        sc->pos[i].x = 0.0f;
        sc->pos[i].y = sc->len[i] * (1.0f - fn_800A99F4(p + 0x4000));
        sc->pos[i].z = 0.0f;
        r = w->arc_r * fn_800A99F4(p * 2);
        h = w->arc_h * fn_800A99F4(p * 2);
        a = i * 0x3832;
        off.x = r * fn_800A99F4(a);
        off.y = 0.0f;
        off.z = r * fn_800A99F4(a + 0x4000) - h;
        PSVECAdd(&off, &sc->pos[i], &sc->pos[i]);
        for (k = 0; k < 2; k++) {
            if (p < 0x4000) {
                if (k == 0) {
                    sc->size[i][k] = w->size0;
                } else {
                    sc->size[i][k] = w->size1;
                }
            } else if (k == 0) {
                sc->size[i][k] = w->size0 * (1.0f + (w->grow * (f32)q) / 16384.0f);
            } else {
                sc->size[i][k] = w->size1 * (1.0f + (w->grow * (f32)q) / 16384.0f);
            }
            if (w->frame % 2 != 0) {
                sc->size[i][k] = sc->size[i][k] * w->flicker;
            }
            if (q < 0x3000) {
                sc->alpha_in[i][k] = w->col_in[3];
                sc->alpha_rim[i][k] = w->col_mid[3];
            } else {
                sc->alpha_in[i][k] = (w->col_in[3] * (0x4000 - q)) / 4096;
                sc->alpha_rim[i][k] = (w->col_mid[3] * (0x4000 - q)) / 4096;
            }
        }
    }
}
