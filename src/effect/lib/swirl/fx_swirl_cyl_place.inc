/*
 * Places the two cylinders of the swirl: 33 rings of 13 points each (a full turn in 12 steps), the ring j at
 * the height base + span * progress * j / 32, with radii that wobble with the ring number
 * (cr + wob * sin(angle) for the outer cylinder, cr + 0.7 * wob * cos(angle) for the inner one).
 */
static void fx_swirl_cyl_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 ang;
    s32 t;
    s32 k;
    s32 j;
    s32 off;
    s32 a;
    f32 span;
    f32 ra;
    f32 rb;
    f32 y;

    t = w->phase;
    off = -(w->k58 * w->k20);
    if (t > 0x4000) {
        t = 0x4000;
    }
    if (t < 0) {
        t = 0;
    }
    span = (s->k28 * (f32)t) / 16384.0f;
    for (j = 0; j <= 32; j++) {
        y = s->k24 + span * (f32)j / 32.0f;
        ang = j * 0x18000;
        ang = ang / 32 + off;
        ra = w->cr + w->wob * fn_800A99F4(ang);
        rb = w->cr + 0.7f * w->wob * fn_800A99F4(ang + 0x4000);
        for (k = 0; k <= 12; k++) {
            a = (k * 0x10000) / 12;
            s->cylA[j][k].x = ra * fn_800A99F4(a);
            s->cylA[j][k].y = y;
            s->cylA[j][k].z = ra * fn_800A99F4(a + 0x4000);
            s->cylB[j][k].x = rb * fn_800A99F4(a);
            s->cylB[j][k].y = y;
            s->cylB[j][k].z = rb * fn_800A99F4(a + 0x4000);
        }
    }
}
