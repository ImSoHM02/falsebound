/*
 * Places the streaks of a streak effect: for each of the n streaks the start point is copied from the
 * work area and the end point is the start plus the streak vector (b - a) scaled by k208 (times k210 once the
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
    /* 0x208 */ f32 k208;
    /* 0x20C */ u8 pad20c[4];
    /* 0x210 */ f32 k210;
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
    s32 i;
    s32 n;
    s32 r;
    Vec d;
    f32 f;

    n = w->n;
    for (i = 0; i < n; i++) {
        PSVECSubtract(&w->b[i], &w->a[i], &d);
        if (w->stage[i] < 2) {
            f = w->k208;
        } else {
            f = w->k208 * w->k210;
        }
        s->rec[i].p = w->pos[i];
        s->rec[i].v.x = d.x * f;
        s->rec[i].v.y = d.y * f;
        s->rec[i].v.z = d.z * f;
        PSVECAdd(&w->pos[i], &s->rec[i].v, &s->rec[i].v);
        if (w->stage[i] < 3) {
            s->alpha[i] = w->amax;
        } else {
            r = 7 - w->stage[i];
            if (r < 0) {
                r = 0;
            }
            s->alpha[i] = (w->amax * r) / 10;
        }
    }
}
