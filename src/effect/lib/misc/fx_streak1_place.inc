/*
 * Places the single streak of a streak effect: the start is the effect position, the end the start plus the
 * vector from point a (0x60) to point b (0x6C) scaled by reach_scale (times reach_mul on odd frames).
 */
typedef struct FxStreak1Work {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 frame;
    /* 0x18 */ Vec pos;
    /* 0x24 */ u8 pad24[0x60 - 0x24];
    /* 0x60 */ Vec a;
    /* 0x6C */ Vec b;
    /* 0x78 */ u8 pad78[0x94 - 0x78];
    /* 0x94 */ f32 reach_scale;
    /* 0x98 */ u8 pad98[4];
    /* 0x9C */ f32 reach_mul;
} FxStreak1Work;

typedef struct FxStreak1Scratch {
    /* 0x00 */ Vec p;
    /* 0x0C */ Vec v;
} FxStreak1Scratch;

static void fx_streak1_place(void* unused, FxStreak1Work* w, FxStreak1Scratch* s)
{
    f32 reach;
    Vec span;

    reach = w->reach_scale;
    PSVECSubtract(&w->b, &w->a, &span);
    if (w->frame % 2 != 0) {
        reach = w->reach_scale * w->reach_mul;
    }
    s->p = w->pos;
    s->v.x = span.x * reach;
    s->v.y = span.y * reach;
    s->v.z = span.z * reach;
    PSVECAdd(&w->pos, &s->v, &s->v);
}
