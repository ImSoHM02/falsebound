/* Retargeted from fx_wave_helices (same code at other offsets and constants). */
/*
 * Sixteen copies of the wave ring's helix (see fx_wave_ring) of 32 points
 * each: first the position of every live source (active[e] == 1) is copied
 * from its scratch record; then helix e is built from its progress n16[e]
 * (clamped at 0) and amp16[e] (scaled by 1.05 on even frames), with the start
 * angles shifted by a fixed step per helix, and moved to its source's
 * position. The alpha (alpha31) fades out from n = 0x3000.
 */
typedef struct FxWaveWork_fxwavehelicesr1 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x1C0];
    /* 0x1E4 */ s32 active[16];
    /* 0x224 */ u8 pad224[0x558];
    /* 0x77C */ Vec pos5d0[16];
    /* 0x83C */ s32 n16[16];
    /* 0x87C */ u8 pad87C[0x4];
    /* 0x880 */ s16 mark[16];
    /* 0x8A0 */ s32 spin16;
    /* 0x8A4 */ u8 pad8A4[0xC];
    /* 0x8B0 */ f32 amp16[16];
    /* 0x8F0 */ u8 pad8F0[0xED];
    /* 0x9DD */ u8 alpha31;
} FxWaveWork_fxwavehelicesr1;

typedef struct FxWaveScratch_fxwavehelicesr1 {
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
    /* 0xD04 */ u8 padD04[0x3264];
    /* 0x3F68 */ Vec helix[16][32];
    /* 0x5768 */ u8 pad5768[0x40];
    /* 0x57A8 */ u8 helix_alpha[16];
} FxWaveScratch_fxwavehelicesr1;

static void fx_wave_helices_r1(void* unused, FxWaveWork_fxwavehelicesr1* w, FxWaveScratch_fxwavehelicesr1* s)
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
        if (w->active[i * 4] == 1) {
            w->pos5d0[i * 4] = s->rec[i * 4].v34;
            w->mark[i * 4] = 1;
        }
        if (w->active[i * 4 + 1] == 1) {
            w->pos5d0[i * 4 + 1] = s->rec[i * 4 + 1].v34;
            w->mark[i * 4 + 1] = 1;
        }
        if (w->active[i * 4 + 2] == 1) {
            w->pos5d0[i * 4 + 2] = s->rec[i * 4 + 2].v34;
            w->mark[i * 4 + 2] = 1;
        }
        if (w->active[i * 4 + 3] == 1) {
            w->pos5d0[i * 4 + 3] = s->rec[i * 4 + 3].v34;
            w->mark[i * 4 + 3] = 1;
        }
    }
    for (e = 0; e < 16; e++) {
        if (w->frame % 2 != 0) {
            amp = w->amp16[e];
        } else {
            amp = 1.05f * w->amp16[e];
        }
        n = w->n16[e];
        if (n < 0) {
            n = 0;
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
