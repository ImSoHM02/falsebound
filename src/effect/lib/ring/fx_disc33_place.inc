/*
 * Places the 33 points of the inner and outer rim of a disc (as x and z pairs, the height comes from the draw):
 * the radius is `radius` * progress / 16384 at the inner rim and plus `rim_width` * progress / 16384 at the outer one; the point
 * angle is the point index in 32nds of a turn, advanced by a phase angle on odd frames. The centre is the work
 * area's start point; the alpha is constant until the progress reaches 0x2000, then fades over 0x2000.
 */
typedef struct FxDisc33Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x444 - 0x24];
    /* 0x444 */ Vec start;
    /* 0x450 */ u8 pad450[0x5AC - 0x450];
    /* 0x5AC */ f32 radius;
    /* 0x5B0 */ f32 rim_width;
    /* 0x5B4 */ u8 pad5b4[6];
    /* 0x5BA */ u8 amax;
    /* 0x5BB */ u8 pad5bb;
    /* 0x5BC */ s32 odd_base;
    /* 0x5C0 */ s32 prog;
} FxDisc33Work;

typedef struct FxDisc33Scratch {
    /* 0x0000 */ u8 pad0[0x5090];
    /* 0x5090 */ Vec centre;
    /* 0x509C */ f32 xi[33];
    /* 0x5120 */ f32 xo[33];
    /* 0x51A4 */ f32 zi[33];
    /* 0x5228 */ f32 zo[33];
    /* 0x52AC */ u8 alpha;
} FxDisc33Scratch;

static void fx_disc33_place(void* unused, FxDisc33Work* w, FxDisc33Scratch* s)
{
    s32 k;
    s32 phase;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 r_inner;
    f32 r_outer;
    f32 width;
    f32 radius;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->odd_base;
    } else {
        phase = 0;
    }
    s->centre.x = 0.0f;
    s->centre.y = 0.0f;
    s->centre.z = 0.0f;
    PSVECAdd(&w->start, &s->centre, &s->centre);
    for (k = 0; k <= 32; k++) {
        angle = phase + (k * 0x10000) / 32;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        width = (w->rim_width * (f32)w->prog) / 16384.0f;
        radius = (w->radius * (f32)w->prog) / 16384.0f;
        if (w->prog < 0x2000) {
            s->alpha = w->amax;
        } else {
            s->alpha = (w->amax * (0x2000 - (w->prog - 0x2000))) / 8192;
        }
        r_inner = radius + zero * width;
        r_outer = radius + one * width;
        s->xi[k] = sin_a * r_inner;
        s->zi[k] = cos_a * r_inner;
        s->xo[k] = sin_a * r_outer;
        s->zo[k] = cos_a * r_outer;
    }
}
