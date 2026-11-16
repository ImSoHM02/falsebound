/* Same code as fx_halo33_place, with other field offsets and constants. */
/*
 * Places a glowing halo: the centre sits at the effect centre; 33 angles of a turn give two radii
 * (`radius` + 0 * `width` and `radius` + 1 * `width`, scaled by the progress) as x / y offsets of the inner and the
 * outer circle. The alpha is full until the progress reaches 0x2000, then fades.
 */
typedef struct FxHalo33PlaceR2Work {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0xE00];
    /* 0xE28 */ Vec center;
    /* 0xE34 */ u8 padE34[0x64];
    /* 0xE98 */ f32 radius;
    /* 0xE9C */ f32 width;
    /* 0xEA0 */ u8 padEA0[0x6];
    /* 0xEA6 */ u8 amax;
    /* 0xEA7 */ u8 padEA7;
    /* 0xEA8 */ s32 ph;
    /* 0xEAC */ s32 prog;
} FxHalo33PlaceR2Work;

typedef struct FxHalo33PlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x41A4];
    /* 0x41A4 */ Vec cen;
    /* 0x41B0 */ f32 x[2][33]; /* [0] outer circle, [1] inner circle */
    /* 0x42B8 */ f32 y[2][33];
    /* 0x43C0 */ u8 alpha;
} FxHalo33PlaceR2Scratch;

static void fx_halo33_place_r2(void* unused, FxHalo33PlaceR2Work* w, FxHalo33PlaceR2Scratch* s)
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
