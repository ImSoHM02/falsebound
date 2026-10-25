/*
 * Positions of the sprites of rings B, C and D of b031's stream (fx_path3_place_bc on one segment): ring B is 20
 * sprites round the host's second point (dst), each on a flattened shell whose radius grows with its progress; ring C
 * is eight sprites per ring B sprite that stay behind where the ring B sprite was when the sprite (re)started (org_c)
 * and drift out of it by their own progress; ring D is a glint on every ring C sprite, lifted by 15 sin(progress). The
 * angle seeds a and b run on through rings B and C. Sprite size and alpha follow the progress.
 */
static void fx_pb31_place_bc(FxOrb64Ctl* ctl, FxPb31Work* w, FxPb31Scratch* sc)
{
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 i;
    s32 k;
    s32 p;
    s32 q;
    s32 al;
    f64 h;
    f32 r;
    f32 x;
    f32 hy;
    Vec pt;

    for (k = 0; k < 20; k++) {
        p = w->prog_b[k];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        hy = w->b1 * (f32)p / 16384.0f;
        r = w->b0 * (f32)p / 16384.0f;
        h = __fabs(hy * fn_800A99F4(a + 0x4000));
        r = r * fn_800A99F4(a);
        pt.x = r * fn_800A99F4(b);
        pt.y = (f32)h;
        pt.z = r * fn_800A99F4(b + 0x4000);
        PSVECAdd(&pt, &w->dst, &sc->pos_b[k]);
        sc->size_b[k] = w->b2 + (w->b3 * (f32)p) / 16384.0f;
        if (p < 0x2000) {
            sc->alpha_b[k] = w->col_b[3];
        } else {
            sc->alpha_b[k] = w->col_b[3] * (0x4000 - p) / 8192;
        }
        a += 0x2358;
        b += 0x5358;
    }
    for (i = 0; i < 20; i++) {
        al = w->col_c[3];
        for (k = 0; k < 8; k++) {
            q = w->prog_c[i][k];
            if (q <= 0) {
                q = 0;
                w->live_c[i][k] = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            if (w->live_c[i][k] == 0) {
                w->org_c[i][k] = sc->pos_b[i];
                w->live_c[i][k] = 1;
            }
            r = w->c0 + (w->c1 * (f32)q) / 16384.0f;
            x = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            pt.x = r * fn_800A99F4(b);
            pt.y = x;
            pt.z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&pt, &w->org_c[i][k], &sc->pos_c[i][k]);
            sc->size_c[i][k] = w->c2 + (w->c3 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                sc->alpha_c[i][k] = al;
            } else {
                sc->alpha_c[i][k] = al * (0x4000 - q) / 8192;
            }
            a += 0x2358;
            b += 0x5358;
            sc->pos_d[i][k] = sc->pos_c[i][k];
            sc->pos_d[i][k].y = sc->pos_d[i][k].y + 15.0f * fn_800A99F4(q);
            sc->size_d[i][k] = w->d0 + (w->d1 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                sc->alpha_d[i][k] = w->col_d[3];
            } else {
                sc->alpha_d[i][k] = w->col_d[3] * (0x4000 - q) / 8192;
            }
        }
    }
}
