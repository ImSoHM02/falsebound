/*
 * Places the streaks of a streak effect: for each of the n streaks the start point is copied from the
 * work area and the end point is the start plus the streak vector (b - a) scaled by reach_scale (times reach_mul once the
 * stage of the streak is 2 or more); the alpha stays full for the first 3 stages and then fades over 7
 * stages.
 */
typedef struct FxStreaksWork {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos[4];
    /* 0x074 */ u8 pad74[0x158 - 0x74];
    /* 0x158 */ s32 n;
    /* 0x15C */ u8 pad15c[0x17C - 0x15C];
    /* 0x17C */ s32 stage[4];
    /* 0x18C */ Vec a[4];
    /* 0x1BC */ Vec b[4];
    /* 0x1EC */ u8 pad1ec[0x208 - 0x1EC];
    /* 0x208 */ f32 reach_scale;
    /* 0x20C */ u8 pad20c[4];
    /* 0x210 */ f32 reach_mul;
    /* 0x214 */ u8 pad214[0x21B - 0x214];
    /* 0x21B */ u8 amax;
} FxStreaksWork;

typedef struct FxStreakRec {
    /* 0x00 */ Vec p;
    /* 0x0C */ Vec v;
} FxStreakRec;

typedef struct FxStreaksScratch {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ FxStreakRec rec[4];
    /* 0x70 */ u8 alpha[4];
} FxStreaksScratch;

static void fx_streaks_place(void* unused, FxStreaksWork* w, FxStreaksScratch* s)
{
    s32 n;
    s32 i;
    s32 fade_left;
    Vec span;
    f32 reach;

    n = w->n;
    for (i = 0; i < n; i++) {
        PSVECSubtract(&w->b[i], &w->a[i], &span);
        if (w->stage[i] < 2) {
            reach = w->reach_scale;
        } else {
            reach = w->reach_scale * w->reach_mul;
        }
        s->rec[i].p = w->pos[i];
        s->rec[i].v.x = span.x * reach;
        s->rec[i].v.y = span.y * reach;
        s->rec[i].v.z = span.z * reach;
        PSVECAdd(&w->pos[i], &s->rec[i].v, &s->rec[i].v);
        if (w->stage[i] < 3) {
            s->alpha[i] = w->amax;
        } else {
            fade_left = 7 - w->stage[i];
            if (fade_left < 0) {
                fade_left = 0;
            }
            s->alpha[i] = (w->amax * fade_left) / 10;
        }
    }
}
