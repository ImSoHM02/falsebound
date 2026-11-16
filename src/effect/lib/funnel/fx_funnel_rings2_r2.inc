/* Same code as fx_funnel_rings2, with other field offsets and constants. */
/*
 * Two pairs of 17-point circles of the funnel effect: for each of the two
 * stages j, the base height is s->unit * rise / 16384 (rise = sweep_start for stage 0 and sweep_end
 * for stage 1, clamped to 0..0x4000), and the two circles of the stage get
 * radii k[j][i] * grow[j] / 16384 (grow clamped at 0; scaled by kodd on odd
 * frames). The tables hold radius * sin / cos for angle steps of 0x1000
 * (shifted by phase on odd frames). The stage alphas are the work area's
 * two alphas scaled by `fade` / 16384.
 */
typedef struct FxFunnelRings2R2Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x8];
    /* 0x05C */ f32 flicker_scale;
    /* 0x060 */ u8 pad60[0x3C];
    /* 0x09C */ s32 sweep_end;
    /* 0x0A0 */ u8 padA0[0x4];
    /* 0x0A4 */ s32 sweep_start;
    /* 0x0A8 */ u8 padA8[0x4];
    /* 0x0AC */ s32 m[2];
    /* 0x0B4 */ u8 padB4[0x4];
    /* 0x0B8 */ f32 k[2][2];
    /* 0x0C8 */ u8 padC8[0x3];
    /* 0x0CB */ u8 alpha_a;
    /* 0x0CC */ u8 padCC[0x3];
    /* 0x0CF */ u8 alpha_b;
    /* 0x0D0 */ s32 fade;
    /* 0x0D4 */ u8 padD4[0x4];
    /* 0x0D8 */ s32 phase;
} FxFunnelRings2R2Work;

typedef struct FxFunnelRings2R2Scratch {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 unit;
    /* 0x01C */ u8 pad1C[0xD14];
    /* 0xD30 */ Vec stage[2];
    /* 0xD48 */ f32 sin_tab[2][2][17];
    /* 0xE58 */ f32 cos_tab[2][2][17];
    /* 0xF68 */ u8 alpha[2][2];
} FxFunnelRings2R2Scratch;

static void fx_funnel_rings2_r2(void* unused, FxFunnelRings2R2Work* w, FxFunnelRings2R2Scratch* s)
{
    s32 j;
    s32 i;
    s32 k;
    s32 base;
    s32 angle;
    s32 rise;
    s32 grow;
    f32 radius;

    base = 0;
    if (w->frame % 2 != 0) {
        base = w->phase;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            rise = w->sweep_start;
        } else {
            rise = w->sweep_end;
        }
        if (rise < 0) {
            rise = 0;
        } else if (rise > 0x4000) {
            rise = 0x4000;
        }
        grow = w->m[j];
        if (grow < 0) {
            grow = 0;
        }
        s->stage[j].x = 0.0f;
        s->stage[j].y = s->unit * (f32)rise / 16384.0f;
        s->stage[j].z = 0.0f;
        for (i = 0; i < 2; i++) {
            radius = w->k[j][i] * (f32)grow / 16384.0f;
            if (w->frame % 2 != 0) {
                radius = radius * w->flicker_scale;
            }
            for (k = 0; k <= 16; k++) {
                angle = base + (k << 16) / 16;
                s->sin_tab[j][i][k] = radius * math_sin(angle);
                s->cos_tab[j][i][k] = radius * math_sin(angle + 0x4000);
            }
        }
        s->alpha[0][j] = w->alpha_a * w->fade / 16384;
        s->alpha[1][j] = w->alpha_b * w->fade / 16384;
    }
}
