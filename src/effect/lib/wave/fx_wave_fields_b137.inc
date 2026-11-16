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
    /* 0x340 */ Vec field_pos[12];
    /* 0x3D0 */ s32 valid[12];
    /* 0x400 */ u8 pad400[0x448 - 0x400];
    /* 0x448 */ u8 field_alpha[12];
    /* 0x454 */ s32 field_phase;
    /* 0x458 */ s32 field_prog[12];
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
    s32 phase;
    s32 e;
    s32 i;
    s32 k;
    s32 angle;
    s32 prog;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 radius;
    f32 ring_r;

    if (w->frame % 2 != 0) {
        phase = w->field_phase;
    } else {
        phase = 0;
    }
    for (e = 0; e < 12; e++) {
        if (w->active[e] == 1 && w->valid[e] == 0) {
            w->field_pos[e] = s->rec[e].v34;
            w->valid[e] = 1;
        }
    }
    for (e = 0; e < 12; e++) {
        prog = w->field_prog[e];
        width = w->ky * (f32)prog / 16384.0f;
        radius = w->kx * (f32)prog / 16384.0f;
        if (prog < 0x2000) {
            s->shape_alpha16[e] = w->field_alpha[e];
        } else {
            s->shape_alpha16[e] = w->field_alpha[e] * (0x2000 - (prog - 0x2000)) / 8192;
        }
        for (k = 0; k <= 32; k++) {
            angle = phase + (k << 16) / 32;
            sin_a = math_sin(angle);
            cos_a = math_sin(angle + 0x4000);
            for (i = 0; i < 2; i++) {
                ring_r = radius + (f32)i * width;
                s->shape_sin[e][i][k] = sin_a * ring_r;
                s->shape_cos[e][i][k] = cos_a * ring_r;
            }
        }
    }
}
