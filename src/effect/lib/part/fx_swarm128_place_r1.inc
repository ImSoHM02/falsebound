/* Same code as fx_swarm128_place, with other field offsets and constants. */
/*
 * Places the 128 sparks of a swarm (the b032 family; like fx_swarm256_place): spark i lies on a shell of
 * radius radius_grow * sin(progress) at angles that advance by fixed steps per spark, lifted by a wobble, and is
 * moved to its own origin (reset to one of two start points, by parity of i, while the progress is 0 or less).
 * Glow size and alpha follow the progress; when flick is set, odd frames enlarge the glow by 1.2 and dim the
 * alpha by 0.7.
 */
typedef struct FxSwarm128PlaceR1Work {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x2B74];
    /* 0x2BB8 */ Vec start[2];
    /* 0x2BD0 */ Vec org[128];
    /* 0x31D0 */ s32 prog[128];
    /* 0x33D0 */ u8 pad33D0[0x100];
    /* 0x34D0 */ f32 flick;
    /* 0x34D4 */ u8 pad34D4[0x14];
    /* 0x34E8 */ f32 radius_grow;
    /* 0x34EC */ f32 size_base;
    /* 0x34F0 */ f32 size_grow;
    /* 0x34F4 */ f32 size_wobble;
    /* 0x34F8 */ u8 pad34F8[0x3];
    /* 0x34FB */ u8 amax;
} FxSwarm128PlaceR1Work;

typedef struct FxSwarm128PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x460];
    /* 0x460 */ Vec pts[128];
    /* 0xA60 */ f32 size[128];
    /* 0xC60 */ u8 alpha[128];
} FxSwarm128PlaceR1Scratch;

static void fx_swarm128_place_r1(void* unused, FxSwarm128PlaceR1Work* w, FxSwarm128PlaceR1Scratch* s)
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
            w->org[i] = w->start[i % 2];
        }
        radius = w->radius_grow * math_sin(progress);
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
