/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (size_base + sin(progress) * (size_swing + size_wobble *
 * sin(seed))) and the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dWork {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ Vec src;
    /* 0x002C */ u8 pad2c[0x3C - 0x2C];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x2614 - 0x40];
    /* 0x2614 */ Vec start[128];
    /* 0x2C14 */ s32 prog[128];
    /* 0x2E14 */ u8 pad2e14[0x2F14 - 0x2E14];
    /* 0x2F14 */ f32 flicker;
    /* 0x2F18 */ u8 pad2f18[0x2F28 - 0x2F18];
    /* 0x2F28 */ f32 radius;
    /* 0x2F2C */ f32 size_base;
    /* 0x2F30 */ f32 size_swing;
    /* 0x2F34 */ f32 size_wobble;
    /* 0x2F38 */ u8 pad2f38[3];
    /* 0x2F3B */ u8 amax;
} FxMotes128dWork;

typedef struct FxMotes128dScratch {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pts[128];
    /* 0x618 */ f32 size[128];
    /* 0x818 */ u8 alpha[128];
} FxMotes128dScratch;

static void fx_motes128d_place(void* unused, FxMotes128dWork* w, FxMotes128dScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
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
            w->start[i] = w->src;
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
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
