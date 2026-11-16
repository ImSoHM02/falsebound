/*
 * Positions of the sprites of rings B, C and D of a path stream of the second kind. Ring B: 18 sprites round every
 * corner of the path (bpos[j]), each on a flattened shell whose radius grows with its progress; ring C: six sprites per
 * ring B sprite that stay behind where the ring B sprite was when the sprite (re)started (org_c) and drift out of it
 * by their own progress; ring D: a glint on every ring C sprite, lifted by 15 sin(progress). The angle seeds elev_seed
 * and turn_seed run on through rings B and C. Sprite size and alpha follow the progress.
 */
static void fx_path3_place_bc(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc)
{
    s32 i;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 j;
    s32 k;
    s32 p;
    s32 cprog;
    s32 c_alpha;
    f32 height;
    f32 radius;
    f32 c_rad;
    f32 pt_y;
    f32 pt_xz;
    f64 lift;
    Vec pt;

    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            p = w->prog_b[j][k];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            height = w->b_lift * (f32)p / 16384.0f;
            radius = w->b_radius * (f32)p / 16384.0f;
            lift = __fabs(height * math_sin(elev_seed + 0x4000));
            pt_xz = radius * math_sin(elev_seed);
            pt.x = pt_xz * math_sin(turn_seed);
            pt.y = (f32)lift;
            pt.z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&pt, &w->bpos[j], &sc->pos_b[j][k]);
            sc->size_b[j][k] = w->b_size + (w->b_size_grow * (f32)p) / 16384.0f;
            if (p < 0x2000) {
                sc->alpha_b[j][k] = w->col_b[3];
            } else {
                sc->alpha_b[j][k] = w->col_b[3] * (0x4000 - p) / 8192;
            }
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            c_alpha = w->col_c[3];
            for (i = 0; i < 6; i++) {
                cprog = w->prog_c[j][k][i];
                if (cprog <= 0) {
                    cprog = 0;
                    w->live_c[j][k][i] = 0;
                } else if (cprog > 0x4000) {
                    cprog = 0x4000;
                }
                if (w->live_c[j][k][i] == 0) {
                    w->org_c[j][k][i] = sc->pos_b[j][k];
                    w->live_c[j][k][i] = 1;
                }
                c_rad = w->c_radius + (w->c_radius_grow * (f32)cprog) / 16384.0f;
                pt_y = c_rad * math_sin(elev_seed + 0x4000);
                c_rad = c_rad * math_sin(elev_seed);
                pt.x = c_rad * math_sin(turn_seed);
                pt.y = pt_y;
                pt.z = c_rad * math_sin(turn_seed + 0x4000);
                PSVECAdd(&pt, &w->org_c[j][k][i], &sc->pos_c[j][k][i]);
                sc->size_c[j][k][i] = w->c_size + (w->c_size_grow * (f32)cprog) / 16384.0f;
                if (cprog < 0x2000) {
                    sc->alpha_c[j][k][i] = c_alpha;
                } else {
                    sc->alpha_c[j][k][i] = c_alpha * (0x4000 - cprog) / 8192;
                }
                elev_seed += 0x2358;
                turn_seed += 0x5358;
                sc->pos_d[j][k][i] = sc->pos_c[j][k][i];
                sc->pos_d[j][k][i].y = sc->pos_d[j][k][i].y + 15.0f * math_sin(cprog);
                sc->size_d[j][k][i] = w->glint_size + (w->glint_size_grow * (f32)cprog) / 16384.0f;
                if (cprog < 0x2000) {
                    sc->alpha_d[j][k][i] = w->col_d[3];
                } else {
                    sc->alpha_d[j][k][i] = w->col_d[3] * (0x4000 - cprog) / 8192;
                }
            }
        }
    }
}
