/*
 * fx_discs16_place for the 10 discs of the Slifer effects (z163, z181): circles of 13 points, and each disc's offset
 * (radius 24 round the lap angle) is relative (the draw adds the target point).
 */
#ifndef SLF_DISC_R
#define SLF_DISC_R 24.0f /* z181: 240 */
#endif

static void fx_discs10_place_slf(void* unused, FxSlfDiscsWork* w, FxSlfDiscsScratch* s)
{
    s32 off = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 p;
    s32 a;
    s32 b;
    s32 c1 = 0;
    s32 c2 = 0;
    f32 amp = 1.0f;
    f32 f;
    f32 fa;
    f32 fb;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (i = 0; i < 10; i++) {
        p = w->prog[i];
        a = c1 + w->laps[i] * 0x7863;
        b = c2 + w->laps[i] * 0x7956;
        if (p <= 0) {
            p = 0;
        } else if (p >= 0x4000) {
            p = 0x4000;
        }
        fa = SLF_DISC_R * fn_800A99F4(a + 0x4000);
        fb = SLF_DISC_R * fn_800A99F4(a);
        w->org[i].x = fb * fn_800A99F4(b);
        w->org[i].y = fa;
        w->org[i].z = fb * fn_800A99F4(b + 0x4000);
        f = (w->r[i] * (f32)p) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                f *= w->k5ac;
                s->zr[i] = f;
            }
            f *= amp;
            for (k = 0; k <= 12; k++) {
                a = off + (k * 0x10000) / 12;
                s->sin_t[i][j][k] = f * fn_800A99F4(a);
                s->cos_t[i][j][k] = f * fn_800A99F4(a + 0x4000);
            }
        }
        if (p < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
            s->alpha_b[i] = w->col_b[3];
        } else {
            s->alpha_a[i] = (w->col_a[3] * (0x4000 - p)) / 4096;
            s->alpha_b[i] = (w->col_b[3] * (0x4000 - p)) / 4096;
        }
        c1 += 0x5863;
        c2 += 0x2356;
    }
}
