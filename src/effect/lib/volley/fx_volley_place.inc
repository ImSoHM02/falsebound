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
    s32 progress;
    s32 tail_prog;
    s32 arc_ang;
    s32 i;
    f32 arc_rad;
    f32 arc_dip;

    n = w->count;
    for (i = 0; i < n; i++) {
        progress = w->hit[i];
        tail_prog = w->hit[i] - 0x4000;
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
        }
        if (tail_prog > 0x4000) {
            tail_prog = 0x4000;
        } else if (tail_prog <= 0) {
            tail_prog = 0;
        }
        sc->pos[i].x = 0.0f;
        sc->pos[i].y = sc->len[i] * (1.0f - math_sin(progress + 0x4000));
        sc->pos[i].z = 0.0f;
        arc_rad = w->arc_r * math_sin(progress * 2);
        arc_dip = w->arc_h * math_sin(progress * 2);
        arc_ang = i * 0x3832;
        off.x = arc_rad * math_sin(arc_ang);
        off.y = 0.0f;
        off.z = arc_rad * math_sin(arc_ang + 0x4000) - arc_dip;
        PSVECAdd(&off, &sc->pos[i], &sc->pos[i]);
        for (k = 0; k < 2; k++) {
            if (progress < 0x4000) {
                if (k == 0) {
                    sc->size[i][k] = w->size0;
                } else {
                    sc->size[i][k] = w->size1;
                }
            } else if (k == 0) {
                sc->size[i][k] = w->size0 * (1.0f + (w->grow * (f32)tail_prog) / 16384.0f);
            } else {
                sc->size[i][k] = w->size1 * (1.0f + (w->grow * (f32)tail_prog) / 16384.0f);
            }
            if (w->frame % 2 != 0) {
                sc->size[i][k] = sc->size[i][k] * w->flicker;
            }
            if (tail_prog < 0x3000) {
                sc->alpha_in[i][k] = w->col_in[3];
                sc->alpha_rim[i][k] = w->col_mid[3];
            } else {
                sc->alpha_in[i][k] = (w->col_in[3] * (0x4000 - tail_prog)) / 4096;
                sc->alpha_rim[i][k] = (w->col_mid[3] * (0x4000 - tail_prog)) / 4096;
            }
        }
    }
}
