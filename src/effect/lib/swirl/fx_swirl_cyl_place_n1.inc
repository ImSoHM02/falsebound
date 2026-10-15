/*
 * Places the two cylinders of b117's swirl (FxSwirl4Work): 17 rings of 13 points each (a full turn in 12 steps), the
 * ring j at the height base + span * j / 16; the radii are the family's (cr + wob * sin(angle) for the outer cylinder,
 * cr + 0.7 * wob * cos(angle) for the inner one) plus kx * (1 - cos(j * phase / 16)), a flare towards the far end.
 */
static void fx_swirl_cyl_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    s32 ang;
    s32 t;
    s32 k;
    s32 j;
    s32 off;
    s32 a;
    s32 q;
    s32 p;
    f32 ra;
    f32 span;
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
    p = (t << 14) / 16384;
    span = (s->k28 * (f32)t) / 16384.0f;
    for (j = 0; j <= 16; j++) {
        y = s->k24 + span * (f32)j / 16.0f;
        q = (j * p) / 16;
        ang = j * 0x18000;
        ra = w->cr + w->wob * fn_800A99F4(ang / 16 + off) + w->kx * (1.0f - fn_800A99F4(q + 0x4000));
        rb = w->cr + 0.7f * w->wob * fn_800A99F4(ang / 16 + off + 0x4000) + w->kx * (1.0f - fn_800A99F4(q + 0x4000));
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
