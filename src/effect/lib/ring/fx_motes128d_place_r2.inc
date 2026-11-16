/* Same code as fx_motes128d_place, with other field offsets and constants. */
/*
 * Places the 128 motes of the b009 family's cloud: like fx_motes256_place, but a mote that restarts takes the one
 * source point of the work area, the glow size has a base (size_base + sin(progress) * (size_swing + size_wobble *
 * sin(seed))) and the angle seeds advance by one step per mote.
 */
typedef struct FxMotes128dPlaceR2Work {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec src;
    /* 0x024 */ u8 pad24[0x1C];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x103C];
    /* 0x1080 */ Vec start[128];
    /* 0x1680 */ s32 prog[128];
    /* 0x1880 */ u8 pad1880[0x100];
    /* 0x1980 */ f32 flicker;
    /* 0x1984 */ u8 pad1984[0x10];
    /* 0x1994 */ f32 radius;
    /* 0x1998 */ f32 size_base;
    /* 0x199C */ f32 size_swing;
    /* 0x19A0 */ f32 size_wobble;
    /* 0x19A4 */ u8 pad19A4[0x3];
    /* 0x19A7 */ u8 amax;
} FxMotes128dPlaceR2Work;

typedef struct FxMotes128dPlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x1200];
    /* 0x1200 */ Vec pts[128];
    /* 0x1800 */ f32 size[128];
    /* 0x1A00 */ u8 pad1A00[0x200];
    /* 0x1C00 */ u8 alpha[128];
} FxMotes128dPlaceR2Scratch;

static void fx_motes128d_place_r2(void* unused, FxMotes128dPlaceR2Work* w, FxMotes128dPlaceR2Scratch* s)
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
