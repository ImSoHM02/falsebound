/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 * The original is a library body written for N helices with N = 1: `org[N]`, `pts[N][64]`, a loop over the
 * helices (`sel`; helix 0 starts at the effect position, the others at the scratch end point) and a running
 * point counter `n` from 7 that drives both angle seeds (0x2B8A3 = 7 * 0x6385, 0x407BC = 7 * 0x9364). The radius `radius` is computed inside the point loop,
 * as in fx_funnel_helix2.
 */
typedef struct FxHelix64bWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x674 - 0x24];
    /* 0x674 */ Vec pos;
    /* 0x680 */ u8 pad680[0x7A4 - 0x680];
    /* 0x7A4 */ s32 prog;
    /* 0x7A8 */ u8 pad7a8[0x7B0 - 0x7A8];
    /* 0x7B0 */ s32 fade;
    /* 0x7B4 */ s32 spin;
    /* 0x7B8 */ u8 pad7b8[4];
    /* 0x7BC */ f32 width_a;
    /* 0x7C0 */ f32 width_b;
    /* 0x7C4 */ f32 amp;
    /* 0x7C8 */ u8 pad7c8[0x7DA - 0x7C8];
    /* 0x7DA */ u8 alpha;
} FxHelix64bWork;

typedef struct FxHelix64bScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x5E5C - 0x18];
    /* 0x5E5C */ Vec org[1];
    /* 0x5E68 */ Vec pts[1][64];
    /* 0x6168 */ s32 live;
    /* 0x616C */ u8 alpha;
    /* 0x616D */ u8 pad616d[3];
    /* 0x6170 */ f32 width_a;
    /* 0x6174 */ f32 width_b;
} FxHelix64bScratch;

static void fx_helix64b_place(void* unused, FxHelix64bWork* w, FxHelix64bScratch* s)
{
    f32 amp;
    f32 lift;
    f32 flat;
    f32 radius;
    s32 tilt_seed;
    s32 turn_seed;
    s32 tilt;
    s32 turn;
    s32 k;
    s32 n;
    s32 sel;
    s32 progress;

    turn_seed = w->spin / 4 * w->frame;
    tilt_seed = w->spin * w->frame;
    n = 7;
    for (sel = 0; sel < 1; sel++) {
        if (w->frame % 2 != 0) {
            amp = w->amp;
        } else {
            amp = 1.05f * w->amp;
        }
        progress = w->prog;
        if (progress < 0) {
            progress = 0;
            s->live = 0;
        } else {
            s->live = 1;
        }
        if (sel == 0) {
            s->org[sel] = w->pos;
        } else {
            s->org[sel] = s->dst;
        }
        for (k = 0; k < 64; k++) {
            tilt = tilt_seed + n * 0x6385;
            turn = turn_seed + n * 0x9364;
            radius = (amp * (f32)progress) / 16384.0f;
            lift = radius * math_sin(tilt);
            flat = radius * math_sin(tilt + 0x4000);
            s->pts[sel][k].x = flat * math_sin(turn);
            s->pts[sel][k].y = lift;
            s->pts[sel][k].z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&s->org[sel], &s->pts[sel][k], &s->pts[sel][k]);
            n++;
        }
        s->alpha = w->alpha;
        s->width_a = (w->width_a * (f32)(0x4000 - w->fade)) / 16384.0f;
        s->width_b = (w->width_b * (f32)(0x4000 - w->fade)) / 16384.0f;
    }
}
