/*
 * Places the two rings of every shot of the duet family (fx_volley_trail_place with two sprites per shot): ring j of
 * shot i drifts out of the point where the shot's disc was when the ring (re)started on a sphere whose radius grows
 * with its progress; its size grows with the progress and a wobble, its alpha fades over the second half. The angle
 * seeds run on through the rings of all the shots.
 */
static void fx_duet_rings_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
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

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            progress = w->prog_r[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->org_r[i][j] = sc->pos[i];
            }
            radius = w->r0 + (w->r1 * (f32)progress) / 16384.0f;
            y = radius * math_sin(tilt + 0x4000);
            radius = radius * math_sin(tilt);
            sc->size_r[i][j] = w->r2 + ((f32)progress * (w->r3 + w->r4 * math_sin(wob_angle))) / 16384.0f;
            sc->pos_r[i][j].x = radius * math_sin(turn);
            sc->pos_r[i][j].y = y;
            sc->pos_r[i][j].z = radius * math_sin(turn + 0x4000);
            PSVECAdd(&w->org_r[i][j], &sc->pos_r[i][j], &sc->pos_r[i][j]);
            if (progress < 0x2000) {
                sc->alpha_r[i][j] = w->col_r[3];
            } else {
                sc->alpha_r[i][j] = (w->col_r[3] * (0x4000 - progress)) / 8192;
            }
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}
