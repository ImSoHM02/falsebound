/*
 * b137's copy of fx_wave_helices: twelve helices at b137's offsets; a source position is copied only once (while its
 * mark is still 0), and each helix records in the scratch whether it is live (progress not negative). One point counter
 * from 7 runs on across the helices, as in fx_wave_helices.
 */
typedef struct FxWaveHelicesB137Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x38 - 0x24];
    /* 0x038 */ s32 active[12];
    /* 0x068 */ u8 pad68[0x48C - 0x68];
    /* 0x48C */ Vec helix_pos[12];
    /* 0x51C */ s32 n16[12];
    /* 0x54C */ u8 pad54C[0x550 - 0x54C];
    /* 0x550 */ s16 mark[12];
    /* 0x568 */ s32 spin16;
    /* 0x56C */ u8 pad56C[0x578 - 0x56C];
    /* 0x578 */ f32 amp16[12];
    /* 0x5A8 */ u8 pad5A8[0x65D - 0x5A8];
    /* 0x65D */ u8 alpha31;
} FxWaveHelicesB137Work;

typedef struct FxWaveHelicesB137Scratch {
    /* 0x0000 */ struct {
        u8 pad0[0x34];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[12];
    /* 0x0990 */ u8 pad990[0x2F50 - 0x990];
    /* 0x2F50 */ Vec helix[12][32];
    /* 0x4150 */ s32 live[12];
    /* 0x4180 */ u8 helix_alpha[12];
} FxWaveHelicesB137Scratch;

static void fx_wave_helices_b137(void* unused, FxWaveHelicesB137Work* w, FxWaveHelicesB137Scratch* s)
{
    s32 spin;
    s32 e;
    s32 k;
    s32 turn_a;
    s32 turn_b;
    s32 ang_a;
    s32 ang_b;
    s32 prog;
    s32 pt_seed;
    f32 amp;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;

    spin = w->spin16;
    turn_b = spin / 4 * w->frame;
    turn_a = spin * w->frame;
    for (e = 0; e < 12; e++) {
        if (w->active[e] == 1 && w->mark[e] == 0) {
            w->helix_pos[e] = s->rec[e].v34;
            w->mark[e] = 1;
        }
    }
    pt_seed = 7;
    for (e = 0; e < 12; e++) {
        if (w->frame % 2 != 0) {
            amp = w->amp16[e];
        } else {
            amp = 1.05f * w->amp16[e];
        }
        prog = w->n16[e];
        if (prog < 0) {
            prog = 0;
            s->live[e] = 0;
        } else {
            s->live[e] = 1;
        }
        for (k = 0; k < 32; k++) {
            radius = amp * (f32)prog / 16384.0f;
            ang_a = turn_a + pt_seed * 0x6385;
            ang_b = turn_b + pt_seed * 0x9364;
            pt_y = radius * math_sin(ang_a);
            pt_xz = radius * math_sin(ang_a + 0x4000);
            s->helix[e][k].x = pt_xz * math_sin(ang_b);
            s->helix[e][k].y = pt_y;
            s->helix[e][k].z = pt_xz * math_sin(ang_b + 0x4000);
            PSVECAdd(&w->helix_pos[e], &s->helix[e][k], &s->helix[e][k]);
            pt_seed++;
        }
        if (prog < 0x3000) {
            s->helix_alpha[e] = w->alpha31;
        } else {
            s->helix_alpha[e] = w->alpha31 * (0x4000 - prog) / 4096;
        }
    }
}
