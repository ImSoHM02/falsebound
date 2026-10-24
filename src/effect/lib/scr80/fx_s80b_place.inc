/*
 * Places b027's rising column: ring i sits at p2C + (p38 - p2C) * clamp(rise - i * 0x4000 / 16) / 16384; a sprite that
 * (re)starts takes the ring's centre as its origin and drifts out of it on a sphere whose radius grows with its
 * progress (c0 + c1 p), rising by 4 sin(p); its glint is 8 sin(p) higher still. Sizes grow with the progress, the
 * alphas fade over the second half. The angle seeds run on through all the sprites.
 */
static void fx_s80b_place(FxWaveCtl* ctl, FxS80BWork* w, FxS80BScratch* sc)
{
    Vec d;
    Vec v;
    Vec c;
    s32 p;
    s32 j;
    s32 i;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 q;
    f32 r;
    f32 y;

    PSVECSubtract(&w->p38, &w->p2C, &d);
    for (i = 0; i < 16; i++) {
        p = w->rise - (i * 0x4000) / 16;
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        v.x = (d.x * (f32)p) / 16384.0f;
        v.y = (d.y * (f32)p) / 16384.0f;
        v.z = (d.z * (f32)p) / 16384.0f;
        PSVECAdd(&v, &w->p2C, &c);
        for (j = 0; j < 10; j++) {
            q = w->prog_c[i][j];
            if (q <= 0) {
                q = 0;
                w->live_c[i][j] = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            if (w->live_c[i][j] == 0) {
                w->org_c[i][j] = c;
                w->live_c[i][j] = 1;
            }
            r = w->c0 + (w->c1 * (f32)q) / 16384.0f;
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            v.x = r * fn_800A99F4(b);
            v.y = y;
            v.z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&v, &w->org_c[i][j], &sc->pos_c[i][j]);
            sc->pos_c[i][j].y = sc->pos_c[i][j].y + 4.0f * fn_800A99F4(q);
            sc->size_c[i][j] = w->c2 + (w->c3 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                sc->alpha_c[i][j] = w->col_c[3];
            } else {
                sc->alpha_c[i][j] = (w->col_c[3] * (0x4000 - q)) / 8192;
            }
            a += 0x2358;
            b += 0x5358;
            sc->pos_d[i][j] = sc->pos_c[i][j];
            sc->pos_d[i][j].y = sc->pos_d[i][j].y + 8.0f * fn_800A99F4(q);
            sc->size_d[i][j] = w->d0 + (w->d1 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                sc->alpha_d[i][j] = w->col_d[3];
            } else {
                sc->alpha_d[i][j] = (w->col_d[3] * (0x4000 - q)) / 8192;
            }
        }
    }
}
