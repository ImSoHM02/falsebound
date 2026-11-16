/* Same code as fx_motes128d_place, with other field offsets and constants. */
/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (size_base + sin(progress) * (size_swing + size_wobble * sin(seed))) and
 * the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dPlaceN1Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec src;
    /* 0x02C */ u8 pad2C[0x10];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xC4];
    /* 0x104 */ Vec start[256];
    /* 0xD04 */ s32 prog[256];
    /* 0x1104 */ u8 pad1104[0x200];
    /* 0x1304 */ f32 flicker;
    /* 0x1308 */ u8 pad1308[0x10];
    /* 0x1318 */ f32 radius;
    /* 0x131C */ f32 size_base;
    /* 0x1320 */ f32 size_swing;
    /* 0x1324 */ f32 size_wobble;
    /* 0x1328 */ u8 pad1328[0x3];
    /* 0x132B */ u8 amax;
} FxMotes128dPlaceN1Work;

typedef struct FxMotes128dPlaceN1Scratch {
    /* 0x000 */ u8 pad0[0x2E4];
    /* 0x2E4 */ Vec pts[256];
    /* 0xEE4 */ f32 size[256];
    /* 0x12E4 */ u8 alpha[256];
} FxMotes128dPlaceN1Scratch;

static void fx_motes128d_place_n1(void* unused, FxMotes128dPlaceN1Work* w, FxMotes128dPlaceN1Scratch* s)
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

    for (i = 0; i < 256; i++) {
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
                s->alpha[i] /= 2;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
