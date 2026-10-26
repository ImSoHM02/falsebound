/*
 * Places the 64 points of a helix (the same spiral as fx_wave_ring): point k lies on a circle of radius
 * amp * progress / 16384 (1.05 times that on even frames) at angles that advance by fixed steps per point
 * (from frame-dependent offsets) and is moved to the helix origin. Also copies the helix alpha and the two
 * size factors (scaled by 1 - fade).
 * Same N = 1 library form as fx_helix64b_place (helix loop `sel`, running point counter `n` from 7 driving
 * both angle seeds, radius computed inside the point loop) at this family's offsets, without the progress
 * clamp: progress is read into `p` right after the amplitude test (lane SL57).
 */
typedef struct FxHelix64Work {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ Vec org;
    /* 0x30 */ u8 pad30[0x40 - 0x30];
    /* 0x40 */ s32 frame;
    /* 0x44 */ u8 pad44[0x90 - 0x44];
    /* 0x90 */ s32 prog;
    /* 0x94 */ u8 pad94[0x9C - 0x94];
    /* 0x9C */ s32 fade;
    /* 0xA0 */ s32 spin;
    /* 0xA4 */ u8 pada4[4];
    /* 0xA8 */ f32 ka;
    /* 0xAC */ f32 kb;
    /* 0xB0 */ f32 amp;
    /* 0xB4 */ u8 padb4[0xC6 - 0xB4];
    /* 0xC6 */ u8 alpha;
} FxHelix64Work;

typedef struct FxHelix64Scratch {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ Vec org[1];
    /* 0x130 */ Vec pts[1][64];
    /* 0x430 */ u8 pad430[4];
    /* 0x434 */ u8 alpha;
    /* 0x435 */ u8 pad435[3];
    /* 0x438 */ f32 ka;
    /* 0x43C */ f32 kb;
} FxHelix64Scratch;

static void fx_helix64_place(void* unused, FxHelix64Work* w, FxHelix64Scratch* s)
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
        s->org[sel] = w->org;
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
