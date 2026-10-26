/*
 * The 16 shape rings of the wave field: first copies the position of every
 * live source (active[e] == 1) from its scratch record and marks it valid;
 * then for each ring e derives the two radii from its progress (kx * t /
 * 16384 as the base, plus ky * t / 16384 for the inner one) and fills the
 * sine / cosine tables of 33 points for both radii (angle step 0x800,
 * shifted by phase588 on odd frames). The alpha ramps down once t reaches
 * 0x2000.
 * The two radii come from a two-pass loop (ra + i * rb, i = 0, 1) inside the
 * point loop: MWCC unrolls it, which leaves the float constants 0.0 and 1.0
 * in the pool and the row base apart from the point offset.
 */
static void fx_wave_fields(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    s32 base;
    s32 e;
    s32 i;
    s32 k;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 rb;
    f32 ra;
    f32 r;

    if (w->frame % 2 != 0) {
        base = w->phase588;
    } else {
        base = 0;
    }
    for (e = 0; e < 16; e++) {
        if (w->active[e] == 1) {
            w->pos418[e] = s->rec[e].v34;
            w->valid[e] = 1;
        }
    }
    for (e = 0; e < 16; e++) {
        t = w->prog58c[e];
        rb = w->ky * (f32)t / 16384.0f;
        ra = w->kx * (f32)t / 16384.0f;
        if (t < 0x2000) {
            s->shape_alpha16[e] = w->al578[e];
        } else {
            s->shape_alpha16[e] = w->al578[e] * (0x2000 - (t - 0x2000)) / 8192;
        }
        for (k = 0; k <= 32; k++) {
            a = base + (k << 16) / 32;
            sn = math_sin(a);
            cs = math_sin(a + 0x4000);
            for (i = 0; i < 2; i++) {
                r = ra + (f32)i * rb;
                s->shape_sin[e][i][k] = sn * r;
                s->shape_cos[e][i][k] = cs * r;
            }
        }
    }
}
