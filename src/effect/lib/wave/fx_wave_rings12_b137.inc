/*
 * b137's twelve rings (fx_wave_rings16_r1 without the alpha fade): ring e copies its position from its scratch
 * record, derives its two radii from its progress and fills the sine and cosine tables of 17 points per radius.
 */
typedef struct FxWaveRings12B137Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x1F0 - 0x24];
    /* 0x1F0 */ Vec pos[12];
    /* 0x280 */ f32 ra16[12];
    /* 0x2B0 */ f32 rb16[12];
    /* 0x2E0 */ f32 k0;
    /* 0x2E4 */ f32 k1;
    /* 0x2E8 */ f32 k2;
    /* 0x2EC */ f32 k3;
    /* 0x2F0 */ u8 pad2F0[0x2FC - 0x2F0];
    /* 0x2FC */ s32 ph;
    /* 0x300 */ f32 phamp;
    /* 0x304 */ s32 prog16[12];
} FxWaveRings12B137Work;

typedef struct FxWaveRings12B137Scratch {
    /* 0x0000 */ struct {
        u8 pad0[0x34];
        Vec v34;
        u8 pad40[0xCC - 0x40];
    } rec[12];
    /* 0x0990 */ u8 pad990[0x9C4 - 0x990];
    /* 0x09C4 */ f32 sin16[12][2][17];
    /* 0x1024 */ f32 cos16[12][2][17];
} FxWaveRings12B137Scratch;

static void fx_wave_rings12_b137(void* unused, FxWaveRings12B137Work* w, FxWaveRings12B137Scratch* s)
{
    f32 amp;
    s32 e;
    s32 m;
    s32 phase;
    s32 k;
    s32 angle;
    f32 radius;

    phase = 0;
    amp = 1.0f;
    if (w->frame % 2 != 0) {
        phase = w->ph;
        amp = w->phamp;
    }
    for (e = 0; e < 12; e++) {
        w->pos[e] = s->rec[e].v34;
        w->ra16[e] = w->k0 + w->k2 * (f32)w->prog16[e] / 16384.0f;
        w->rb16[e] = w->k1 + w->k3 * (f32)w->prog16[e] / 16384.0f;
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                radius = w->ra16[e] * amp;
            } else {
                radius = w->rb16[e] * amp;
            }
            for (k = 0; k <= 16; k++) {
                angle = phase + (k << 16) / 16;
                s->sin16[e][m][k] = radius * math_sin(angle);
                s->cos16[e][m][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
