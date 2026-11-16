/* Same code as fx_pairs128_place, with other field offsets and constants. */
/*
 * Places the 128 spark pairs of the b001 family's burst: spark i has the progress prog[i] (a spark at 0 restarts
 * at the work area's source point). Its two points are on a sphere round the start (radius `radius` * progress /
 * 16384, the second point 0xD00 of progress behind the first) on two angle seeds that advance by fixed steps per
 * spark, the glow size is size_base + sin(progress) * (size_swing + size_wobble * sin(seed)) and the alpha fades over
 * the second half (halved on odd frames while flicker is set).
 */
typedef struct FxPairs128PlaceR2Work {
    /* 0x000 */ u8 pad0[0x74];
    /* 0x074 */ Vec src;
    /* 0x080 */ u8 pad80[0xD0];
    /* 0x150 */ s32 frame;
    /* 0x154 */ u8 pad154[0x13FC];
    /* 0x1550 */ Vec start[128];
    /* 0x1B50 */ s32 prog[128];
    /* 0x1D50 */ u8 pad1D50[0x100];
    /* 0x1E50 */ f32 flicker;
    /* 0x1E54 */ u8 pad1E54[0x10];
    /* 0x1E64 */ f32 radius;
    /* 0x1E68 */ f32 size_base;
    /* 0x1E6C */ f32 size_swing;
    /* 0x1E70 */ f32 size_wobble;
    /* 0x1E74 */ u8 pad1E74[0x3];
    /* 0x1E77 */ u8 amax;
} FxPairs128PlaceR2Work;

typedef struct FxPairs128PlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x125C];
    /* 0x125C */ Vec pts[128][2];
    /* 0x1E5C */ f32 size[128];
    /* 0x205C */ u8 alpha[128];
} FxPairs128PlaceR2Scratch;

static void fx_pairs128_place_r2(void* unused, FxPairs128PlaceR2Work* w, FxPairs128PlaceR2Scratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 k;
    s32 progress;
    s32 trail_prog;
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
        glow_span = w->size_wobble * math_sin(size_seed);
        glow_span = w->size_swing + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        trail_prog = progress;
        s->size[i] = w->size_base + tmp;
        for (k = 0; k < 2; k++, trail_prog -= 0xD00) {
            tmp = (w->radius * (f32)trail_prog) / 16384.0f;
            if (trail_prog < 0) {
                trail_prog = 0;
            } else if (trail_prog > 0x4000) {
                trail_prog = 0x4000;
            }
            lift = tmp * math_sin(tilt_seed + 0x4000);
            flat = tmp * math_sin(tilt_seed);
            s->pts[i][k].x = flat * math_sin(turn_seed);
            s->pts[i][k].y = lift;
            s->pts[i][k].z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&w->start[i], &s->pts[i][k], &s->pts[i][k]);
        }
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->alpha[i] *= 0.5f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
