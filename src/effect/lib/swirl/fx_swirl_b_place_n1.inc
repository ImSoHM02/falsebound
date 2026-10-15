/*
 * Places the 32 rings of 16 points of b117's swirl (ring B, FxSwirl4Work): as fx_swirl_b_place, but the radius also
 * grows by kx * (1 - cos(progress)) of the ring's own progress.
 */
static void fx_swirl_b_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    s32 j;
    s32 p;
    s32 k;
    s32 a;
    s32 q;
    s32 a2 = 0x423;
    f32 y;
    f32 r;
    f64 f;

    for (j = 0; j < 32; j++) {
        p = w->progB[j];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p < 0) {
            p = 0;
        }
        y = s->k24 + (s->k28 * (f32)p) / 16384.0f;
        q = (p << 14) / 16384;
        for (k = 0; k < 16; k++) {
            a = (k * 0x10000) / 16 + j * 0x7538;
            f = fx_fabs(w->kb[2] * fn_800A99F4(a));
            s->sizeB[j][k] = w->kb[3] + (f32)f;
            f = fx_fabs(w->kb[0] * fn_800A99F4(a2));
            r = w->kb[1] + (f32)f + w->kx * (1.0f - fn_800A99F4(q + 0x4000));
            s->ringB[j][k].x = r * fn_800A99F4(a);
            s->ringB[j][k].y = y;
            s->ringB[j][k].z = r * fn_800A99F4(a + 0x4000);
            a2 += 0x453;
        }
    }
}
