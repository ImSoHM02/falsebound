/*
 * Places b027's rising column: ring i sits at col_start + (col_end - col_start) * clamp(rise - i * 0x4000 / 16) / 16384; a sprite that
 * (re)starts takes the ring's centre as its origin and drifts out of it on a sphere whose radius grows with its
 * progress (c0 + c1 rise_prog), rising by 4 sin(rise_prog); its glint is 8 sin(rise_prog) higher still. Sizes grow with the progress, the
 * alphas fade over the second half. The angle seeds run on through all the sprites.
 */
static void fx_s80b_place(FxWaveCtl* ctl, FxS80BWork* w, FxS80BScratch* sc)
{
    Vec line;
    Vec step;
    Vec row_pt;
    s32 rise_prog;
    s32 j;
    s32 i;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 progress;
    f32 radius;
    f32 pt_y;

    PSVECSubtract(&w->col_end, &w->col_start, &line);
    for (i = 0; i < 16; i++) {
        rise_prog = w->rise - (i * 0x4000) / 16;
        if (rise_prog < 0) {
            rise_prog = 0;
        } else if (rise_prog > 0x4000) {
            rise_prog = 0x4000;
        }
        step.x = (line.x * (f32)rise_prog) / 16384.0f;
        step.y = (line.y * (f32)rise_prog) / 16384.0f;
        step.z = (line.z * (f32)rise_prog) / 16384.0f;
        PSVECAdd(&step, &w->col_start, &row_pt);
        for (j = 0; j < 10; j++) {
            progress = w->prog_c[i][j];
            if (progress <= 0) {
                progress = 0;
                w->live_c[i][j] = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            if (w->live_c[i][j] == 0) {
                w->org_c[i][j] = row_pt;
                w->live_c[i][j] = 1;
            }
            radius = w->c0 + (w->c1 * (f32)progress) / 16384.0f;
            pt_y = radius * math_sin(elev_seed + 0x4000);
            radius = radius * math_sin(elev_seed);
            step.x = radius * math_sin(turn_seed);
            step.y = pt_y;
            step.z = radius * math_sin(turn_seed + 0x4000);
            PSVECAdd(&step, &w->org_c[i][j], &sc->pos_c[i][j]);
            sc->pos_c[i][j].y = sc->pos_c[i][j].y + 4.0f * math_sin(progress);
            sc->size_c[i][j] = w->c2 + (w->c3 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                sc->alpha_c[i][j] = w->col_c[3];
            } else {
                sc->alpha_c[i][j] = (w->col_c[3] * (0x4000 - progress)) / 8192;
            }
            elev_seed += 0x2358;
            turn_seed += 0x5358;
            sc->pos_d[i][j] = sc->pos_c[i][j];
            sc->pos_d[i][j].y = sc->pos_d[i][j].y + 8.0f * math_sin(progress);
            sc->size_d[i][j] = w->d0 + (w->d1 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                sc->alpha_d[i][j] = w->col_d[3];
            } else {
                sc->alpha_d[i][j] = (w->col_d[3] * (0x4000 - progress)) / 8192;
            }
        }
    }
}
