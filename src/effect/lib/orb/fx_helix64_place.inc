/*
 * Places the 64 points of a helix (the same spiral as fx_wave_ring): point k lies on a circle of radius
 * amp * progress / 16384 (1.05 times that on even frames) at angles that advance by fixed steps per point
 * (from frame-dependent offsets) and is moved to the helix origin. Also copies the helix alpha and the two
 * size factors (scaled by 1 - fade).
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
    /* 0x124 */ Vec org;
    /* 0x130 */ Vec pts[64];
    /* 0x430 */ u8 pad430[4];
    /* 0x434 */ u8 alpha;
    /* 0x435 */ u8 pad435[3];
    /* 0x438 */ f32 ka;
    /* 0x43C */ f32 kb;
} FxHelix64Scratch;

static void fx_helix64_place(void* unused, FxHelix64Work* w, FxHelix64Scratch* s)
{
    f32 amp;
    f32 f;
    f32 sa;
    f32 sb;
    s32 a1;
    s32 a2;
    s32 k;

    if (w->frame % 2 != 0) {
        amp = w->amp;
    } else {
        amp = 1.05f * w->amp;
    }
    a1 = w->spin * w->frame + 0x2B8A3;
    a2 = w->spin / 4 * w->frame + 0x407BC;
    s->org = w->org;
    f = (amp * (f32)w->prog) / 16384.0f;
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
