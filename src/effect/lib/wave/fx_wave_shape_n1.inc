/* Retargeted from fx_wave_shape; unlike it, the fade is written 0x2000 - (t - 0x2000) (addi + subfic) and k, rb are declared before base, ra. */
/*
 * Cross-section of the wave ring: 33 points round a circle (angle step
 * 0x800, shifted by phase2 on odd frames). With the progress t (0..0x4000)
 * the outer radius is ka * t / 16384 and the inner one that plus kb * t /
 * 16384; the tables hold radius * sin / radius * cos of each angle. The
 * alpha follows t: ramps up over the first half, down over the second.
 */
typedef struct FxWaveWork_fxwaveshapen1 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x9CC];
    /* 0x9F0 */ f32 ka;
    /* 0x9F4 */ f32 kb;
    /* 0x9F8 */ u8 pad9F8[0x6];
    /* 0x9FE */ u8 alpha;
    /* 0x9FF */ u8 pad9FF;
    /* 0xA00 */ s32 phase2;
    /* 0xA04 */ s32 t;
} FxWaveWork_fxwaveshapen1;

typedef struct FxWaveScratch_fxwaveshapen1 {
    /* 0x000 */ Vec org;             /* the shape's centre (the original adds this, not the work's +0x14) */
    /* 0x00C */ u8 pad0c[0x5F50];
    /* 0x5F5C */ Vec point0;
    /* 0x5F68 */ f32 out_sin[33];
    /* 0x5FEC */ f32 in_sin[33];
    /* 0x6070 */ f32 out_cos[33];
    /* 0x60F4 */ f32 in_cos[33];
    /* 0x6178 */ u8 shape_alpha;
} FxWaveScratch_fxwaveshapen1;

static void fx_wave_shape_n1(void* unused, FxWaveWork_fxwaveshapen1* w, FxWaveScratch_fxwaveshapen1* s)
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
    PSVECAdd(&s->org, &s->point0, &s->point0);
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
        s->out_sin[k] = sn * r_out;
        s->out_cos[k] = cs * r_out;
        s->in_sin[k] = sn * r_in;
        s->in_cos[k] = cs * r_in;
    }
}
