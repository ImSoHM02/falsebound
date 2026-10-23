/*
 * Places the 64 motes of every shot of the duet family: mote j of shot i drifts out of the point where it (re)started
 * (the shot's start point) on a sphere whose radius follows sin(p); kind-1 motes also rise by mb_rise over their
 * progress. Their size follows sin(p) and a wobble, their alpha fades over the second half. The angle seeds run on
 * through all the motes of all the shots.
 */
static void fx_duet_motes_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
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
    f32 h;

    n = w->count;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++) {
            p = w->prog_m[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
                w->org_m[i][j] = w->pos[i];
            }
            if (w->kind_m[i][j] != 0) {
                r = w->mb_r * fn_800A99F4(p);
                y = r * fn_800A99F4(a + 0x4000);
                h = r * fn_800A99F4(a);
                sc->size_m[i][j] = w->m_size + fn_800A99F4(p) * (w->mb_s + w->mb_w * fn_800A99F4(c));
                sc->pos_m[i][j].x = h * fn_800A99F4(b);
                sc->pos_m[i][j].y = y + (w->mb_rise * (f32)p) / 16384.0f;
                sc->pos_m[i][j].z = h * fn_800A99F4(b + 0x4000);
                if (p < 0x2000) {
                    sc->alpha_m[i][j] = w->col_mb[3];
                } else {
                    sc->alpha_m[i][j] = (w->col_mb[3] * (0x4000 - p)) / 8192;
                }
            } else {
                r = w->ma_r * fn_800A99F4(p);
                y = r * fn_800A99F4(a + 0x4000);
                h = r * fn_800A99F4(a);
                sc->size_m[i][j] = w->m_size + fn_800A99F4(p) * (w->ma_s + w->ma_w * fn_800A99F4(c));
                sc->pos_m[i][j].x = h * fn_800A99F4(b);
                sc->pos_m[i][j].y = y;
                sc->pos_m[i][j].z = h * fn_800A99F4(b + 0x4000);
                if (p < 0x2000) {
                    sc->alpha_m[i][j] = w->col_m[3];
                } else {
                    sc->alpha_m[i][j] = (w->col_m[3] * (0x4000 - p)) / 8192;
                }
            }
            PSVECAdd(&w->org_m[i][j], &sc->pos_m[i][j], &sc->pos_m[i][j]);
            c += 0x5853;
            a += 0x2358;
            b += 0x5358;
        }
    }
}
