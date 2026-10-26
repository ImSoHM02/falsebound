/* Retargeted from fx_helix64b_place (same code at other offsets and constants). */
/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 */
typedef struct FxHelix64bWork_fxhelix64bplacen1 {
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
    /* 0x9D0 */ f32 ka;
    /* 0x9D4 */ f32 kb;
    /* 0x9D8 */ f32 amp;
    /* 0x9DC */ u8 pad9DC[0x12];
    /* 0x9EE */ u8 alpha;
} FxHelix64bWork_fxhelix64bplacen1;

typedef struct FxHelix64bScratch_fxhelix64bplacen1 {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x5CE8];
    /* 0x5D00 */ Vec org[1];
    /* 0x5D0C */ Vec pts[1][48];
    /* 0x5F4C */ s32 live;
    /* 0x5F50 */ u8 alpha;
    /* 0x5F51 */ u8 pad5F51[0x3];
    /* 0x5F54 */ f32 ka;
    /* 0x5F58 */ f32 kb;
} FxHelix64bScratch_fxhelix64bplacen1;

static void fx_helix64b_place_n1(void* unused, FxHelix64bWork_fxhelix64bplacen1* w, FxHelix64bScratch_fxhelix64bplacen1* s)
{
    f32 amp;
    f32 sb;
    f32 sa;
    f32 f;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    s32 k;
    s32 n;
    s32 sel;
    s32 p;

    a2 = w->spin / 4 * w->frame;
    a1 = w->spin * w->frame;
    n = 7;
    for (sel = 0; sel < 1; sel++) {
        if (w->frame % 2 != 0) {
            amp = w->amp;
        } else {
            amp = 1.05f * w->amp;
        }
        p = w->prog;
        if (p < 0) {
            p = 0;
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
            b1 = a1 + n * 0x6385;
            b2 = a2 + n * 0x9364;
            f = (amp * (f32)p) / 16384.0f;
            sb = f * math_sin(b1);
            sa = f * math_sin(b1 + 0x4000);
            s->pts[sel][k].x = sa * math_sin(b2);
            s->pts[sel][k].y = sb;
            s->pts[sel][k].z = sa * math_sin(b2 + 0x4000);
            PSVECAdd(&s->org[sel], &s->pts[sel][k], &s->pts[sel][k]);
            n++;
        }
        s->alpha = w->alpha;
        s->ka = (w->ka * (f32)(0x4000 - w->fade)) / 16384.0f;
        s->kb = (w->kb * (f32)(0x4000 - w->fade)) / 16384.0f;
    }
}
