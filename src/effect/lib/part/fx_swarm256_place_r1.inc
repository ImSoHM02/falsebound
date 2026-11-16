/* Same code as fx_swarm256_place, with other field offsets and constants. */
/*
 * Places the 256 sparks of a swarm: spark i lies on a sphere-like shell of radius radius_grow * sin(progress), at
 * angles that advance by fixed steps per spark, lifted by a wobble of the progress, and is moved to its own
 * origin (reset to the effect position while the progress is 0 or less). Its glow size and its alpha follow
 * the progress.
 */
typedef struct FxSwarm256PlaceR1Work {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pos;
    /* 0x024 */ u8 pad24[0x934];
    /* 0x958 */ Vec out[128];
    /* 0xF58 */ s32 prog[128];
    /* 0x1158 */ u8 pad1158[0x110];
    /* 0x1268 */ f32 radius_grow;
    /* 0x126C */ f32 size_wobble;
    /* 0x1270 */ f32 size_grow;
    /* 0x1274 */ u8 pad1274[0x3];
    /* 0x1277 */ u8 amax;
} FxSwarm256PlaceR1Work;

typedef struct FxSwarm256PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0xA80];
    /* 0xA80 */ Vec pts[128];
    /* 0x1080 */ f32 size[128];
    /* 0x1280 */ u8 pad1280[0x200];
    /* 0x1480 */ u8 alpha[128];
} FxSwarm256PlaceR1Scratch;

static void fx_swarm256_place_r1(void* unused, FxSwarm256PlaceR1Work* w, FxSwarm256PlaceR1Scratch* s)
{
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
            w->out[i] = w->pos;
        }
        radius = w->radius_grow * math_sin(progress);
        y = radius * math_sin(tilt + 0x4000);
        x = radius * math_sin(tilt);
        glow_size = w->size_wobble * math_sin(wob_angle);
        glow_size = w->size_grow + glow_size;
        swell = math_sin(progress);
        s->size[i] = swell * glow_size;
        s->pts[i].x = x * math_sin(turn);
        s->pts[i].y = y;
        s->pts[i].z = x * math_sin(turn + 0x4000);
        PSVECAdd(&w->out[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
