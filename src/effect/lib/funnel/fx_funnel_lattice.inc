/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * t / 16384 and the same plus
 * k1 * t / 16384, t as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
static void fx_funnel_lattice(void* unused, FxFnLatticeWork* w, FxFnLatticeScratch* s)
{
    s32 i;
    s32 c;
    s32 base;
    s32 r;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 rb;
    f32 ra;
    f32 r_out;
    f32 r_in;
    f32 fz = 0.0f;
    f32 fo = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->phase;
    } else {
        base = 0;
    }
    for (i = 0; i < 5; i++) {
        s->org[i].x = 0.0f;
        s->org[i].y = 0.0f;
        s->org[i].z = 0.0f;
        PSVECAdd(&w->pos, &s->org[i], &s->org[i]);
    }
    for (c = 0; c <= 24; c++) {
        a = base + (c << 16) / 24;
        sn = fn_800A99F4(a);
        cs = fn_800A99F4(a + 0x4000);
        for (r = 0; r < 5; r++) {
            t = w->prog[r];
            rb = w->k1 * (f32)t / 16384.0f;
            ra = w->k0 * (f32)t / 16384.0f;
            if (t < 0x2000) {
                s->alpha[r] = w->al[r];
            } else {
                s->alpha[r] = w->al[r] * (0x2000 - (t - 0x2000)) / 8192;
            }
            r_out = ra + fz * rb;
            r_in = ra + fo * rb;
            s->sin_tab[r][0][c] = sn * r_out;
            s->cos_tab[r][0][c] = cs * r_out;
            s->sin_tab[r][1][c] = sn * r_in;
            s->cos_tab[r][1][c] = cs * r_in;
        }
    }
}
