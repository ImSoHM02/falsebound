/*
 * b137's copy of fx_wave_helices: twelve helices at b137's offsets; a source position is copied only once (while its
 * mark is still 0), and each helix records in the scratch whether it is live (progress not negative).
 */
typedef struct FxWaveWork_b137h {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x38 - 0x24];
    /* 0x038 */ s32 active[12];
    /* 0x068 */ u8 pad68[0x48C - 0x68];
    /* 0x48C */ Vec pos5d0[12];
    /* 0x51C */ s32 n16[12];
    /* 0x54C */ u8 pad54C[0x550 - 0x54C];
    /* 0x550 */ s16 mark[12];
    /* 0x568 */ s32 spin16;
    /* 0x56C */ u8 pad56C[0x578 - 0x56C];
    /* 0x578 */ f32 amp16[12];
    /* 0x5A8 */ u8 pad5A8[0x65D - 0x5A8];
    /* 0x65D */ u8 alpha31;
} FxWaveWork_b137h;

typedef struct FxWaveScratch_b137h {
    /* 0x0000 */ struct {
        u8 pad0[0x34];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[12];
    /* 0x0990 */ u8 pad990[0x2F50 - 0x990];
    /* 0x2F50 */ Vec helix[12][32];
    /* 0x4150 */ s32 live[12];
    /* 0x4180 */ u8 helix_alpha[12];
} FxWaveScratch_b137h;

static void fx_wave_helices_b137(void* unused, FxWaveWork_b137h* w, FxWaveScratch_b137h* s)
{
    s32 spin;
    s32 i;
    s32 e;
    s32 k;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    s32 n;
    f32 amp;
    f32 rad;
    f32 sa;
    f32 sb;

    spin = w->spin16;
    b1 = spin * w->frame + 0x2B8A3;
    b2 = spin / 4 * w->frame + 0x407BC;
    for (i = 0; i < 4; i++) {
        if (w->active[i * 3] == 1 && w->mark[i * 3] == 0) {
            w->pos5d0[i * 3] = s->rec[i * 3].v34;
            w->mark[i * 3] = 1;
        }
        if (w->active[i * 3 + 1] == 1 && w->mark[i * 3 + 1] == 0) {
            w->pos5d0[i * 3 + 1] = s->rec[i * 3 + 1].v34;
            w->mark[i * 3 + 1] = 1;
        }
        if (w->active[i * 3 + 2] == 1 && w->mark[i * 3 + 2] == 0) {
            w->pos5d0[i * 3 + 2] = s->rec[i * 3 + 2].v34;
            w->mark[i * 3 + 2] = 1;
        }
    }
    for (e = 0; e < 12; e++) {
        if (w->frame % 2 != 0) {
            amp = w->amp16[e];
        } else {
            amp = 1.05f * w->amp16[e];
        }
        n = w->n16[e];
        if (n < 0) {
            n = 0;
            s->live[e] = 0;
        } else {
            s->live[e] = 1;
        }
        rad = amp * (f32)n / 16384.0f;
        a1 = b1;
        a2 = b2;
        for (k = 0; k < 32; k++) {
            sb = rad * fn_800A99F4(a1);
            sa = rad * fn_800A99F4(a1 + 0x4000);
            s->helix[e][k].x = sa * fn_800A99F4(a2);
            s->helix[e][k].y = sb;
            s->helix[e][k].z = sa * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&w->pos5d0[e], &s->helix[e][k], &s->helix[e][k]);
            a1 += 0x6385;
            a2 += 0x9364;
        }
        if (n < 0x3000) {
            s->helix_alpha[e] = w->alpha31;
        } else {
            s->helix_alpha[e] = w->alpha31 * (0x4000 - n) / 4096;
        }
        b1 += 0x6385;
        b2 += 0x9364;
    }
}
