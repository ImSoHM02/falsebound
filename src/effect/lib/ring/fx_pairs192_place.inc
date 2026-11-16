/*
 * Places the 192 spark pairs of the b091 family: spark i has the progress prog[i] (clamped to 0..0x4000); its
 * two points are on a sphere around the work-area position (radius `radius` * sin(progress), angles n * 0x2953 and
 * n * 0x6232 plus (n % 3) * 0x2556 and (n % 5) * 0x1235 with n = i + 7, the second point 0x1000 of progress behind
 * the first), the glow size is 1 and the alpha is full until the progress reaches 0x2000, then fades over the rest.
 */
typedef struct FxPairs192Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec pos;
    /* 0x020 */ u8 pad20[0x1C8 - 0x20];
    /* 0x1C8 */ s32 prog[192];
    /* 0x4C8 */ u8 pad4c8[0x7CC - 0x4C8];
    /* 0x7CC */ f32 radius;
    /* 0x7D0 */ u8 pad7d0[0x7DA - 0x7D0];
    /* 0x7DA */ u8 amax;
} FxPairs192Work;

typedef struct FxPairs192Scratch {
    /* 0x0000 */ u8 pad0[0x298C];
    /* 0x298C */ Vec pts[192][2];
    /* 0x3B8C */ f32 size[192];
    /* 0x3E8C */ u8 alpha[192];
} FxPairs192Scratch;

static void fx_pairs192_place(void* unused, FxPairs192Work* w, FxPairs192Scratch* s)
{
    s32 i;
    s32 k;
    s32 n = 7;
    s32 progress;
    s32 trail_prog;
    s32 turn;
    s32 tilt;
    f32 radius;
    f32 lift;
    f32 flat;

    for (i = 0; i < 192; i++, n++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        trail_prog = progress;
        tilt = n * 0x2953 + (n % 3) * 0x2556;
        turn = n * 0x6232 + (n % 5) * 0x1235;
        for (k = 0; k < 2; k++, trail_prog -= 0x1000) {
            if (trail_prog < 0) {
                trail_prog = 0;
            }
            if (trail_prog > 0x4000) {
                trail_prog = 0x4000;
            }
            radius = w->radius * math_sin(trail_prog);
            lift = radius * math_sin(tilt);
            flat = radius * math_sin(tilt + 0x4000);
            s->pts[i][k].x = flat * math_sin(turn);
            s->pts[i][k].y = lift;
            s->pts[i][k].z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&w->pos, &s->pts[i][k], &s->pts[i][k]);
        }
        s->size[i] = 1.0f;
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 16384;
        }
    }
}
