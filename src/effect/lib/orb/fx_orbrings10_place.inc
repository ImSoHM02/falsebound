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
    /* 0x158 */ u8 pad158[0x1E0 - 0x158];
    /* 0x1E0 */ s32 prog[10];
    /* 0x208 */ u8 pad208[0x20C - 0x208];
    /* 0x20C */ s32 spin;
    /* 0x210 */ f32 k1C4;
    /* 0x214 */ f32 k1C8;
    /* 0x218 */ f32 k1CC;
    /* 0x21C */ f32 k1D0;
    /* 0x220 */ f32 k1D4;
    /* 0x224 */ f32 k1D8;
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
    Vec off;
    s32 q;
    s32 i;
    s32 j;
    s32 u;
    s32 t;
    s32 base = w->spin * w->frame;
    s32 c = 0x5423;
    s32 al = (w->amax * w->k98) / 16384;
    f32 r;
    f32 y;
    f32 d = (w->kB4 * (f32)w->kB8) / 16384.0f;

    for (i = 0; i < 10; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = w->k1C4 + ((f32)q * (w->k1C8 + (f32)fx_fabs(w->k1CC * fn_800A99F4(c)))) / 16384.0f;
        t = w->kAC + (w->kA0 * q) / 16384;
        y = (w->k154 * (f32)q) / 16384.0f;
        off.x = d * fn_800A99F4(t);
        off.y = 0.0f;
        off.z = d * fn_800A99F4(t + 0x4000);
        for (j = 0; j < 10; j++) {
            u = base + (j * 0x10000) / 10;
            s->pos[i][j].x = r * fn_800A99F4(u);
            s->pos[i][j].y = y;
            s->pos[i][j].z = r * fn_800A99F4(u + 0x4000);
            PSVECAdd(&off, &s->pos[i][j], &s->pos[i][j]);
            PSVECAdd(&w->pos, &s->pos[i][j], &s->pos[i][j]);
            s->size[i][j] = w->k1D0 + ((f32)q * (w->k1D4 + (f32)fx_fabs(w->k1D8 * fn_800A99F4(c)))) / 16384.0f;
            c += 0x5853;
        }
        if (q < 0x3000) {
            s->alpha[i] = al;
        } else {
            s->alpha[i] = (al * (0x4000 - q)) / 4096;
        }
    }
}
