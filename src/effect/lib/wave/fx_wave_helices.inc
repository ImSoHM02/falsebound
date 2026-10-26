/*
 * Sixteen copies of the wave ring's helix (see fx_wave_ring) of 32 points
 * each: first the position of every live source (active[e] == 1) is copied
 * from its scratch record; then helix e is built from its progress n16[e]
 * (clamped at 0) and amp16[e] (scaled by 1.05 on even frames), and moved
 * to its source's position. The angles come from one point counter c that
 * starts at 7 and runs on across the helices (helix e starts at point
 * 7 + 32 e), so the seeds are frame bases plus c times the steps. The alpha (alpha31) fades out from n = 0x3000.
 */
static void fx_wave_helices(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    s32 spin;
    s32 e;
    s32 k;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    s32 n;
    s32 c;
    f32 amp;
    f32 sb;
    f32 sa;
    f32 rad;

    spin = w->spin16;
    a2 = spin / 4 * w->frame;
    a1 = spin * w->frame;
    for (e = 0; e < 16; e++) {
        if (w->active[e] == 1) {
            w->pos5d0[e] = s->rec[e].v34;
            w->mark[e] = 1;
        }
    }
    c = 7;
    for (e = 0; e < 16; e++) {
        if (w->frame % 2 != 0) {
            amp = w->amp16[e];
        } else {
            amp = 1.05f * w->amp16[e];
        }
        n = w->n16[e];
        if (n < 0) {
            n = 0;
        }
        for (k = 0; k < 32; k++) {
            rad = amp * (f32)n / 16384.0f;
            b1 = a1 + c * 0x6385;
            b2 = a2 + c * 0x9364;
            sb = rad * math_sin(b1);
            sa = rad * math_sin(b1 + 0x4000);
            s->helix[e][k].x = sa * math_sin(b2);
            s->helix[e][k].y = sb;
            s->helix[e][k].z = sa * math_sin(b2 + 0x4000);
            PSVECAdd(&w->pos5d0[e], &s->helix[e][k], &s->helix[e][k]);
            c++;
        }
        if (n < 0x3000) {
            s->helix_alpha[e] = w->alpha31;
        } else {
            s->helix_alpha[e] = w->alpha31 * (0x4000 - n) / 4096;
        }
    }
}
