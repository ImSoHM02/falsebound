/* Same code as fx_motes128e_place, with other field offsets and constants. */
/*
 * Places the 128 motes of the b035 family's fountain: mote i has the time left remain = 0x4000 - progress (progress
 * clamped to 0..0x4000); the radius is `radius` * (1 - cos(remain)), the point is on the sphere round the scratch's
 * origin (+4) with two angle seeds that advance by fixed steps per mote, the glow size is size_base + sin(remain) *
 * (size_swing + size_wobble * sin(seed) + size_wobble2 * sin(seed + wobble_phase)) and the alpha fades over the second
 * half of r. While flicker is set, odd frames make the glow 1.2 times larger and the alpha 0.7 times.
 */
typedef struct FxMotes128ePlaceR1Work {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xB14];
    /* 0xB54 */ s32 prog[48];
    /* 0xC14 */ u8 padC14[0x60];
    /* 0xC74 */ f32 flicker;
    /* 0xC78 */ u8 padC78[0x14];
    /* 0xC8C */ f32 radius;
    /* 0xC90 */ u8 padC90[0x4];
    /* 0xC94 */ f32 size_base;
    /* 0xC98 */ f32 size_swing;
    /* 0xC9C */ f32 size_wobble;
    /* 0xCA0 */ s32 wobble_phase;
    /* 0xCA4 */ u8 padCA4[0x4];
    /* 0xCA8 */ f32 size_wobble2;
    /* 0xCAC */ u8 padCAC[0x3];
    /* 0xCAF */ u8 amax;
} FxMotes128ePlaceR1Work;

typedef struct FxMotes128ePlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec org;
    /* 0x010 */ u8 pad10[0xEC];
    /* 0x0FC */ Vec pts[48];
    /* 0x33C */ f32 size[48];
    /* 0x3FC */ u8 alpha[48];
} FxMotes128ePlaceR1Scratch;

static void fx_motes128e_place_r1(void* unused, FxMotes128ePlaceR1Work* w, FxMotes128ePlaceR1Scratch* s)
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

    for (i = 0; i < 48; i++) {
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
