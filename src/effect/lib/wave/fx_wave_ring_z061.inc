/*
 * z061's copy of fx_wave_ring_r1 (b137): the 64-point wobbling ring at z061's offsets. The unused branch of the
 * origin choice reads the point of the ring's target (w->pts30[w->tgt16[sel]]). Same library body for N = 1 as
 * fx_wave_ring (the sel loop, the point counter from 7); the target index is read at the top of the ring body
 * (the original hoists that load into the preheader).
 */
typedef struct FxWaveWork_z061ring {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x30 - 0x24];
    /* 0x030 */ Vec pts30[6];
    /* 0x078 */ u8 pad78[0x198 - 0x78];
    /* 0x198 */ s32 tgt16[16];
    /* 0x1D8 */ u8 pad1D8[0xA18 - 0x1D8];
    /* 0xA18 */ s32 n;
    /* 0xA1C */ u8 padA1C[0xA24 - 0xA1C];
    /* 0xA24 */ s32 spin;
    /* 0xA28 */ u8 padA28[0xA34 - 0xA28];
    /* 0xA34 */ f32 amp2;
    /* 0xA38 */ u8 padA38[0xA52 - 0xA38];
    /* 0xA52 */ u8 flag;
} FxWaveWork_z061ring;

typedef struct FxWaveScratch_z061ring {
    /* 0x0000 */ u8 pad0[0x58C8];
    /* 0x58C8 */ Vec origin[1];
    /* 0x58D4 */ Vec ring[1][64];
    /* 0x5BD4 */ s32 live;
    /* 0x5BD8 */ u8 flag;
} FxWaveScratch_z061ring;

static void fx_wave_ring_z061(FxWaveOuter* a, FxWaveWork_z061ring* w, FxWaveScratch_z061ring* s)
{
    f32 amp;
    f32 sb;
    f32 sa;
    f32 f;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    s32 k;
    s32 n;
    s32 sel;
    s32 p;
    s32 tg;

    a2 = w->spin / 4 * w->frame;
    a1 = w->spin * w->frame;
    n = 7;
    for (sel = 0; sel < 1; sel++) {
        tg = w->tgt16[sel];
        if (w->frame % 2 != 0) {
            amp = w->amp2;
        } else {
            amp = 1.05f * w->amp2;
        }
        p = w->n;
        if (p < 0) {
            s->live = 0;
            p = 0;
        } else {
            s->live = 1;
        }
        if (sel == 0) {
            s->origin[sel] = a->origin;
        } else {
            s->origin[sel] = w->pts30[tg];
        }
        for (k = 0; k < 64; k++) {
            b1 = a1 + n * 0x6385;
            b2 = a2 + n * 0x9364;
            f = (amp * (f32)p) / 16384.0f;
            sb = f * math_sin(b1);
            sa = f * math_sin(b1 + 0x4000);
            s->ring[sel][k].x = sa * math_sin(b2);
            s->ring[sel][k].y = sb;
            s->ring[sel][k].z = sa * math_sin(b2 + 0x4000);
            PSVECAdd(&s->origin[sel], &s->ring[sel][k], &s->ring[sel][k]);
            n++;
        }
        s->flag = w->flag;
    }
}
