/*
 * z061's copy of fx_wave_ring_r1 (b137): the 64-point wobbling ring at z061's offsets. The unused branch of the
 * origin choice reads the point of the ring's target (w->pts30[w->tgt16[sel]]). Same library body for N = 1 as
 * fx_wave_ring (the sel loop, the point counter from 7); the target index is read at the top of the ring body.
 */
typedef struct FxWaveRingZ061Work {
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
} FxWaveRingZ061Work;

typedef struct FxWaveRingZ061Scratch {
    /* 0x0000 */ u8 pad0[0x58C8];
    /* 0x58C8 */ Vec origin[1];
    /* 0x58D4 */ Vec ring[1][64];
    /* 0x5BD4 */ s32 live;
    /* 0x5BD8 */ u8 flag;
} FxWaveRingZ061Scratch;

static void fx_wave_ring_z061(FxWaveOuter* a, FxWaveRingZ061Work* w, FxWaveRingZ061Scratch* s)
{
    f32 amp;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;
    s32 turn_a;
    s32 turn_b;
    s32 ang_a;
    s32 ang_b;
    s32 k;
    s32 pt_seed;
    s32 sel;
    s32 prog;
    s32 target;

    turn_b = w->spin / 4 * w->frame;
    turn_a = w->spin * w->frame;
    pt_seed = 7;
    for (sel = 0; sel < 1; sel++) {
        target = w->tgt16[sel];
        if (w->frame % 2 != 0) {
            amp = w->amp2;
        } else {
            amp = 1.05f * w->amp2;
        }
        prog = w->n;
        if (prog < 0) {
            s->live = 0;
            prog = 0;
        } else {
            s->live = 1;
        }
        if (sel == 0) {
            s->origin[sel] = a->origin;
        } else {
            s->origin[sel] = w->pts30[target];
        }
        for (k = 0; k < 64; k++) {
            ang_a = turn_a + pt_seed * 0x6385;
            ang_b = turn_b + pt_seed * 0x9364;
            radius = (amp * (f32)prog) / 16384.0f;
            pt_y = radius * math_sin(ang_a);
            pt_xz = radius * math_sin(ang_a + 0x4000);
            s->ring[sel][k].x = pt_xz * math_sin(ang_b);
            s->ring[sel][k].y = pt_y;
            s->ring[sel][k].z = pt_xz * math_sin(ang_b + 0x4000);
            PSVECAdd(&s->origin[sel], &s->ring[sel][k], &s->ring[sel][k]);
            pt_seed++;
        }
        s->flag = w->flag;
    }
}
