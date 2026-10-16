/*
 * Places Kuriboh's 80 spark pairs (z034, fn_12_2B04): fx_pairs128_place for FxKuriWork. A spark at progress 0 or
 * less restarts at target point i mod nb; the two points are kept relative to the spark's start (the draws use the
 * target's own matrix), the glow size and the alpha fade (halved on odd frames while flick2 is set) as in
 * fx_pairs128_place.
 */
static void fx_kuri_pairs_place(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 k;
    s32 q;
    s32 qq;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 80; i++) {
        q = w->prog2[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start2[i] = w->bpos[FX_MOD(i, ctl->nb)];
        }
        m = w->k1b0c * fn_800A99F4(c1);
        m = w->k1b08 + m;
        f = fn_800A99F4(q);
        f = f * m;
        qq = q;
        s->pair_size[i] = w->size2 + f;
        for (k = 0; k < 2; k++, qq -= 0xD00) {
            f = (w->r2 * (f32)qq) / 16384.0f;
            if (qq < 0) {
                qq = 0;
            } else if (qq > 0x4000) {
                qq = 0x4000;
            }
            g = f * fn_800A99F4(c3 + 0x4000);
            h = f * fn_800A99F4(c3);
            s->pair[i][k].x = h * fn_800A99F4(c2);
            s->pair[i][k].y = g;
            s->pair[i][k].z = h * fn_800A99F4(c2 + 0x4000);
        }
        if (q < 0x2000) {
            s->pair_alpha[i] = w->col2[3];
        } else {
            s->pair_alpha[i] = (w->col2[3] * (0x4000 - q)) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->tick % 2 != 0) {
                s->pair_alpha[i] *= 0.5f;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
