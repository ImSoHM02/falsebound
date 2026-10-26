/*
 * Cross-section of the wave ring: 33 points round a circle (angle step
 * 0x800, shifted by phase2 on odd frames). With the progress t (0..0x4000)
 * the outer radius is ka * t / 16384 and the inner one that plus kb * t /
 * 16384; the tables hold radius * sin / radius * cos of each angle. The
 * alpha follows t: ramps up over the first half, down over the second.
 */
static void fx_wave_shape(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    s32 k;
    s32 base;
    s32 a;
    f32 sn;
    f32 cs;
    f32 rb;
    f32 ra;
    f32 r_out;
    f32 r_in;
    f32 fz = 0.0f;
    f32 fo = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->phase2;
    } else {
        base = 0;
    }
    s->point0.x = 0.0f;
    s->point0.y = 0.0f;
    s->point0.z = 0.0f;
    PSVECAdd(&w->center, &s->point0, &s->point0);
    for (k = 0; k <= 32; k++) {
        a = base + (k << 16) / 32;
        sn = math_sin(a);
        cs = math_sin(a + 0x4000);
        rb = w->kb * (f32)w->t / 16384.0f;
        ra = w->ka * (f32)w->t / 16384.0f;
        if (w->t < 0x2000) {
            s->shape_alpha = w->alpha;
        } else {
            s->shape_alpha = w->alpha * (0x2000 - (w->t - 0x2000)) / 8192;
        }
        r_out = ra + fz * rb;
        r_in = ra + fo * rb;
        s->halo_sin[0][k] = sn * r_out;
        s->halo_cos[0][k] = cs * r_out;
        s->halo_sin[1][k] = sn * r_in;
        s->halo_cos[1][k] = cs * r_in;
    }
}
