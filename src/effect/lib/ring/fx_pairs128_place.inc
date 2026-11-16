/*
 * Places the 128 spark pairs of the b001 family's burst: spark i has the progress prog[i] (a spark at 0 restarts
 * at the work area's source point); its two points are on a sphere round the start (radius `radius` * progress /
 * 16384, the second point 0xD00 of progress behind the first) on two angle seeds that advance by fixed steps per
 * spark, the glow size is size_base + sin(progress) * (size_swing + size_wobble * sin(seed)) and the alpha fades over
 * the second half (halved on odd frames while flicker is set).
 */
typedef struct FxPairs128Work {
    /* 0x0000 */ u8 pad0[0x4C];
    /* 0x004C */ s32 frame;
    /* 0x0050 */ u8 pad50[0x88 - 0x50];
    /* 0x0088 */ Vec src;
    /* 0x0094 */ u8 pad94[0x1DD0 - 0x94];
    /* 0x1DD0 */ Vec start[128];
    /* 0x23D0 */ s32 prog[128];
    /* 0x25D0 */ u8 pad25d0[0x26D0 - 0x25D0];
    /* 0x26D0 */ f32 flicker;
    /* 0x26D4 */ u8 pad26d4[0x26E4 - 0x26D4];
    /* 0x26E4 */ f32 radius;
    /* 0x26E8 */ f32 size_base;
    /* 0x26EC */ f32 size_swing;
    /* 0x26F0 */ f32 size_wobble;
    /* 0x26F4 */ u8 pad26f4[3];
    /* 0x26F7 */ u8 amax;
} FxPairs128Work;

typedef struct FxPairs128Scratch {
    /* 0x0000 */ u8 pad0[0x1F50];
    /* 0x1F50 */ Vec pts[128][2];
    /* 0x2B50 */ f32 size[128];
    /* 0x2D50 */ u8 alpha[128];
} FxPairs128Scratch;

static void fx_pairs128_place(void* unused, FxPairs128Work* w, FxPairs128Scratch* s)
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
