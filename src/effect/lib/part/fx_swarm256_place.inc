/*
 * Places the 256 sparks of a swarm: spark i lies on a sphere-like shell of radius radius_grow * sin(progress), at
 * angles that advance by fixed steps per spark, lifted by a wobble of the progress, and is moved to its own
 * origin (reset to the effect position while the progress is 0 or less); its glow size and its alpha follow
 * the progress.
 */
typedef struct FxSwarm256Work {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec pos;
    /* 0x0024 */ u8 pad24[0x12BC - 0x24];
    /* 0x12BC */ Vec out[256];
    /* 0x1EBC */ s32 prog[256];
    /* 0x22BC */ u8 pad22bc[0x24CC - 0x22BC];
    /* 0x24CC */ f32 radius_grow;
    /* 0x24D0 */ f32 size_wobble;
    /* 0x24D4 */ f32 size_grow;
    /* 0x24D8 */ u8 pad24d8[3];
    /* 0x24DB */ u8 amax;
} FxSwarm256Work;

typedef struct FxSwarm256Scratch {
    /* 0x0000 */ u8 pad0[0x1500];
    /* 0x1500 */ Vec pts[256];
    /* 0x2100 */ f32 size[256];
    /* 0x2500 */ u8 pad2500[0x2900 - 0x2500];
    /* 0x2900 */ u8 alpha[256];
} FxSwarm256Scratch;

static void fx_swarm256_place(void* unused, FxSwarm256Work* w, FxSwarm256Scratch* s)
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
    for (i = 0; i < 256; i++) {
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
