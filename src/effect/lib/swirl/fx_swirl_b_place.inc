/*
 * Places the 32 rings of 16 points of the swirl (ring B): ring j at the height base + span * progress[j] /
 * 16384, point k at the radius kb1 + |kb0 * sin(a2)| round the axis at the angle k / 16 of a turn (turned
 * by 0x7538 per ring), with the glow size kb3 + |kb2 * sin(angle)|.
 */
static void fx_swirl_b_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 p;
    s32 j;
    s32 k;
    s32 a;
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
        for (k = 0; k < 16; k++) {
            a = (k * 0x10000) / 16 + j * 0x7538;
            f = __fabs(w->kb[2] * fn_800A99F4(a));
            s->sizeB[j][k] = w->kb[3] + (f32)f;
            f = __fabs(w->kb[0] * fn_800A99F4(a2));
            r = w->kb[1] + (f32)f;
            s->ringB[j][k].x = r * fn_800A99F4(a);
            s->ringB[j][k].y = y;
            s->ringB[j][k].z = r * fn_800A99F4(a + 0x4000);
            a2 += 0x453;
        }
    }
}
