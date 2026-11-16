/*
 * The 16 shape rings of the wave field: first copies the position of every
 * live source (active[e] == 1) from its scratch record and marks it valid;
 * then for each ring e derives the two radii from its progress (kx * prog /
 * 16384 as the phase, plus ky * prog / 16384 for the inner one) and fills the
 * sine / cosine tables of 33 points for both radii (angle step 0x800,
 * shifted by field_phase on odd frames). The alpha ramps down once t reaches
 * 0x2000.
 * The two radii come from a two-pass loop (radius + i * width, i = 0, 1) inside the
 * point loop.
 */
static void fx_wave_fields(void* unused, FxWaveWork* w, FxWaveScratch* s)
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
