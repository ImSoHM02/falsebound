/*
 * z061's copy of fx_wave_ring_r1 (b137): the 64-point wobbling ring at z061's offsets. The unused branch of the
 * origin choice reads the point of the first ring's target (w->pts30[w->tgt16[0]]).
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
    /* 0x58C8 */ Vec origin;
    /* 0x58D4 */ Vec ring[64];
    /* 0x5BD4 */ s32 live;
    /* 0x5BD8 */ u8 flag;
} FxWaveScratch_z061ring;

static void fx_wave_ring_z061(FxWaveOuter* a, FxWaveWork_z061ring* w, FxWaveScratch_z061ring* s)
{
    f32 amp;
    f32 rad;
    f32 sa;
    f32 sb;
    s32 n;
    s32 sel;
    s32 k;
    s32 a1;
    s32 a2;

    sel = 0;
    a1 = w->spin * w->frame + 0x2B8A3;
    a2 = w->spin / 4 * w->frame + 0x407BC;
    if (w->frame % 2 != 0) {
        amp = w->amp2;
    } else {
        amp = 1.05f * w->amp2;
    }
    n = w->n;
    if (n < 0) {
        s->live = 0;
        n = 0;
    } else {
        s->live = 1;
    }
    if (sel == 0) {
        s->origin = a->origin;
    } else {
        s->origin = w->pts30[w->tgt16[0]];
    }
    rad = amp * (f32)n / 16384.0f;
    for (k = 0; k < 64; k++) {
        sb = rad * fn_800A99F4(a1);
        sa = rad * fn_800A99F4(a1 + 0x4000);
        s->ring[k].x = sa * fn_800A99F4(a2);
        s->ring[k].y = sb;
        s->ring[k].z = sa * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&s->origin, &s->ring[k], &s->ring[k]);
        a1 += 0x6385;
        a2 += 0x9364;
    }
    s->flag = w->flag;
}
