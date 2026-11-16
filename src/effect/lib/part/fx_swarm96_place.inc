/*
 * Places the 96 trailing sparks of a swarm: spark i has two points on a sphere of radius radius_grow * sin(lag_prog)
 * round the effect centre (lag_prog is the spark progress, 0xA00 less for the second point; the angles come from fixed
 * offsets per spark), a glow size of 1 and an alpha that is full until the progress reaches 0x2000.
 */
typedef struct FxSwarm96Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0xE8 - 0x20];
    /* 0x0E8 */ s32 prog[96];
    /* 0x268 */ u8 pad268[0x3EC - 0x268];
    /* 0x3EC */ f32 radius_grow;
    /* 0x3F0 */ u8 pad3f0[0x3FA - 0x3F0];
    /* 0x3FA */ u8 amax;
} FxSwarm96Work;

typedef struct FxSwarm96Scratch {
    /* 0x0000 */ u8 pad0[0x119C];
    /* 0x119C */ Vec pts[96][2];
    /* 0x1A9C */ f32 size[96];
    /* 0x1C1C */ u8 alpha[96];
} FxSwarm96Scratch;

static void fx_swarm96_place(void* unused, FxSwarm96Work* w, FxSwarm96Scratch* s)
{
    s32 i;
    s32 j;
    s32 n = 7;
    s32 progress;
    s32 lag_prog;
    s32 turn;
    s32 tilt;
    f32 radius;
    f32 y;
    f32 x;

    for (i = 0; i < 96; i++, n++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        lag_prog = progress;
        tilt = n * 0x2A53 + (n % 3) * 0x2356;
        turn = n * 0x6232 + (n % 5) * 0x1235;
        for (j = 0; j < 2; j++, lag_prog -= 0xA00) {
            if (lag_prog < 0) {
                lag_prog = 0;
            }
            if (lag_prog > 0x4000) {
                lag_prog = 0x4000;
            }
            radius = w->radius_grow * math_sin(lag_prog);
            y = radius * math_sin(tilt);
            x = radius * math_sin(tilt + 0x4000);
            s->pts[i][j].x = x * math_sin(turn);
            s->pts[i][j].y = y;
            s->pts[i][j].z = x * math_sin(turn + 0x4000);
            PSVECAdd(&w->center, &s->pts[i][j], &s->pts[i][j]);
        }
        s->size[i] = 1.0f;
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 16384;
        }
    }
}
