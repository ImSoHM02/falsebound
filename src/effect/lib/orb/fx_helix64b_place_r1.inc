/* Same code as fx_helix64b_place, with other field offsets and constants. */
/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 */
typedef struct FxHelix64bPlaceR1Work {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0xE00];
    /* 0xE28 */ Vec pos;
    /* 0xE34 */ u8 padE34[0x2C];
    /* 0xE60 */ s32 prog;
    /* 0xE64 */ u8 padE64[0x8];
    /* 0xE6C */ s32 fade;
    /* 0xE70 */ s32 spin;
    /* 0xE74 */ u8 padE74[0x4];
    /* 0xE78 */ f32 width_a;
    /* 0xE7C */ f32 width_b;
    /* 0xE80 */ f32 amp;
    /* 0xE84 */ u8 padE84[0x12];
    /* 0xE96 */ u8 alpha;
} FxHelix64bPlaceR1Work;

typedef struct FxHelix64bPlaceR1Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x3E70];
    /* 0x3E88 */ Vec org[1];
    /* 0x3E94 */ Vec pts[1][64];
    /* 0x4194 */ s32 live;
    /* 0x4198 */ u8 alpha;
    /* 0x4199 */ u8 pad4199[0x3];
    /* 0x419C */ f32 width_a;
    /* 0x41A0 */ f32 width_b;
} FxHelix64bPlaceR1Scratch;

static void fx_helix64b_place_r1(void* unused, FxHelix64bPlaceR1Work* w, FxHelix64bPlaceR1Scratch* s)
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
