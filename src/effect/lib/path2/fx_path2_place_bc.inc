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
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 j;
    s32 k;
    s32 p;
    s32 q;
    s32 al;
    f32 hy;
    f32 r;
    f32 cr;
    f32 cy;
    f32 x;
    f64 h;
    Vec pt;

    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            p = w->prog_b[j][k];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            hy = w->b1 * (f32)p / 16384.0f;
            r = w->b0 * (f32)p / 16384.0f;
            h = __fabs(hy * fn_800A99F4(a + 0x4000));
            x = r * fn_800A99F4(a);
            pt.x = x * fn_800A99F4(b);
            pt.y = (f32)h;
            pt.z = x * fn_800A99F4(b + 0x4000);
            PSVECAdd(&pt, &w->bpos[j], &sc->pos_b[j][k]);
            sc->size_b[j][k] = w->b2 + (w->b3 * (f32)p) / 16384.0f;
            if (p < 0x2000) {
                sc->alpha_b[j][k] = w->col_b[3];
            } else {
                sc->alpha_b[j][k] = w->col_b[3] * (0x4000 - p) / 8192;
            }
            a += 0x2358;
            b += 0x5358;
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            al = w->col_c[3];
            for (i = 0; i < 6; i++) {
                q = w->prog_c[j][k][i];
                if (q <= 0) {
                    q = 0;
                    w->live_c[j][k][i] = 0;
                } else if (q > 0x4000) {
                    q = 0x4000;
                }
                if (w->live_c[j][k][i] == 0) {
                    w->org_c[j][k][i] = sc->pos_b[j][k];
                    w->live_c[j][k][i] = 1;
                }
                cr = w->c0 + (w->c1 * (f32)q) / 16384.0f;
                cy = cr * fn_800A99F4(a + 0x4000);
                cr = cr * fn_800A99F4(a);
                pt.x = cr * fn_800A99F4(b);
                pt.y = cy;
                pt.z = cr * fn_800A99F4(b + 0x4000);
                PSVECAdd(&pt, &w->org_c[j][k][i], &sc->pos_c[j][k][i]);
                sc->size_c[j][k][i] = w->c2 + (w->c3 * (f32)q) / 16384.0f;
                if (q < 0x2000) {
                    sc->alpha_c[j][k][i] = al;
                } else {
                    sc->alpha_c[j][k][i] = al * (0x4000 - q) / 8192;
                }
                a += 0x2358;
                b += 0x5358;
                sc->pos_d[j][k][i] = sc->pos_c[j][k][i];
                sc->pos_d[j][k][i].y = sc->pos_d[j][k][i].y + 15.0f * fn_800A99F4(q);
                sc->size_d[j][k][i] = w->d0 + (w->d1 * (f32)q) / 16384.0f;
                if (q < 0x2000) {
                    sc->alpha_d[j][k][i] = w->col_d[3];
                } else {
                    sc->alpha_d[j][k][i] = w->col_d[3] * (0x4000 - q) / 8192;
                }
            }
        }
    }
}
