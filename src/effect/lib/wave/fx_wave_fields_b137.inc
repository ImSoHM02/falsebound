/*
 * b137's copy of fx_wave_fields: twelve fields at b137's offsets; a source position is copied only once (while its
 * valid flag is still 0).
 */
typedef struct FxWaveFieldsB137Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x38 - 0x24];
    /* 0x038 */ s32 active[12];
    /* 0x068 */ u8 pad68[0x338 - 0x68];
    /* 0x338 */ f32 kx;
    /* 0x33C */ f32 ky;
    /* 0x340 */ Vec pos418[12];
    /* 0x3D0 */ s32 valid[12];
    /* 0x400 */ u8 pad400[0x448 - 0x400];
    /* 0x448 */ u8 al578[12];
    /* 0x454 */ s32 phase588;
    /* 0x458 */ s32 prog58c[12];
} FxWaveFieldsB137Work;

typedef struct FxWaveFieldsB137Scratch {
    /* 0x0000 */ struct {
        u8 pad0[0x34];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[12];
    /* 0x0990 */ u8 pad990[0x1684 - 0x990];
    /* 0x1684 */ f32 shape_sin[12][2][33];
    /* 0x22E4 */ f32 shape_cos[12][2][33];
    /* 0x2F44 */ u8 shape_alpha16[12];
} FxWaveFieldsB137Scratch;

static void fx_wave_fields_b137(void* unused, FxWaveFieldsB137Work* w, FxWaveFieldsB137Scratch* s)
{
    s32 base;
    s32 e;
    s32 i;
    s32 k;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 rb;
    f32 ra;
    f32 r;

    if (w->frame % 2 != 0) {
        base = w->phase588;
    } else {
        base = 0;
    }
    for (e = 0; e < 12; e++) {
        if (w->active[e] == 1 && w->valid[e] == 0) {
            w->pos418[e] = s->rec[e].v34;
            w->valid[e] = 1;
        }
    }
    for (e = 0; e < 12; e++) {
        t = w->prog58c[e];
        rb = w->ky * (f32)t / 16384.0f;
        ra = w->kx * (f32)t / 16384.0f;
        if (t < 0x2000) {
            s->shape_alpha16[e] = w->al578[e];
        } else {
            s->shape_alpha16[e] = w->al578[e] * (0x2000 - (t - 0x2000)) / 8192;
        }
        for (k = 0; k <= 32; k++) {
            a = base + (k << 16) / 32;
            sn = math_sin(a);
            cs = math_sin(a + 0x4000);
            for (i = 0; i < 2; i++) {
                r = ra + (f32)i * rb;
                s->shape_sin[e][i][k] = sn * r;
                s->shape_cos[e][i][k] = cs * r;
            }
        }
    }
}
