/*
 * The 10 rings of 10 orbs of the b078 family: fx_orbrings16_place with ten rings of ten orbs and the ring
 * parameters at +0x20C (drawn by fx_orbs100_draw).
 */
typedef struct FxOrbRings10Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x60 - 0x50];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 pad64[0x98 - 0x64];
    /* 0x098 */ s32 fade;
    /* 0x09C */ u8 pad9c[0xA0 - 0x9C];
    /* 0x0A0 */ s32 shift_turn;
    /* 0x0A4 */ u8 pada4[0xAC - 0xA4];
    /* 0x0AC */ s32 shift_angle;
    /* 0x0B0 */ u8 padb0[0xB4 - 0xB0];
    /* 0x0B4 */ f32 shift_dist;
    /* 0x0B8 */ s32 shift_scale;
    /* 0x0BC */ u8 padbc[0x154 - 0xBC];
    /* 0x154 */ f32 rise;
    /* 0x158 */ u8 pad158[0x1E0 - 0x158];
    /* 0x1E0 */ s32 prog[10];
    /* 0x208 */ u8 pad208[0x20C - 0x208];
    /* 0x20C */ s32 spin;
    /* 0x210 */ f32 radius_base;
    /* 0x214 */ f32 radius_swing;
    /* 0x218 */ f32 radius_wobble;
    /* 0x21C */ f32 size_base;
    /* 0x220 */ f32 size_swing;
    /* 0x224 */ f32 size_wobble;
    /* 0x228 */ u8 pad228[3];
    /* 0x22B */ u8 amax;
} FxOrbRings10Work;

typedef struct FxOrbRings10Scratch {
    /* 0x0000 */ u8 pad0[0x5518];
    /* 0x5518 */ Vec pos[10][10];
    /* 0x59C8 */ f32 size[10][10];
    /* 0x5B58 */ u8 alpha[10];
} FxOrbRings10Scratch;

static void fx_orbrings10_place(void* unused, FxOrbRings10Work* w, FxOrbRings10Scratch* s)
{
    Vec offset;
    s32 progress;
    s32 i;
    s32 j;
    s32 angle;
    s32 shift_angle;
    s32 base = w->spin * w->frame;
    s32 size_seed = 0x5423;
    s32 alpha_full = (w->amax * w->fade) / 16384;
    f32 radius;
    f32 y;
    f32 shift = (w->shift_dist * (f32)w->shift_scale) / 16384.0f;

    for (i = 0; i < 10; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->radius_base + ((f32)progress * (w->radius_swing + (f32)fx_fabs(w->radius_wobble * math_sin(size_seed)))) / 16384.0f;
        shift_angle = w->shift_angle + (w->shift_turn * progress) / 16384;
        y = (w->rise * (f32)progress) / 16384.0f;
        offset.x = shift * math_sin(shift_angle);
        offset.y = 0.0f;
        offset.z = shift * math_sin(shift_angle + 0x4000);
        for (j = 0; j < 10; j++) {
            angle = base + (j * 0x10000) / 10;
            s->pos[i][j].x = radius * math_sin(angle);
            s->pos[i][j].y = y;
            s->pos[i][j].z = radius * math_sin(angle + 0x4000);
            PSVECAdd(&offset, &s->pos[i][j], &s->pos[i][j]);
            PSVECAdd(&w->pos, &s->pos[i][j], &s->pos[i][j]);
            s->size[i][j] = w->size_base + ((f32)progress * (w->size_swing + (f32)fx_fabs(w->size_wobble * math_sin(size_seed)))) / 16384.0f;
            size_seed += 0x5853;
        }
        if (progress < 0x3000) {
            s->alpha[i] = alpha_full;
        } else {
            s->alpha[i] = (alpha_full * (0x4000 - progress)) / 4096;
        }
    }
}
