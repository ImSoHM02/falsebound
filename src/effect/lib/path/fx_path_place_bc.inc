/*
 * Positions of the sprites of rings B and C of a path stream. Ring B: 24 sprites round every corner of the path
 * (bpos[j]), each on a flattened shell whose radius grows with its progress; ring C: 10 sprites per ring B sprite
 * that stay behind where the ring B sprite was when the sprite (re)started (org_c) and drift out of it by their own
 * progress. The angle seeds elev_seed and turn_seed run on through both rings. Sprite size and alpha follow the
 * progress.
 */
static void fx_path_place_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc)
{
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 i;
    s32 j;
    s32 k;
    s32 cprog;
    s32 p;
    s32 fade_left;
    s32 c_alpha;
    f64 lift;
    f32 height;
    f32 radius;
    f32 pt_y;
    Vec pt;

    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 24; j++) {
            p = w->prog_b[i][j];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            height = w->b1 * (f32)p / 16384.0f;
            radius = w->b0 * (f32)p / 16384.0f;
            lift = __fabs(height * math_sin(elev_seed + 0x4000));
            radius = radius * math_sin(elev_seed);
            pt.x = radius * math_sin(turn_seed);
            pt.y = (f32)lift;
            pt.z = radius * math_sin(turn_seed + 0x4000);
            PSVECAdd(&pt, &w->bpos[i], &sc->pos_b[i][j]);
            fade_left = 0x4000 - p;
            sc->size_b[i][j] = w->b2 + (w->b3 * (f32)fade_left) / 16384.0f;
            if (p < 0x2000) {
                sc->alpha_b[i][j] = w->col_b[3];
            } else {
                sc->alpha_b[i][j] = w->col_b[3] * fade_left / 4096;
            }
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
    for (k = 0; k < ctl->nb; k++) {
        for (i = 0; i < 24; i++) {
            c_alpha = w->col_c[3];
            for (j = 0; j < 10; j++) {
                cprog = w->prog_c[k][i][j];
                if (cprog <= 0) {
                    cprog = 0;
                    w->live_c[k][i][j] = 0;
                } else if (cprog > 0x4000) {
                    cprog = 0x4000;
                }
                if (w->live_c[k][i][j] == 0) {
                    w->org_c[k][i][j] = sc->pos_b[k][i];
                    w->live_c[k][i][j] = 1;
                }
                radius = w->c0 + (w->c1 * (f32)cprog) / 16384.0f;
                pt_y = radius * math_sin(elev_seed + 0x4000);
                radius = radius * math_sin(elev_seed);
                pt.x = radius * math_sin(turn_seed);
                pt.y = pt_y;
                pt.z = radius * math_sin(turn_seed + 0x4000);
                PSVECAdd(&pt, &w->org_c[k][i][j], &sc->pos_c[k][i][j]);
                sc->size_c[k][i][j] = w->c2 + (w->c3 * (f32)cprog) / 16384.0f;
                if (cprog < 0x3000) {
                    sc->alpha_c[k][i][j] = c_alpha;
                } else {
                    sc->alpha_c[k][i][j] = c_alpha * (0x4000 - cprog) / 4096;
                }
                elev_seed += 0x2358;
                turn_seed += 0x5358;
            }
        }
    }
}
