/*
 * Places the 64 points of a helix (the same spiral as fx_wave_ring): point k lies on a circle of radius
 * amp * progress / 16384 (1.05 times that on even frames) at angles that advance by fixed steps per point
 * (from frame-dependent offsets) and is moved to the helix origin. Also copies the helix alpha and the two
 * size factors (scaled by 1 - fade).
 * Same N = 1 library form as fx_helix64b_place (helix loop `sel`, running point counter `n` from 7 driving
 * both angle seeds, radius computed inside the point loop) at this family's offsets, without the progress
 * clamp: progress is read into `progress` right after the amplitude test.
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
    /* 0xA8 */ f32 width_a;
    /* 0xAC */ f32 width_b;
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
    /* 0x438 */ f32 width_a;
    /* 0x43C */ f32 width_b;
} FxHelix64Scratch;

static void fx_helix64_place(void* unused, FxHelix64Work* w, FxHelix64Scratch* s)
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
        s->org[sel] = w->org;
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
