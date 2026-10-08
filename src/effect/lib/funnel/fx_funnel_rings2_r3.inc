/* Retargeted from fx_funnel_rings2 (same code at other offsets and constants). */
/*
 * Two pairs of 17-point circles of the funnel effect: for each of the two
 * stages j, the base height is s->unit * t / 16384 (t = t84 for stage 0 and t7c
 * for stage 1, clamped to 0..0x4000), and the two circles of the stage get
 * radii k[j][i] * m[j] / 16384 (m clamped at 0; scaled by kodd on odd
 * frames); the tables hold radius * sin / cos for angle steps of 0x1000
 * (shifted by phase on odd frames). The stage alphas are the work area's
 * two alphas scaled by `fade` / 16384.
 */
typedef struct FxFnRingsWork_fxfunnelrings2r3 {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s32 frame;
    /* 0x048 */ u8 pad48[0x8];
    /* 0x050 */ f32 kodd;
    /* 0x054 */ u8 pad54[0xC0];
    /* 0x114 */ s32 t7c;
    /* 0x118 */ u8 pad118[0x4];
    /* 0x11C */ s32 t84;
    /* 0x120 */ u8 pad120[0x4];
    /* 0x124 */ s32 m[2];
    /* 0x12C */ u8 pad12C[0x4];
    /* 0x130 */ f32 k[2][2];
    /* 0x140 */ u8 pad140[0x3];
    /* 0x143 */ u8 alpha_a;
    /* 0x144 */ u8 pad144[0x3];
    /* 0x147 */ u8 alpha_b;
    /* 0x148 */ s32 fade;
    /* 0x14C */ u8 pad14C[0x4];
    /* 0x150 */ s32 phase;
} FxFnRingsWork_fxfunnelrings2r3;

typedef struct FxFnRingsScratch_fxfunnelrings2r3 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 unit;
    /* 0x010 */ u8 pad10[0xC];
    /* 0x01C */ Vec stage[2];
    /* 0x034 */ f32 sin_tab[2][2][17];
    /* 0x144 */ f32 cos_tab[2][2][17];
    /* 0x254 */ u8 alpha[2][2];
} FxFnRingsScratch_fxfunnelrings2r3;

static void fx_funnel_rings2_r3(void* unused, FxFnRingsWork_fxfunnelrings2r3* w, FxFnRingsScratch_fxfunnelrings2r3* s)
{
    s32 base;
    s32 i;
    s32 k;
    s32 j;
    s32 a;
    s32 t;
    s32 m;
    f32 r;

    base = 0;
    if (w->frame % 2 != 0) {
        base = w->phase;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            t = w->t84;
        } else {
            t = w->t7c;
        }
        if (t < 0) {
            t = 0;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        m = w->m[j];
        if (m < 0) {
            m = 0;
        }
        s->stage[j].x = 0.0f;
        s->stage[j].y = s->unit * (f32)t / 16384.0f;
        s->stage[j].z = 0.0f;
        for (i = 0; i < 2; i++) {
            r = w->k[j][i] * (f32)m / 16384.0f;
            if (w->frame % 2 != 0) {
                r = r * w->kodd;
            }
            for (k = 0; k <= 16; k++) {
                a = base + (k << 16) / 16;
                s->sin_tab[j][i][k] = r * fn_800A99F4(a);
                s->cos_tab[j][i][k] = r * fn_800A99F4(a + 0x4000);
            }
        }
        s->alpha[0][j] = w->alpha_a * w->fade / 16384;
        s->alpha[1][j] = w->alpha_b * w->fade / 16384;
    }
}
