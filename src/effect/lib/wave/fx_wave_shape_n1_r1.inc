/* Same code as fx_wave_shape_n1, with other field offsets and constants. */
/* Same code as fx_wave_shape, with other field offsets and constants. */
/*
 * Cross-section of the wave ring: 33 points round a circle (angle step
 * 0x800, shifted by phase2 on odd frames). With the progress t (0..0x4000)
 * the outer radius is ka * t / 16384 and the inner one that plus kb * t /
 * 16384; the tables hold radius * sin / radius * cos of each angle. The
 * alpha follows t: ramps up over the first half, down over the second.
 */
typedef struct FxWaveShapeN1R1Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x76C];
    /* 0x790 */ f32 ka;
    /* 0x794 */ f32 kb;
    /* 0x798 */ u8 pad798[0x6];
    /* 0x79E */ u8 alpha;
    /* 0x79F */ u8 pad79F;
    /* 0x7A0 */ s32 phase2;
    /* 0x7A4 */ s32 t;
} FxWaveShapeN1R1Work;

typedef struct FxWaveShapeN1R1Scratch {
    /* 0x000 */ Vec org;             /* the shape's centre (the original adds this, not the work's +0x14) */
    /* 0x00C */ u8 pad0c[0x46C8];
    /* 0x46D4 */ Vec point0;
    /* 0x46E0 */ f32 out_sin[17];
    /* 0x4724 */ f32 in_sin[17];
    /* 0x4768 */ f32 out_cos[17];
    /* 0x47AC */ f32 in_cos[17];
    /* 0x47F0 */ u8 shape_alpha;
} FxWaveShapeN1R1Scratch;

static void fx_wave_shape_n1_r1(void* unused, FxWaveShapeN1R1Work* w, FxWaveShapeN1R1Scratch* s)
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
    PSVECAdd(&s->org, &s->point0, &s->point0);
    for (k = 0; k <= 16; k++) {
        angle = phase + (k << 16) / 16;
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
        s->out_sin[k] = sin_a * r_out;
        s->out_cos[k] = cos_a * r_out;
        s->in_sin[k] = sin_a * r_in;
        s->in_cos[k] = cos_a * r_in;
    }
}
