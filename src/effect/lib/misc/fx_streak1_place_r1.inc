/* Retargeted from fx_streak1_place (same code at other offsets and constants). */
/*
 * Places the single streak of a streak effect: the start is the effect position, the end the start plus the
 * vector from point a (0x60) to point b (0x6C) scaled by k94 (times k9c on odd frames).
 */
typedef struct FxStreak1Work_fxstreak1placer1 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0xB4];
    /* 0x0CC */ Vec pos;
    /* 0x0D8 */ Vec a;
    /* 0x0E4 */ Vec b;
    /* 0x0F0 */ u8 padF0[0x1C];
    /* 0x10C */ f32 k94;
    /* 0x110 */ u8 pad110[0x4];
    /* 0x114 */ f32 k9c;
} FxStreak1Work_fxstreak1placer1;

typedef struct FxStreak1Scratch_fxstreak1placer1 {
    /* 0x000 */ Vec p;
    /* 0x00C */ Vec v;
} FxStreak1Scratch_fxstreak1placer1;

static void fx_streak1_place_r1(void* unused, FxStreak1Work_fxstreak1placer1* w, FxStreak1Scratch_fxstreak1placer1* s)
{
    f32 f;
    Vec d;

    f = w->k94;
    PSVECSubtract(&w->b, &w->a, &d);
    if (w->frame % 2 != 0) {
        f = w->k94 * w->k9c;
    }
    s->p = w->pos;
    s->v.x = d.x * f;
    s->v.y = d.y * f;
    s->v.z = d.z * f;
    PSVECAdd(&w->pos, &s->v, &s->v);
}
