/*
 * Places the 128 motes of the b001 family's burst: mote i has the progress prog[i] (clamped to 0..0x4000); the
 * point is on a sphere around the work-area origin (radius `radius` * sin(progress), two angle seeds advancing by
 * fixed steps per mote), the glow size is size_base + (size_swing + size_wobble * sin(seed)) * sin(progress), and the
 * two alphas fade in and out over the progress.
 */
typedef struct FxMotes128bWork {
    /* 0x0000 */ u8 pad0[0x88];
    /* 0x0088 */ Vec origin;
    /* 0x0094 */ u8 pad94[0x2708 - 0x94];
    /* 0x2708 */ s32 prog[128];
    /* 0x2908 */ u8 pad2908[0x2A18 - 0x2908];
    /* 0x2A18 */ f32 radius;
    /* 0x2A1C */ f32 size_base;
    /* 0x2A20 */ f32 size_swing;
    /* 0x2A24 */ f32 size_wobble;
    /* 0x2A28 */ u8 pad2a28[3];
    /* 0x2A2B */ u8 amax1;
    /* 0x2A2C */ u8 pad2a2c[3];
    /* 0x2A2F */ u8 amax2;
} FxMotes128bWork;

typedef struct FxMotes128bScratch {
    /* 0x0000 */ u8 pad0[0x2DD0];
    /* 0x2DD0 */ Vec pts[128];
    /* 0x33D0 */ f32 size[128];
    /* 0x35D0 */ u8 alpha1[128];
    /* 0x3650 */ u8 alpha2[128];
} FxMotes128bScratch;

static void fx_motes128b_place(void* unused, FxMotes128bWork* w, FxMotes128bScratch* s)
{
    s32 i;
    s32 progress;
    s32 fade_left;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 glow_span;

    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
        }
        tmp = w->radius * math_sin(progress);
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        glow_span = w->size_wobble * math_sin(size_seed);
        glow_span = w->size_swing + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        s->size[i] = w->size_base + tmp;
        s->pts[i].x = flat * math_sin(turn_seed);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->origin, &s->pts[i], &s->pts[i]);
        if (progress < 0x2200) {
            s->alpha1[i] = w->amax1;
        } else {
            fade_left = 0x3200 - progress;
            if (fade_left < 0) {
                fade_left = 0;
            }
            s->alpha1[i] = (w->amax1 * fade_left) / 3584;
        }
        if (progress < 0x2000) {
            s->alpha2[i] = 0;
        } else if (progress < 0x3000) {
            s->alpha2[i] = (w->amax2 * (progress - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - progress)) / 4096;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
