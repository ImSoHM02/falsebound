/*
 * Places the 64 motes of every shot of the duet family: mote j of shot i drifts out of the point where it (re)started
 * (the shot's start point) on a sphere whose radius follows sin(progress); kind-1 motes also rise by mb_rise over their
 * progress. Their size follows sin(progress) and a wobble, their alpha fades over the second half. The angle seeds run
 * on through all the motes of all the shots.
 */
static void fx_duet_motes_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
{
    s32 n;
    s32 i;
    s32 j;
    s32 progress;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    f32 radius;
    f32 y;
    f32 flat;

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++) {
            progress = w->prog_m[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->org_m[i][j] = w->pos[i];
            }
            if (w->kind_m[i][j] != 0) {
                radius = w->mb_r * math_sin(progress);
                y = radius * math_sin(tilt + 0x4000);
                flat = radius * math_sin(tilt);
                sc->size_m[i][j] = w->m_size + math_sin(progress) * (w->mb_s + w->mb_w * math_sin(wob_angle));
                sc->pos_m[i][j].x = flat * math_sin(turn);
                sc->pos_m[i][j].y = y + (w->mb_rise * (f32)progress) / 16384.0f;
                sc->pos_m[i][j].z = flat * math_sin(turn + 0x4000);
                if (progress < 0x2000) {
                    sc->alpha_m[i][j] = w->col_mb[3];
                } else {
                    sc->alpha_m[i][j] = (w->col_mb[3] * (0x4000 - progress)) / 8192;
                }
            } else {
                radius = w->ma_r * math_sin(progress);
                y = radius * math_sin(tilt + 0x4000);
                flat = radius * math_sin(tilt);
                sc->size_m[i][j] = w->m_size + math_sin(progress) * (w->ma_s + w->ma_w * math_sin(wob_angle));
                sc->pos_m[i][j].x = flat * math_sin(turn);
                sc->pos_m[i][j].y = y;
                sc->pos_m[i][j].z = flat * math_sin(turn + 0x4000);
                if (progress < 0x2000) {
                    sc->alpha_m[i][j] = w->col_m[3];
                } else {
                    sc->alpha_m[i][j] = (w->col_m[3] * (0x4000 - progress)) / 8192;
                }
            }
            PSVECAdd(&w->org_m[i][j], &sc->pos_m[i][j], &sc->pos_m[i][j]);
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}
