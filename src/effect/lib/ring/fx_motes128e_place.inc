/*
 * Places the 128 motes of the b035 family's fountain: mote i has the time left remain = 0x4000 - progress (progress
 * clamped to 0..0x4000); the radius is `radius` * (1 - cos(remain)), the point is on the sphere round the scratch's
 * origin (+4) with two angle seeds that advance by fixed steps per mote, the glow size is size_base + sin(remain) *
 * (size_swing + size_wobble * sin(seed) + size_wobble2 * sin(seed + wobble_phase)) and the alpha fades over the second
 * half of r. While flicker is set, odd frames make the glow 1.2 times larger and the alpha 0.7 times.
 */
typedef struct FxMotes128eWork {
    /* 0x0000 */ u8 pad0[0x3C];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x2420 - 0x40];
    /* 0x2420 */ s32 prog[128];
    /* 0x2620 */ u8 pad2620[0x2720 - 0x2620];
    /* 0x2720 */ f32 flicker;
    /* 0x2724 */ u8 pad2724[0x2738 - 0x2724];
    /* 0x2738 */ f32 radius;
    /* 0x273C */ u8 pad273c[4];
    /* 0x2740 */ f32 size_base;
    /* 0x2744 */ f32 size_swing;
    /* 0x2748 */ f32 size_wobble;
    /* 0x274C */ s32 wobble_phase;
    /* 0x2750 */ u8 pad2750[4];
    /* 0x2754 */ f32 size_wobble2;
    /* 0x2758 */ u8 pad2758[3];
    /* 0x275B */ u8 amax;
} FxMotes128eWork;

typedef struct FxMotes128eScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec org;
    /* 0x0010 */ u8 pad10[0x144 - 0x10];
    /* 0x0144 */ Vec pts[128];
    /* 0x0744 */ f32 size[128];
    /* 0x0944 */ u8 alpha[128];
} FxMotes128eScratch;

static void fx_motes128e_place(void* unused, FxMotes128eWork* w, FxMotes128eScratch* s)
{
    f32 one = 1.0f;
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 remain;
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
        remain = 0x4000 - progress;
        tmp = one - math_sin(remain + 0x4000);
        tmp = w->radius * tmp;
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        glow_span = w->size_swing + w->size_wobble * math_sin(size_seed) + w->size_wobble2 * math_sin(w->wobble_phase + size_seed);
        tmp = math_sin(remain);
        tmp = tmp * glow_span;
        s->size[i] = w->size_base + tmp;
        s->pts[i].x = flat * math_sin(turn_seed);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&s->org, &s->pts[i], &s->pts[i]);
        if (remain < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - remain)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
