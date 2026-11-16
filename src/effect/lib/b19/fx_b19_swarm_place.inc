/* Same code as fx_swarm128b_place, with other field offsets and constants. */
/*
 * The 128-spark swarm of fx_swarm128_place with the sparks' origins reset to a point of the work area (+0x138, the
 * attachment point FxB19Work.tip; the library body takes the scratch's +4)
 * and a per-spark flag that widens the shell radius (radius_base + radius_grow * flag_scale * sin instead of
 * radius_base + radius_grow * sin).
 */
typedef struct FxB19SwarmPlaceWork {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0x110];
    /* 0x138 */ Vec start;            /* FxB19Work.tip */
    /* 0x144 */ Vec org[128];
    /* 0x744 */ s32 prog[128];
    /* 0x944 */ s16 flag[128];
    /* 0xA44 */ f32 flick;
    /* 0xA48 */ u8 padA48[0x14];
    /* 0xA5C */ f32 radius_base;
    /* 0xA60 */ f32 radius_grow;
    /* 0xA64 */ f32 flag_scale;
    /* 0xA68 */ f32 size_base;
    /* 0xA6C */ f32 size_grow;
    /* 0xA70 */ f32 size_wobble;
    /* 0xA74 */ u8 padA74[0x3];
    /* 0xA77 */ u8 amax;
} FxB19SwarmPlaceWork;

typedef struct FxB19SwarmPlaceScratch {
    /* 0x000 */ u8 pad0[0x86C];
    /* 0x86C */ Vec pts[128];
    /* 0xE6C */ f32 size[128];
    /* 0x106C */ u8 alpha[128];
} FxB19SwarmPlaceScratch;

static void fx_b19_swarm_place(void* unused, FxB19SwarmPlaceWork* w, FxB19SwarmPlaceScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 tilt;
    s32 turn;
    s32 wob_angle;
    f32 radius;
    f32 y;
    f32 x;
    f32 swell;
    f32 glow_size;

    tilt = 0x5863;
    turn = 0x2356;
    wob_angle = 0x5423;
    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org[i] = w->start;
        }
        if (w->flag[i] != 0) {
            radius = w->radius_base + (w->radius_grow * w->flag_scale * math_sin(progress));
        } else {
            radius = w->radius_base + (w->radius_grow * math_sin(progress));
        }
        y = radius * math_sin(tilt + 0x4000);
        x = radius * math_sin(tilt);
        glow_size = w->size_wobble * math_sin(wob_angle);
        glow_size = w->size_grow + glow_size;
        swell = math_sin(progress);
        swell = swell * glow_size;
        s->size[i] = w->size_base + swell;
        s->pts[i].x = x * math_sin(turn);
        s->pts[i].y = y;
        s->pts[i].z = x * math_sin(turn + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        if (w->flick != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
