/* Same code as fx_helix64b_place, with other field offsets and constants. */
/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 */
typedef struct FxHelix64bPlaceN2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x650];
    /* 0x674 */ Vec pos;
    /* 0x680 */ u8 pad680[0xD8];
    /* 0x758 */ s32 prog;
    /* 0x75C */ u8 pad75C[0x8];
    /* 0x764 */ s32 fade;
    /* 0x768 */ s32 spin;
    /* 0x76C */ u8 pad76C[0x4];
    /* 0x770 */ f32 width_a;
    /* 0x774 */ f32 width_b;
    /* 0x778 */ f32 amp;
    /* 0x77C */ u8 pad77C[0x12];
    /* 0x78E */ u8 alpha;
} FxHelix64bPlaceN2Work;

typedef struct FxHelix64bPlaceN2Scratch {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x4460];
    /* 0x4478 */ Vec org[1];
    /* 0x4484 */ Vec pts[1][48];
    /* 0x46C4 */ s32 live;
    /* 0x46C8 */ u8 alpha;
    /* 0x46C9 */ u8 pad46C9[0x3];
    /* 0x46CC */ f32 width_a;
    /* 0x46D0 */ f32 width_b;
} FxHelix64bPlaceN2Scratch;

static void fx_helix64b_place_n2(void* unused, FxHelix64bPlaceN2Work* w, FxHelix64bPlaceN2Scratch* s)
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
