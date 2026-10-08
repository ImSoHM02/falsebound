/*
 * The 16 rings of the wave field: ring e copies a position from its scratch
 * record, derives its two radii from its progress prog16[e] (k0 + k2 * t /
 * 16384 and k1 + k3 * t / 16384) and fills a sine and a cosine table of 17
 * points per radius (angle step 0x1000, shifted by ph and scaled by phamp on
 * odd frames). The two alpha values fade out once t reaches 0x3000.
 */
static void fx_wave_rings16(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 amp;
    s32 e;
    s32 m;
    s32 base;
    s32 k;
    s32 a;
    s32 t;
    f32 r;

    base = 0;
    amp = 1.0f;
    if (w->frame % 2 != 0) {
        base = w->ph;
        amp = w->phamp;
    }
    for (e = 0; e < 16; e++) {
        w->v268[e] = s->rec[e].v34;
        w->ra16[e] = w->k0 + w->k2 * (f32)w->prog16[e] / 16384.0f;
        w->rb16[e] = w->k1 + w->k3 * (f32)w->prog16[e] / 16384.0f;
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                r = w->ra16[e] * amp;
            } else {
                r = w->rb16[e] * amp;
            }
            for (k = 0; k <= 16; k++) {
                a = base + (k << 16) / 16;
                s->sin16[e][m][k] = r * fn_800A99F4(a);
                s->cos16[e][m][k] = r * fn_800A99F4(a + 0x4000);
            }
        }
        t = w->prog16[e];
        if (t < 0x3000) {
            s->alpha16[e][0] = w->al0;
            s->alpha16[e][1] = w->al1;
        } else {
            s->alpha16[e][0] = w->al0 * (0x4000 - t) / 4096;
            s->alpha16[e][1] = w->al1 * (0x4000 - t) / 4096;
        }
    }
}
