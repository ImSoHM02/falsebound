/*
 * Places the two spiralling bands of the rite: band j starts at the centre (the second one is moved along the
 * guide line by its progress) and has two circles of 17 points, of the radii ra[j] and rb[j] (scaled by `amp`
 * and turned by `ph` on odd frames), as sine and cosine tables.
 */
static void fx_rite_b_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 j;
    s32 off = 0;
    s32 r;
    s32 k;
    s32 t;
    s32 a;
    f32 amp = 1.0f;
    f32 rad;
    Vec d;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            w->org[j] = w->center;
        } else {
            t = w->prog_l;
            if (t < 0) {
                t = 0;
            }
            w->org[j] = w->center;
            d.x = (s->dir.x * (f32)t) / 16384.0f;
            d.y = (s->dir.y * (f32)t) / 16384.0f;
            d.z = (s->dir.z * (f32)t) / 16384.0f;
            PSVECAdd(&d, &w->org[j], &w->org[j]);
        }
        for (r = 0; r < 2; r++) {
            if (r == 0) {
                rad = w->ra[j] * amp;
            } else {
                rad = w->rb[j] * amp;
            }
            for (k = 0; k <= 16; k++) {
                a = off + (k * 0x10000) / 16;
                s->sin_b[j][r][k] = rad * fn_800A99F4(a);
                s->cos_b[j][r][k] = rad * fn_800A99F4(a + 0x4000);
            }
        }
    }
}
