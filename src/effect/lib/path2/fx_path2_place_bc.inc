/*
 * Positions of the sprites of rings B, C and D of a path stream of the second kind. Ring B: 18 sprites round every
 * corner of the path (bpos[j]), each on a flattened shell whose radius grows with its progress; ring C: six sprites per
 * ring B sprite that stay behind where the ring B sprite was when the sprite (re)started (org_c) and drift out of it
 * by their own progress; ring D: a glint on every ring C sprite, lifted by 15 sin(progress). The angle seeds a and b
 * run on through rings B and C. Sprite size and alpha follow the progress.
 */
static void fx_path2_place_bc(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc)
{
    s32 i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 j;
    s32 k;
    s32 progress;
    s32 progress_c;
    s32 base_alpha;
    f32 lift_r;
    f32 radius;
    f32 ring_r;
    f32 lift;
    f32 flat;
    f64 lift_abs;
    Vec pt;

    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            progress = w->prog_b[j][k];
            if (progress < 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            lift_r = w->b_lift * (f32)progress / 16384.0f;
            radius = w->b_radius * (f32)progress / 16384.0f;
            lift_abs = __fabs(lift_r * math_sin(tilt + 0x4000));
            flat = radius * math_sin(tilt);
            pt.x = flat * math_sin(turn);
            pt.y = (f32)lift_abs;
            pt.z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&pt, &w->bpos[j], &sc->pos_b[j][k]);
            sc->size_b[j][k] = w->b_size + (w->b_size_grow * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                sc->alpha_b[j][k] = w->col_b[3];
            } else {
                sc->alpha_b[j][k] = w->col_b[3] * (0x4000 - progress) / 8192;
            }
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            base_alpha = w->col_c[3];
            for (i = 0; i < 6; i++) {
                progress_c = w->prog_c[j][k][i];
                if (progress_c <= 0) {
                    progress_c = 0;
                    w->live_c[j][k][i] = 0;
                } else if (progress_c > 0x4000) {
                    progress_c = 0x4000;
                }
                if (w->live_c[j][k][i] == 0) {
                    w->org_c[j][k][i] = sc->pos_b[j][k];
                    w->live_c[j][k][i] = 1;
                }
                ring_r = w->c_radius + (w->c_radius_grow * (f32)progress_c) / 16384.0f;
                lift = ring_r * math_sin(tilt + 0x4000);
                ring_r = ring_r * math_sin(tilt);
                pt.x = ring_r * math_sin(turn);
                pt.y = lift;
                pt.z = ring_r * math_sin(turn + 0x4000);
                PSVECAdd(&pt, &w->org_c[j][k][i], &sc->pos_c[j][k][i]);
                sc->size_c[j][k][i] = w->c_size + (w->c_size_grow * (f32)progress_c) / 16384.0f;
                if (progress_c < 0x2000) {
                    sc->alpha_c[j][k][i] = base_alpha;
                } else {
                    sc->alpha_c[j][k][i] = base_alpha * (0x4000 - progress_c) / 8192;
                }
                tilt += 0x2358;
                turn += 0x5358;
                sc->pos_d[j][k][i] = sc->pos_c[j][k][i];
                sc->pos_d[j][k][i].y = sc->pos_d[j][k][i].y + 15.0f * math_sin(progress_c);
                sc->size_d[j][k][i] = w->glint_size + (w->glint_size_grow * (f32)progress_c) / 16384.0f;
                if (progress_c < 0x2000) {
                    sc->alpha_d[j][k][i] = w->col_d[3];
                } else {
                    sc->alpha_d[j][k][i] = w->col_d[3] * (0x4000 - progress_c) / 8192;
                }
            }
        }
    }
}
