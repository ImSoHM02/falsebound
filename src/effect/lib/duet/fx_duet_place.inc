/*
 * Places the disc of every shot of the duet family in the shot's own frame: over the flight (progress 0..0x4000) the
 * disc travels the shot's length along y in proportion to the progress and dips by arc_h sin(2p); over the impact
 * (0x4000..0x8000) both rings widen by `grow` and fade out over the last quarter. On odd frames the rings are scaled by
 * `flicker`.
 */
static void fx_duet_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
{
    s32 n;
    s32 k;
    s32 p;
    s32 q;
    s32 i;
    f32 z;

    n = w->count;
    for (i = 0; i < n; i++) {
        q = w->hit[i] - 0x4000;
        p = w->hit[i];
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
        z = w->arc_h * fn_800A99F4(p * 2);
        sc->pos[i].x = 0.0f;
        sc->pos[i].y = ((f32)p * sc->len[i]) / 16384.0f;
        sc->pos[i].z = -z;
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
