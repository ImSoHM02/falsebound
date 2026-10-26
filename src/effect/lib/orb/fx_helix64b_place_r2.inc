/* Retargeted from fx_helix64b_place (same code at other offsets and constants). */
/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
 */
typedef struct FxHelix64bWork_fxhelix64bplacer2 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x420];
    /* 0x444 */ Vec pos;
    /* 0x450 */ u8 pad450[0x124];
    /* 0x574 */ s32 prog;
    /* 0x578 */ u8 pad578[0x8];
    /* 0x580 */ s32 fade;
    /* 0x584 */ s32 spin;
    /* 0x588 */ u8 pad588[0x4];
    /* 0x58C */ f32 ka;
    /* 0x590 */ f32 kb;
    /* 0x594 */ f32 amp;
    /* 0x598 */ u8 pad598[0x12];
    /* 0x5AA */ u8 alpha;
} FxHelix64bWork_fxhelix64bplacer2;

typedef struct FxHelix64bScratch_fxhelix64bplacer2 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x4D5C];
    /* 0x4D74 */ Vec org[1];
    /* 0x4D80 */ Vec pts[1][64];
    /* 0x5080 */ s32 live;
    /* 0x5084 */ u8 alpha;
    /* 0x5085 */ u8 pad5085[0x3];
    /* 0x5088 */ f32 ka;
    /* 0x508C */ f32 kb;
} FxHelix64bScratch_fxhelix64bplacer2;

static void fx_helix64b_place_r2(void* unused, FxHelix64bWork_fxhelix64bplacer2* w, FxHelix64bScratch_fxhelix64bplacer2* s)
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
            s->org[sel] = w->pos;
        } else {
            s->org[sel] = s->dst;
        }
        for (k = 0; k < 64; k++) {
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
