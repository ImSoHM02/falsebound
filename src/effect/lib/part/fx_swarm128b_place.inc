/*
 * The 128-spark swarm of fx_swarm128_place with the sparks' origins reset to a point in the scratch (offset 4)
 * and a per-spark flag that widens the shell radius (radius_base + radius_grow * flag_scale * sin instead of
 * radius_base + radius_grow * sin).
 */
typedef struct FxSwarm128bWork {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ u8 pad44[0x34A8 - 0x44];
    /* 0x34A8 */ Vec org[128];
    /* 0x3AA8 */ s32 prog[128];
    /* 0x3CA8 */ s16 flag[128];
    /* 0x3DA8 */ f32 flick;
    /* 0x3DAC */ u8 pad3dac[0x3DC0 - 0x3DAC];
    /* 0x3DC0 */ f32 radius_base;
    /* 0x3DC4 */ f32 radius_grow;
    /* 0x3DC8 */ f32 flag_scale;
    /* 0x3DCC */ f32 size_base;
    /* 0x3DD0 */ f32 size_grow;
    /* 0x3DD4 */ f32 size_wobble;
    /* 0x3DD8 */ u8 pad3dd8[3];
    /* 0x3DDB */ u8 amax;
} FxSwarm128bWork;

typedef struct FxSwarm128bScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec start;
    /* 0x0010 */ u8 pad10[0xCE0 - 0x10];
    /* 0x0CE0 */ Vec pts[128];
    /* 0x12E0 */ f32 size[128];
    /* 0x14E0 */ u8 alpha[128];
} FxSwarm128bScratch;

static void fx_swarm128b_place(void* unused, FxSwarm128bWork* w, FxSwarm128bScratch* s)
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
            w->org[i] = s->start;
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
