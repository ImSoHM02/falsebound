/* Same code as fx_wave_fields, with other field offsets and constants. */
/*
 * The 16 shape rings of the wave field: first copies the position of every
 * live source (active[e] == 1) from its scratch record and marks it valid;
 * then for each ring e derives the two radii from its progress (kx * prog /
 * 16384 as the phase, plus ky * prog / 16384 for the inner one) and fills the
 * sine / cosine tables of 33 points for both radii (angle step 0x800,
 * shifted by field_phase on odd frames). The alpha ramps down once t reaches
 * 0x2000.
 */
typedef struct FxWaveFieldsR1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x1C0];
    /* 0x1E4 */ s32 active[16];
    /* 0x224 */ u8 pad224[0x398];
    /* 0x5BC */ f32 kx;
    /* 0x5C0 */ f32 ky;
    /* 0x5C4 */ Vec field_pos[16];
    /* 0x684 */ s32 valid[16];
    /* 0x6C4 */ u8 pad6C4[0x60];
    /* 0x724 */ u8 field_alpha[16];
    /* 0x734 */ s32 field_phase;
    /* 0x738 */ s32 field_prog[16];
} FxWaveFieldsR1Work;

typedef struct FxWaveFieldsR1Scratch {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ struct {
        Vec src;
        Vec dst;
        Vec dir;
        f32 k24;
        u8 pad28[0x34 - 0x28];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[16];
    /* 0xD04 */ u8 padD04[0x1154];
    /* 0x1E58 */ f32 shape_sin[16][2][33];
    /* 0x2ED8 */ f32 shape_cos[16][2][33];
    /* 0x3F58 */ u8 shape_alpha16[16];
} FxWaveFieldsR1Scratch;

static void fx_wave_fields_r1(void* unused, FxWaveFieldsR1Work* w, FxWaveFieldsR1Scratch* s)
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
    for (e = 0; e < 16; e++) {
        if (w->active[e] == 1) {
            w->field_pos[e] = s->rec[e].v34;
            w->valid[e] = 1;
        }
    }
    for (e = 0; e < 16; e++) {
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
