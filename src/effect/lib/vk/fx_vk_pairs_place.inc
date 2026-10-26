/*
 * Places z094's 128 spark pairs (fx_volley_sparks_place without the start points: the pairs are placed round the origin
 * and moved to each target by the per-target matrix of the draw): pair i sits on a sphere whose radius grows with its
 * progress, its second point 0xD00 behind; the size follows the sine of the progress plus a wobble, the alpha fades
 * over the second half.
 */
static void fx_vk_pairs_place(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* sc)
{
    s32 i;
    s32 k;
    s32 p;
    s32 q;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 f;
    f32 r;
    f32 y;

    for (i = 0; i < 128; i++) {
        p = w->prog2[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
        }
        f = w->k1fc8 + w->k1fcc * fn_800A99F4(c);
        r = fn_800A99F4(p);
        r = r * f;
        sc->pair_size[i] = w->size2 + r;
        q = p;
        for (k = 0; k < 2; k++) {
            r = (w->r2 * (f32)q) / 16384.0f;
            if (q < 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            y = r * fn_800A99F4(a + 0x4000);
            r = r * fn_800A99F4(a);
            sc->pair[i][k].x = r * fn_800A99F4(b);
            sc->pair[i][k].y = y;
            sc->pair[i][k].z = r * fn_800A99F4(b + 0x4000);
            q -= 0xD00;
        }
        if (p < 0x2000) {
            sc->pair_alpha[i] = w->col2[3];
        } else {
            sc->pair_alpha[i] = (w->col2[3] * (0x4000 - p)) / 8192;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
