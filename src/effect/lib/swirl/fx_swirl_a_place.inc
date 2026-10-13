/*
 * Places the two rings of 48 points of the swirl (ring A): ring 1 lies higher by span * phase / 16384; the
 * point k of a ring is at the radius sin(progress[k]) * (ka1 + |ka0 * sin(a2)|) round the axis, with
 * its glow size ka3 + |ka2 * sin(a)|; the angles advance by fixed steps per point (a2 keeps counting over the
 * second ring).
 */
static void fx_swirl_a_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 j;
    s32 a;
    s32 k;
    s32 a2;
    s32 p;
    f32 y;
    f64 f;
    f32 r;

    a2 = 0x423;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            y = s->k24;
        } else {
            y = s->k24 + (s->k28 * (f32)w->phase) / 16384.0f;
        }
        a = j * 0x7538;
        for (k = 0; k < 48; k++) {
            p = w->progA[k];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p < 0) {
                p = 0;
            }
            f = __fabs(w->ka[2] * fn_800A99F4(a));
            s->sizeA[j][k] = w->ka[3] + (f32)f;
            f = __fabs(w->ka[0] * fn_800A99F4(a2));
            r = fn_800A99F4(p);
            r = r * (w->ka[1] + (f32)f);
            s->ringA[j][k].x = r * fn_800A99F4(a);
            s->ringA[j][k].y = y;
            s->ringA[j][k].z = r * fn_800A99F4(a + 0x4000);
            a2 += 0x1853;
            a += 0x6983;
        }
    }
}
