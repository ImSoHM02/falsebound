/* Same code as fx_orbrings16_place_z069, with other field offsets and constants. */
/* Same code as fx_orbrings16_place, with other field offsets and constants. */
/*
 * Places the 16 rings of 16 orbs of the b078 family (b078, b106, b164): ring i has the progress prog[i]
 * (clamped to 0..0x4000); its centre is moved off the effect position by shift_dist * shift_scale / 16384 in the
 * direction shift_angle + shift_turn * progress / 16384, it rises by rise * progress / 16384, its radius is radius_base
 * plus the progress times (radius_swing + |radius_wobble * sine of a running seed|) / 16384; orb j sits at the ring
 * angle spin * frame + j / 16 of a turn and has the size size_base + progress * (size_swing + |size_wobble * sine of
 * the seed|) / 16384 (the seed advances by 0x5853 per orb). The ring alpha is amax * fade / 16384 until the progress
 * reaches 0x3000, then it fades.
 */
typedef struct FxOrbrings16PlaceZ069R2Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ Vec pos;
    /* 0x054 */ u8 pad54[0x10];
    /* 0x064 */ s32 frame;
    /* 0x068 */ u8 pad68[0xA0];
    /* 0x108 */ s32 fade;
    /* 0x10C */ u8 pad10C[0x4];
    /* 0x110 */ s32 shift_turn;
    /* 0x114 */ u8 pad114[0x8];
    /* 0x11C */ s32 shift_angle;
    /* 0x120 */ u8 pad120[0x4];
    /* 0x124 */ f32 shift_dist;
    /* 0x128 */ s32 shift_scale;
    /* 0x12C */ u8 pad12C[0x58];
    /* 0x184 */ f32 rise;
    /* 0x188 */ u8 pad188[0x88];
    /* 0x210 */ s32 prog[10];
    /* 0x238 */ u8 pad238[0x4];
    /* 0x23C */ s32 spin;
    /* 0x240 */ f32 radius_base;
    /* 0x244 */ f32 radius_swing;
    /* 0x248 */ f32 radius_wobble;
    /* 0x24C */ f32 size_base;
    /* 0x250 */ f32 size_swing;
    /* 0x254 */ f32 size_wobble;
    /* 0x258 */ u8 pad258[0x3];
    /* 0x25B */ u8 amax;
} FxOrbrings16PlaceZ069R2Work;

typedef struct FxOrbrings16PlaceZ069R2Scratch {
    /* 0x000 */ u8 pad0[0x35C0];
    /* 0x35C0 */ Vec pos[10][8];
    /* 0x3980 */ f32 size[10][8];
    /* 0x3AC0 */ u8 alpha[10];
} FxOrbrings16PlaceZ069R2Scratch;

static void fx_orbrings16_place_z069_r2(void* unused, FxOrbrings16PlaceZ069R2Work* w, FxOrbrings16PlaceZ069R2Scratch* s)
{
    s32 progress;
    Vec offset;
    s32 i;
    s32 j;
    s32 angle;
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
        angle = w->shift_angle + (w->shift_turn * progress) / 16384;
        y = (w->rise * (f32)progress) / 16384.0f;
        offset.x = shift * math_sin(angle);
        offset.y = 0.0f;
        offset.z = shift * math_sin(angle + 0x4000);
        for (j = 0; j < 8; j++) {
            angle = base + (j * 0x10000) / 8;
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
