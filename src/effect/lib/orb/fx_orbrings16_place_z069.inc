/* Same code as fx_orbrings16_place, with other field offsets and constants. */
/*
 * Places the 16 rings of 16 orbs of the b078 family (b078, b106, b164): ring i has the progress prog[i]
 * (clamped to 0..0x4000); its centre is moved off the effect position by kB4 * kB8 / 16384 in the direction
 * kAC + kA0 * progress / 16384, it rises by k154 * progress / 16384, its radius is k1C4 plus the progress times
 * (k1C8 + |k1CC * sine of a running seed|) / 16384; orb j sits at the ring angle k1C0 * frame + j / 16 of a turn
 * and has the size k1D0 + progress * (k1D4 + |k1D8 * sine of the seed|) / 16384 (the seed advances by 0x5853 per
 * orb). The ring alpha is amax * k98 / 16384 until the progress reaches 0x3000, then it fades.
 */
typedef struct FxOrbrings16PlaceZ069Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ Vec pos;
    /* 0x054 */ u8 pad54[0x10];
    /* 0x064 */ s32 frame;
    /* 0x068 */ u8 pad68[0xA0];
    /* 0x108 */ s32 k98;
    /* 0x10C */ u8 pad10C[0x4];
    /* 0x110 */ s32 kA0;
    /* 0x114 */ u8 pad114[0x8];
    /* 0x11C */ s32 kAC;
    /* 0x120 */ u8 pad120[0x4];
    /* 0x124 */ f32 kB4;
    /* 0x128 */ s32 kB8;
    /* 0x12C */ u8 pad12C[0x74];
    /* 0x1A0 */ f32 k154;
    /* 0x1A4 */ u8 pad1A4[0x88];
    /* 0x22C */ s32 prog[8];
    /* 0x24C */ u8 pad24C[0x4];
    /* 0x250 */ s32 spin;
    /* 0x254 */ f32 k1C4;
    /* 0x258 */ f32 k1C8;
    /* 0x25C */ f32 k1CC;
    /* 0x260 */ f32 k1D0;
    /* 0x264 */ f32 k1D4;
    /* 0x268 */ f32 k1D8;
    /* 0x26C */ u8 pad26C[0x3];
    /* 0x26F */ u8 amax;
} FxOrbrings16PlaceZ069Work;

typedef struct FxOrbrings16PlaceZ069Scratch {
    /* 0x000 */ u8 pad0[0x5320];
    /* 0x5320 */ Vec pos[8][8];
    /* 0x5620 */ f32 size[8][8];
    /* 0x5720 */ u8 alpha[8];
} FxOrbrings16PlaceZ069Scratch;

static void fx_orbrings16_place_z069(void* unused, FxOrbrings16PlaceZ069Work* w, FxOrbrings16PlaceZ069Scratch* s)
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

    for (i = 0; i < 8; i++) {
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
        for (j = 0; j < 8; j++) {
            angle = base + (j * 0x10000) / 8;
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
