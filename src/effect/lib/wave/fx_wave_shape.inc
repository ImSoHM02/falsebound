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
    s32 phase;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 radius;
    f32 r_out;
    f32 r_in;
    f32 frac_out = 0.0f;
    f32 frac_in = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->phase2;
    } else {
        phase = 0;
    }
    s->point0.x = 0.0f;
    s->point0.y = 0.0f;
    s->point0.z = 0.0f;
    PSVECAdd(&w->center, &s->point0, &s->point0);
    for (k = 0; k <= 32; k++) {
        angle = phase + (k << 16) / 32;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        width = w->kb * (f32)w->t / 16384.0f;
        radius = w->ka * (f32)w->t / 16384.0f;
        if (w->t < 0x2000) {
            s->shape_alpha = w->alpha;
        } else {
            s->shape_alpha = w->alpha * (0x2000 - (w->t - 0x2000)) / 8192;
        }
        r_out = radius + frac_out * width;
        r_in = radius + frac_in * width;
        s->halo_sin[0][k] = sin_a * r_out;
        s->halo_cos[0][k] = cos_a * r_out;
        s->halo_sin[1][k] = sin_a * r_in;
        s->halo_cos[1][k] = cos_a * r_in;
    }
}
