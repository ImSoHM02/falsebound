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
    s32 p;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 r;
    f32 y;

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            p = w->prog_r[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
                w->org_r[i][j] = sc->pos[i];
            }
            r = w->r0 + (w->r1 * (f32)p) / 16384.0f;
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            sc->size_r[i][j] = w->r2 + ((f32)p * (w->r3 + w->r4 * fn_800A99F4(c))) / 16384.0f;
            sc->pos_r[i][j].x = r * fn_800A99F4(b);
            sc->pos_r[i][j].y = y;
            sc->pos_r[i][j].z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&w->org_r[i][j], &sc->pos_r[i][j], &sc->pos_r[i][j]);
            if (p < 0x2000) {
                sc->alpha_r[i][j] = w->col_r[3];
            } else {
                sc->alpha_r[i][j] = (w->col_r[3] * (0x4000 - p)) / 8192;
            }
            a += 0x2358;
            b += 0x5358;
            c += 0x5853;
        }
    }
}
