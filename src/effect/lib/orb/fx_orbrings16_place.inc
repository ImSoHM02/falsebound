/*
 * Places the 16 rings of 16 orbs of the b078 family (b078, b106, b164): ring i has the progress prog[i]
 * (clamped to 0..0x4000); its centre is moved off the effect position by kB4 * kB8 / 16384 in the direction
 * kAC + kA0 * progress / 16384, it rises by k154 * progress / 16384, its radius is k1C4 plus the progress times
 * (k1C8 + |k1CC * sine of a running seed|) / 16384; orb j sits at the ring angle k1C0 * frame + j / 16 of a turn
 * and has the size k1D0 + progress * (k1D4 + |k1D8 * sine of the seed|) / 16384 (the seed advances by 0x5853 per
 * orb). The ring alpha is amax * k98 / 16384 until the progress reaches 0x3000, then it fades.
 */
typedef struct FxOrbRings16Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x60 - 0x50];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 pad64[0x98 - 0x64];
    /* 0x098 */ s32 k98;
    /* 0x09C */ u8 pad9c[0xA0 - 0x9C];
    /* 0x0A0 */ s32 kA0;
    /* 0x0A4 */ u8 pada4[0xAC - 0xA4];
    /* 0x0AC */ s32 kAC;
    /* 0x0B0 */ u8 padb0[0xB4 - 0xB0];
    /* 0x0B4 */ f32 kB4;
    /* 0x0B8 */ s32 kB8;
    /* 0x0BC */ u8 padbc[0x154 - 0xBC];
    /* 0x154 */ f32 k154;
    /* 0x158 */ u8 pad158[0x17C - 0x158];
    /* 0x17C */ s32 prog[16];
    /* 0x1BC */ u8 pad1bc[0x1C0 - 0x1BC];
    /* 0x1C0 */ s32 spin;
    /* 0x1C4 */ f32 k1C4;
    /* 0x1C8 */ f32 k1C8;
    /* 0x1CC */ f32 k1CC;
    /* 0x1D0 */ f32 k1D0;
    /* 0x1D4 */ f32 k1D4;
    /* 0x1D8 */ f32 k1D8;
    /* 0x1DC */ u8 pad1dc[3];
    /* 0x1DF */ u8 amax;
} FxOrbRings16Work;

typedef struct FxOrbRings16Scratch {
    /* 0x0000 */ u8 pad0[0x34F8];
    /* 0x34F8 */ Vec pos[16][16];
    /* 0x40F8 */ u8 pad40f8[0x4CF8 - 0x40F8];
    /* 0x4CF8 */ f32 size[16][16];
    /* 0x50F8 */ u8 pad50f8[0x54F8 - 0x50F8];
    /* 0x54F8 */ u8 alpha[16];
} FxOrbRings16Scratch;

static void fx_orbrings16_place(void* unused, FxOrbRings16Work* w, FxOrbRings16Scratch* s)
{
    s32 progress;
    Vec offset;
    s32 i;
    s32 j;
    s32 angle;
    s32 base = w->spin * w->frame;
    s32 size_seed = 0x5423;
    s32 alpha_full = (w->amax * w->k98) / 16384;
    f32 radius;
    f32 y;
    f32 shift = (w->kB4 * (f32)w->kB8) / 16384.0f;

    for (i = 0; i < 16; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->k1C4 + ((f32)progress * (w->k1C8 + (f32)fx_fabs(w->k1CC * math_sin(size_seed)))) / 16384.0f;
        angle = w->kAC + (w->kA0 * progress) / 16384;
        y = (w->k154 * (f32)progress) / 16384.0f;
        offset.x = shift * math_sin(angle);
        offset.y = 0.0f;
        offset.z = shift * math_sin(angle + 0x4000);
        for (j = 0; j < 16; j++) {
            angle = base + (j * 0x10000) / 16;
            s->pos[i][j].x = radius * math_sin(angle);
            s->pos[i][j].y = y;
            s->pos[i][j].z = radius * math_sin(angle + 0x4000);
            PSVECAdd(&offset, &s->pos[i][j], &s->pos[i][j]);
            PSVECAdd(&w->pos, &s->pos[i][j], &s->pos[i][j]);
            s->size[i][j] = w->k1D0 + ((f32)progress * (w->k1D4 + (f32)fx_fabs(w->k1D8 * math_sin(size_seed)))) / 16384.0f;
            size_seed += 0x5853;
        }
        if (progress < 0x3000) {
            s->alpha[i] = alpha_full;
        } else {
            s->alpha[i] = (alpha_full * (0x4000 - progress)) / 4096;
        }
    }
}
