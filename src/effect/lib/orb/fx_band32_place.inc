/*
 * Places the 32 rings of the b078 family's band (17 points each, a lower and an upper edge): ring i has the
 * progress prog[i] (clamped to 0..0x4000), the radius radius_base + radius_grow * progress / 16384, the height rise *
 * progress / 16384, and the same centre offset as fx_orbrings16_place; the lower edge is the ring itself, the upper
 * edge is the next ring's lower edge (the last ring wraps to the first) at the next ring's height, or the ring's own
 * points when the next ring has not started (a next ring ahead of this one counts one cycle back). The alpha of both
 * edges is amax * fade / 16384, fading over the last quarter of the progress; the first ring is invisible while
 * first_shown is 0.
 */
typedef struct FxBand32Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x98 - 0x50];
    /* 0x098 */ s32 fade;
    /* 0x09C */ u8 pad9c[0xA0 - 0x9C];
    /* 0x0A0 */ s32 shift_turn;
    /* 0x0A4 */ u8 pada4[0xAC - 0xA4];
    /* 0x0AC */ s32 shift_angle;
    /* 0x0B0 */ u8 padb0[0xB4 - 0xB0];
    /* 0x0B4 */ f32 shift_dist;
    /* 0x0B8 */ s32 shift_scale;
    /* 0x0BC */ u8 padbc[0xC8 - 0xBC];
    /* 0x0C8 */ f32 radius_base;
    /* 0x0CC */ f32 radius_grow;
    /* 0x0D0 */ s32 prog[32];
    /* 0x150 */ u8 pad150[0x154 - 0x150];
    /* 0x154 */ f32 rise;
    /* 0x158 */ s32 first_shown;
    /* 0x15C */ u8 pad15c[0x17B - 0x15C];
    /* 0x17B */ u8 amax;
} FxBand32Work;

typedef struct FxBand32Scratch {
    /* 0x0000 */ u8 pad0[0x1C];
    /* 0x001C */ Vec pts[32][17][2];
    /* 0x331C */ u8 pad331c[0x34B4 - 0x331C];
    /* 0x34B4 */ u8 alpha[32][2];
} FxBand32Scratch;

static void fx_band32_place(void* unused, FxBand32Work* w, FxBand32Scratch* s)
{
    Vec offset;
    s32 j;
    s32 progress;
    s32 i;
    s32 angle;
    s32 shift_angle;
    s32 alpha_full = (w->amax * w->fade) / 16384;
    f32 radius;
    f32 shift = (w->shift_dist * (f32)w->shift_scale) / 16384.0f;
    f32 y;

    for (i = 0; i < 32; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->radius_base + (w->radius_grow * (f32)progress) / 16384.0f;
        shift_angle = w->shift_angle + (w->shift_turn * progress) / 16384;
        y = (w->rise * (f32)progress) / 16384.0f;
        offset.x = shift * math_sin(shift_angle);
        offset.y = 0.0f;
        offset.z = shift * math_sin(shift_angle + 0x4000);
        for (j = 0; j <= 16; j++) {
            angle = (j * 0x10000) / 16;
            s->pts[i][j][0].x = radius * math_sin(angle);
            s->pts[i][j][0].y = y;
            s->pts[i][j][0].z = radius * math_sin(angle + 0x4000);
            PSVECAdd(&offset, &s->pts[i][j][0], &s->pts[i][j][0]);
            PSVECAdd(&w->pos, &s->pts[i][j][0], &s->pts[i][j][0]);
        }
        if (w->first_shown == 0 && i == 0) {
            s->alpha[i][0] = 0;
        } else if (progress < 0x3000) {
            s->alpha[i][0] = alpha_full;
        } else {
            s->alpha[i][0] = (alpha_full * (0x4000 - progress)) / 16384;
        }
    }
    for (i = 0; i < 32; i++) {
        shift_angle = w->prog[i];
        if (i + 1 == 32) {
            progress = w->prog[0];
        } else {
            progress = w->prog[i + 1];
        }
        if (shift_angle < progress) {
            progress -= 0x4000;
        }
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        y = (w->rise * (f32)progress) / 16384.0f;
        for (j = 0; j <= 16; j++) {
            if (progress <= 0) {
                s->pts[i][j][1] = s->pts[i][j][0];
                s->pts[i][j][1].y = y;
            } else if (i + 1 == 32) {
                s->pts[i][j][1] = s->pts[0][j][0];
                s->pts[i][j][1].y = y;
            } else {
                s->pts[i][j][1] = s->pts[i + 1][j][0];
                s->pts[i][j][1].y = y;
            }
        }
        if (progress < 0x3000) {
            s->alpha[i][1] = alpha_full;
        } else {
            s->alpha[i][1] = (alpha_full * (0x4000 - progress)) / 16384;
        }
    }
}
