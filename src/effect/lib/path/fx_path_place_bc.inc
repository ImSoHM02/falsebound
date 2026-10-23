/*
 * Positions of the sprites of rings B and C of a path stream. Ring B: 24 sprites round every corner of the path
 * (bpos[j]), each on a flattened shell whose radius grows with its progress; ring C: 10 sprites per ring B sprite
 * that stay behind where the ring B sprite was when the sprite (re)started (org_c) and drift out of it by their own
 * progress. The angle seeds a and b run on through both rings. Sprite size and alpha follow the progress.
 */
static void fx_path_place_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc)
{
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 i;
    s32 j;
    s32 k;
    s32 pc;
    s32 p;
    s32 q;
    s32 al;
    f64 h;
    f32 y;
    f32 r;
    f32 x;
    Vec pt;

    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 24; j++) {
            p = w->prog_b[i][j];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            y = w->b1 * (f32)p / 16384.0f;
            r = w->b0 * (f32)p / 16384.0f;
            h = __fabs(y * fn_800A99F4(a + 0x4000));
            r = r * fn_800A99F4(a);
            pt.x = r * fn_800A99F4(b);
            pt.y = (f32)h;
            pt.z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&pt, &w->bpos[i], &sc->pos_b[i][j]);
            q = 0x4000 - p;
            sc->size_b[i][j] = w->b2 + (w->b3 * (f32)q) / 16384.0f;
            if (p < 0x2000) {
                sc->alpha_b[i][j] = w->col_b[3];
            } else {
                sc->alpha_b[i][j] = w->col_b[3] * q / 4096;
            }
            a += 0x2358;
            b += 0x5358;
        }
    }
    for (k = 0; k < ctl->nb; k++) {
        for (i = 0; i < 24; i++) {
            al = w->col_c[3];
            for (j = 0; j < 10; j++) {
                pc = w->prog_c[k][i][j];
                if (pc <= 0) {
                    pc = 0;
                    w->live_c[k][i][j] = 0;
                } else if (pc > 0x4000) {
                    pc = 0x4000;
                }
                if (w->live_c[k][i][j] == 0) {
                    w->org_c[k][i][j] = sc->pos_b[k][i];
                    w->live_c[k][i][j] = 1;
                }
                r = w->c0 + (w->c1 * (f32)pc) / 16384.0f;
                x = r * fn_800A99F4(a + 0x4000);
                r = r * fn_800A99F4(a);
                pt.x = r * fn_800A99F4(b);
                pt.y = x;
                pt.z = r * fn_800A99F4(b + 0x4000);
                PSVECAdd(&pt, &w->org_c[k][i][j], &sc->pos_c[k][i][j]);
                sc->size_c[k][i][j] = w->c2 + (w->c3 * (f32)pc) / 16384.0f;
                if (pc < 0x3000) {
                    sc->alpha_c[k][i][j] = al;
                } else {
                    sc->alpha_c[k][i][j] = al * (0x4000 - pc) / 4096;
                }
                a += 0x2358;
                b += 0x5358;
            }
        }
    }
}
