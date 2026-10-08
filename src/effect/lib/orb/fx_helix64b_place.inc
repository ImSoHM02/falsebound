/*
 * The 64-point helix of fx_helix64_place at the offsets of the b008 family: the helix origin is the effect
 * position (+0x674; a never-taken alternative takes the scratch end point), the helix is live from progress 0
 * and the alpha and size factors are copied from the work area.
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
    /* 0x7BC */ f32 ka;
    /* 0x7C0 */ f32 kb;
    /* 0x7C4 */ f32 amp;
    /* 0x7C8 */ u8 pad7c8[0x7DA - 0x7C8];
    /* 0x7DA */ u8 alpha;
} FxHelix64bWork;

typedef struct FxHelix64bScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x5E5C - 0x18];
    /* 0x5E5C */ Vec org;
    /* 0x5E68 */ Vec pts[64];
    /* 0x6168 */ s32 live;
    /* 0x616C */ u8 alpha;
    /* 0x616D */ u8 pad616d[3];
    /* 0x6170 */ f32 ka;
    /* 0x6174 */ f32 kb;
} FxHelix64bScratch;

static void fx_helix64b_place(void* unused, FxHelix64bWork* w, FxHelix64bScratch* s)
{
    f32 amp;
    f32 f;
    f32 sa;
    f32 sb;
    s32 a1;
    s32 a2;
    s32 k;
    s32 p;
    s32 sel;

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
    sel = 0;
    if (sel == 0) {
        s->org = w->pos;
    } else {
        s->org = s->dst;
    }
    a1 = w->spin * w->frame + 0x2B8A3;
    a2 = w->spin / 4 * w->frame + 0x407BC;
    f = (amp * (f32)p) / 16384.0f;
    for (k = 0; k < 64; k++) {
        sb = f * fn_800A99F4(a1);
        sa = f * fn_800A99F4(a1 + 0x4000);
        s->pts[k].x = sa * fn_800A99F4(a2);
        s->pts[k].y = sb;
        s->pts[k].z = sa * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&s->org, &s->pts[k], &s->pts[k]);
        a1 += 0x6385;
        a2 += 0x9364;
    }
    s->alpha = w->alpha;
    s->ka = (w->ka * (f32)(0x4000 - w->fade)) / 16384.0f;
    s->kb = (w->kb * (f32)(0x4000 - w->fade)) / 16384.0f;
}
