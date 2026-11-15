/* Same code as fx_trails_place, with other field offsets and constants. */
/*
 * Positions of the 5 points of each of the 128 trails (FxTrailWork /
 * FxTrailScratch). Trail e has a progress value prog[e]; point k lags behind
 * it by k * step. The progress (clamped to 0..0x4000) drives the radius
 * (sin of progress + 90 degrees), a height wobble (sin of twice the
 * progress), and the fade-in of the alpha over the first half; the angles
 * advance by fixed steps per trail. live[e][k] is 0 for a point that has
 * reached the end of its path.
 */
typedef struct FxTrailsPlaceR1Scratch {
    /* 0x000 */ Vec pos[128][2];
    /* 0xC00 */ u8 padC00[0x400];
    /* 0x1000 */ s32 live[128][2];
    /* 0x1400 */ u8 alpha[128][2];
} FxTrailsPlaceR1Scratch;

static void fx_trails_place_r1(FxTrailHost* host, FxTrailWork* w, FxTrailsPlaceR1Scratch* s)
{
    s32 tilt;
    s32 turn;
    s32 e;
    s32 k;
    s32 head_prog;
    s32 progress;
    s32 lag;
    f32 radius = w->radius;
    f32 rise;
    f32 ring_r;
    f32 lift;
    f32 flat;

    for (e = 0; e < 128; e++) {
        head_prog = w->prog[e];
        tilt = e * 0x6385;
        turn = e * 0x9364;
        lag = 0;
        for (k = 0; k <= 1; k++) {
            progress = head_prog - lag;
            if (progress < 0) {
                progress = 0;
                s->live[e][k] = 1;
            } else if (progress < 0x4000) {
                s->live[e][k] = 1;
            } else {
                progress = 0x4000;
                s->live[e][k] = 0;
            }
            if (progress < 0x2000) {
                s->alpha[e][k] = w->alpha * progress / 8192;
            } else {
                s->alpha[e][k] = w->alpha;
            }
            ring_r = radius * math_sin(progress + 0x4000);
            lift = w->height * math_sin(progress * 2);
            rise = ring_r * math_sin(tilt);
            flat = ring_r * math_sin(tilt + 0x4000);
            s->pos[e][k].x = flat * math_sin(turn);
            s->pos[e][k].y = rise;
            s->pos[e][k].z = lift + flat * math_sin(turn + 0x4000);
            PSVECAdd(&w->center, &s->pos[e][k], &s->pos[e][k]);
            lag += w->step;
        }
    }
}
