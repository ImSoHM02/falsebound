/* Same code as fx_streak1_place, with other field offsets and constants. */
/*
 * Places the single streak of a streak effect: the start is the effect position, the end the start plus the
 * vector from point a (0x60) to point b (0x6C) scaled by reach_scale (times reach_mul on odd frames).
 */
typedef struct FxStreak1PlaceR1Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0xB4];
    /* 0x0CC */ Vec pos;
    /* 0x0D8 */ Vec a;
    /* 0x0E4 */ Vec b;
    /* 0x0F0 */ u8 padF0[0x1C];
    /* 0x10C */ f32 reach_scale;
    /* 0x110 */ u8 pad110[0x4];
    /* 0x114 */ f32 reach_mul;
} FxStreak1PlaceR1Work;

typedef struct FxStreak1PlaceR1Scratch {
    /* 0x000 */ Vec p;
    /* 0x00C */ Vec v;
} FxStreak1PlaceR1Scratch;

static void fx_streak1_place_r1(void* unused, FxStreak1PlaceR1Work* w, FxStreak1PlaceR1Scratch* s)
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
