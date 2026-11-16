/* Same code as fx_motes128d_place, with other field offsets and constants. */
/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (size_base + sin(progress) * (size_swing + size_wobble * sin(seed))) and
 * the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dPlaceR1Work {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ Vec src;
    /* 0x0A8 */ u8 padA8[0x1C];
    /* 0x0C4 */ s32 frame;
    /* 0x0C8 */ u8 padC8[0x1C3C];
    /* 0x1D04 */ Vec start[128];
    /* 0x2304 */ s32 prog[128];
    /* 0x2504 */ u8 pad2504[0x100];
    /* 0x2604 */ f32 flicker;
    /* 0x2608 */ u8 pad2608[0x10];
    /* 0x2618 */ f32 radius;
    /* 0x261C */ f32 size_base;
    /* 0x2620 */ f32 size_swing;
    /* 0x2624 */ f32 size_wobble;
    /* 0x2628 */ u8 pad2628[0x3];
    /* 0x262B */ u8 amax;
} FxMotes128dPlaceR1Work;

typedef struct FxMotes128dPlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x1200];
    /* 0x1200 */ Vec pts[128];
    /* 0x1800 */ f32 size[128];
    /* 0x1A00 */ u8 pad1A00[0x200];
    /* 0x1C00 */ u8 alpha[128];
} FxMotes128dPlaceR1Scratch;

static void fx_motes128d_place_r1(void* unused, FxMotes128dPlaceR1Work* w, FxMotes128dPlaceR1Scratch* s)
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
