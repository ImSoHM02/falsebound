/* Same code as fx_helix64b_place, with other field offsets and constants. */
/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 */
typedef struct FxHelix64bPlaceN1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x650];
    /* 0x674 */ Vec pos;
    /* 0x680 */ u8 pad680[0x338];
    /* 0x9B8 */ s32 prog;
    /* 0x9BC */ u8 pad9BC[0x8];
    /* 0x9C4 */ s32 fade;
    /* 0x9C8 */ s32 spin;
    /* 0x9CC */ u8 pad9CC[0x4];
    /* 0x9D0 */ f32 width_a;
    /* 0x9D4 */ f32 width_b;
    /* 0x9D8 */ f32 amp;
    /* 0x9DC */ u8 pad9DC[0x12];
    /* 0x9EE */ u8 alpha;
} FxHelix64bPlaceN1Work;

typedef struct FxHelix64bPlaceN1Scratch {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x5CE8];
    /* 0x5D00 */ Vec org[1];
    /* 0x5D0C */ Vec pts[1][48];
    /* 0x5F4C */ s32 live;
    /* 0x5F50 */ u8 alpha;
    /* 0x5F51 */ u8 pad5F51[0x3];
    /* 0x5F54 */ f32 width_a;
    /* 0x5F58 */ f32 width_b;
} FxHelix64bPlaceN1Scratch;

static void fx_helix64b_place_n1(void* unused, FxHelix64bPlaceN1Work* w, FxHelix64bPlaceN1Scratch* s)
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
            s->org[sel] = s->src;
        } else {
            s->org[sel] = s->dst;
        }
        for (k = 0; k < 48; k++) {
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
