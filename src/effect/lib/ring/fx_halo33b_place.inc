/*
 * The halo placement of fx_halo33_place at the offsets of the b048 family: the centre sits at the effect
 * centre; 33 angles of a turn give two radii (`radius` + 0 * `width` and `radius` + 1 * `width`, scaled by the
 * progress) as x / y offsets of the inner and the outer circle. The alpha is full until the progress reaches 0x2000,
 * then fades.
 */
typedef struct FxHalo33bWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x848 - 0x24];
    /* 0x848 */ Vec center;
    /* 0x854 */ u8 pad854[0x9E4 - 0x854];
    /* 0x9E4 */ f32 radius;
    /* 0x9E8 */ f32 width;
    /* 0x9EC */ u8 pad9ec[0x9F2 - 0x9EC];
    /* 0x9F2 */ u8 amax;
    /* 0x9F3 */ u8 pad9f3;
    /* 0x9F4 */ s32 ph;
    /* 0x9F8 */ s32 prog;
} FxHalo33bWork;

typedef struct FxHalo33bScratch {
    /* 0x0000 */ u8 pad0[0x7CEC];
    /* 0x7CEC */ Vec cen;
    /* 0x7CF8 */ f32 x[2][33]; /* [0] outer circle, [1] inner circle */
    /* 0x7E00 */ f32 y[2][33];
    /* 0x7F08 */ u8 alpha;
} FxHalo33bScratch;

static void fx_halo33b_place(void* unused, FxHalo33bWork* w, FxHalo33bScratch* s)
{
    s32 k;
    s32 phase;
    s32 angle;
    s32 progress;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 radius;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->ph;
    } else {
        phase = 0;
    }
    s->cen.x = zero;
    s->cen.y = zero;
    s->cen.z = zero;
    PSVECAdd(&w->center, &s->cen, &s->cen);
    for (k = 0; k <= 32; k++) {
        angle = phase + (k * 0x10000) / 32;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        progress = w->prog;
        width = (w->width * (f32)progress) / 16384.0f;
        radius = (w->radius * (f32)progress) / 16384.0f;
        if (progress < 0x2000) {
            s->alpha = w->amax;
        } else {
            s->alpha = (w->amax * (0x2000 - (progress - 0x2000))) / 8192;
        }
        s->x[0][k] = sin_a * (radius + zero * width);
        s->y[0][k] = cos_a * (radius + zero * width);
        s->x[1][k] = sin_a * (radius + one * width);
        s->y[1][k] = cos_a * (radius + one * width);
    }
}
