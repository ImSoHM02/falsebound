/* Retargeted from fx_orbrings16_place_z069 (same code at other offsets and constants). */
/* Retargeted from fx_orbrings16_place (same code at other offsets and constants). */
/*
 * Places the 16 rings of 16 orbs of the b078 family (b078, b106, b164): ring i has the progress prog[i]
 * (clamped to 0..0x4000); its centre is moved off the effect position by kB4 * kB8 / 16384 in the direction
 * kAC + kA0 * progress / 16384, it rises by k154 * progress / 16384, its radius is k1C4 plus the progress times
 * (k1C8 + |k1CC * sine of a running seed|) / 16384; orb j sits at the ring angle k1C0 * frame + j / 16 of a turn
 * and has the size k1D0 + progress * (k1D4 + |k1D8 * sine of the seed|) / 16384 (the seed advances by 0x5853 per
 * orb). The ring alpha is amax * k98 / 16384 until the progress reaches 0x3000, then it fades.
 */
typedef struct FxOrbRings16Work_fxorbrings16placez069_fxorbrings16placez069r2 {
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
    /* 0x12C */ u8 pad12C[0x58];
    /* 0x184 */ f32 k154;
    /* 0x188 */ u8 pad188[0x88];
    /* 0x210 */ s32 prog[10];
    /* 0x238 */ u8 pad238[0x4];
    /* 0x23C */ s32 spin;
    /* 0x240 */ f32 k1C4;
    /* 0x244 */ f32 k1C8;
    /* 0x248 */ f32 k1CC;
    /* 0x24C */ f32 k1D0;
    /* 0x250 */ f32 k1D4;
    /* 0x254 */ f32 k1D8;
    /* 0x258 */ u8 pad258[0x3];
    /* 0x25B */ u8 amax;
} FxOrbRings16Work_fxorbrings16placez069_fxorbrings16placez069r2;

typedef struct FxOrbRings16Scratch_fxorbrings16placez069_fxorbrings16placez069r2 {
    /* 0x000 */ u8 pad0[0x35C0];
    /* 0x35C0 */ Vec pos[8][8];
    /* 0x38C0 */ u8 pad38C0[0xC0];
    /* 0x3980 */ f32 size[8][8];
    /* 0x3A80 */ u8 pad3A80[0x40];
    /* 0x3AC0 */ u8 alpha[8];
} FxOrbRings16Scratch_fxorbrings16placez069_fxorbrings16placez069r2;

static void fx_orbrings16_place_z069_r2(void* unused, FxOrbRings16Work_fxorbrings16placez069_fxorbrings16placez069r2* w, FxOrbRings16Scratch_fxorbrings16placez069_fxorbrings16placez069r2* s)
{
    s32 q;
    Vec off;
    s32 i;
    s32 j;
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
            t = base + (j * 0x10000) / 8;
            s->pos[i][j].x = r * fn_800A99F4(t);
            s->pos[i][j].y = y;
            s->pos[i][j].z = r * fn_800A99F4(t + 0x4000);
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
