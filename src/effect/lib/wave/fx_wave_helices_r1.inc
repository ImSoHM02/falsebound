/* Same code as fx_wave_helices, with other field offsets and constants. */
/*
 * Sixteen copies of the wave ring's helix (see fx_wave_ring) of 32 points
 * each: first the position of every live source (active[e] == 1) is copied
 * from its scratch record. Then helix e is built from its progress n16[e]
 * (clamped at 0) and amp16[e] (scaled by 1.05 on even frames), and moved
 * to its source's position. The angles come from one point counter pt_seed that
 * starts at 7 and runs on across the helices (helix e starts at point
 * 7 + 32 e). The alpha (alpha31) fades out from prog = 0x3000.
 */
typedef struct FxWaveHelicesR1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x1C0];
    /* 0x1E4 */ s32 active[16];
    /* 0x224 */ u8 pad224[0x558];
    /* 0x77C */ Vec helix_pos[16];
    /* 0x83C */ s32 n16[16];
    /* 0x87C */ u8 pad87C[0x4];
    /* 0x880 */ s16 mark[16];
    /* 0x8A0 */ s32 spin16;
    /* 0x8A4 */ u8 pad8A4[0xC];
    /* 0x8B0 */ f32 amp16[16];
    /* 0x8F0 */ u8 pad8F0[0xED];
    /* 0x9DD */ u8 alpha31;
} FxWaveHelicesR1Work;

typedef struct FxWaveHelicesR1Scratch {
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
} FxWaveHelicesR1Scratch;

static void fx_wave_helices_r1(void* unused, FxWaveHelicesR1Work* w, FxWaveHelicesR1Scratch* s)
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
    for (e = 0; e < 16; e++) {
        if (w->active[e] == 1) {
            w->helix_pos[e] = s->rec[e].v34;
            w->mark[e] = 1;
        }
    }
    pt_seed = 7;
    for (e = 0; e < 16; e++) {
        if (w->frame % 2 != 0) {
            amp = w->amp16[e];
        } else {
            amp = 1.05f * w->amp16[e];
        }
        prog = w->n16[e];
        if (prog < 0) {
            prog = 0;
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
