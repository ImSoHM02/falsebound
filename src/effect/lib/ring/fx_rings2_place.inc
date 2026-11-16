/*
 * Places the two fans of a two-fan effect (the z064 family): fan j has its centre raised by scale * progress
 * (the first fan uses rise0, the second rise1) and two circles of 17 points of the radii rad[j][r] * grow[j] /
 * 16384 (grow clamped at 0; the radii scaled by flicker_scale on odd frames), as sine and cosine tables. The two alphas
 * of each fan are the colour alphas scaled by fade.
 */
typedef struct FxRings2Work {
    /* 0x000 */ u8 pad0[0xD4];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ u8 padd8[0xE0 - 0xD8];
    /* 0x0E0 */ f32 flicker_scale;
    /* 0x0E4 */ u8 pade4[4];
    /* 0x0E8 */ s32 rise1;
    /* 0x0EC */ u8 padec[4];
    /* 0x0F0 */ s32 rise0;
    /* 0x0F4 */ u8 padf4[4];
    /* 0x0F8 */ s32 grow[2];
    /* 0x100 */ u8 pad100[4];
    /* 0x104 */ f32 rad[2][2];
    /* 0x114 */ u8 pad114[3];
    /* 0x117 */ u8 alpha_a;
    /* 0x118 */ u8 pad118[3];
    /* 0x11B */ u8 alpha_b;
    /* 0x11C */ s32 fade;
    /* 0x120 */ u8 pad120[4];
    /* 0x124 */ s32 ph;
} FxRings2Work;

typedef struct FxRings2Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 scale;
    /* 0x010 */ u8 pad10[0x1C - 0x10];
    /* 0x01C */ Vec cen[2];
    /* 0x034 */ f32 sin_t[2][2][17];
    /* 0x144 */ f32 cos_t[2][2][17];
    /* 0x254 */ u8 alpha_a[2];
    /* 0x256 */ u8 alpha_b[2];
} FxRings2Scratch;

static void fx_rings2_place(void* unused, FxRings2Work* w, FxRings2Scratch* s)
{
    s32 j;
    s32 circle;
    s32 k;
    s32 phase = 0;
    s32 rise;
    s32 grow;
    s32 angle;
    f32 zero = 0.0f;
    f32 radius;

    if (w->frame % 2 != 0) {
        phase = w->ph;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            rise = w->rise0;
        } else {
            rise = w->rise1;
        }
        if (rise < 0) {
            rise = 0;
        } else if (rise > 0x4000) {
            rise = 0x4000;
        }
        grow = w->grow[j];
        if (grow < 0) {
            grow = 0;
        }
        s->cen[j].x = zero;
        s->cen[j].y = (s->scale * (f32)rise) / 16384.0f;
        s->cen[j].z = zero;
        for (circle = 0; circle < 2; circle++) {
            radius = (w->rad[j][circle] * (f32)grow) / 16384.0f;
            if (w->frame % 2 != 0) {
                radius *= w->flicker_scale;
            }
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
                s->sin_t[j][circle][k] = radius * math_sin(angle);
                s->cos_t[j][circle][k] = radius * math_sin(angle + 0x4000);
            }
        }
        s->alpha_a[j] = (w->alpha_a * w->fade) / 16384;
        s->alpha_b[j] = (w->alpha_b * w->fade) / 16384;
    }
}
