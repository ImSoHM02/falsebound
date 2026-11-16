/*
 * The trail of the orb ring of the z064 family: 33 widths that taper to zero over the length (width i is
 * head_width * (1 - i / 32)), and a history of 33 points that shifts by one every frame (the newest point is the scratch's
 * origin); on the first frame the whole history is that point.
 */
typedef struct FxTrailPlaceWork {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x558 - 0x4C];
    /* 0x558 */ Vec h[33];
    /* 0x6E4 */ u8 pad6E4[0x768 - 0x6E4];
    /* 0x768 */ f32 head_width;
} FxTrailPlaceWork;

typedef struct FxTrailPlaceScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec pos;
    /* 0x010 */ u8 pad10[0x5DC - 0x10];
    /* 0x5DC */ f32 width[33];
} FxTrailPlaceScratch;

static void fx_trail_place_p1(void* unused, FxTrailPlaceWork* w, FxTrailPlaceScratch* s)
{
    int i;

    for (i = 0; i <= 32; i++) {
        s->width[i] = w->head_width - w->head_width * (f32)i / 32.0f;
    }
    for (i = 32; i > 0; i--) {
        w->h[i] = w->h[i - 1];
    }
    w->h[0] = s->pos;
    if (w->frame == 0) {
        for (i = 0; i <= 32; i++) {
            w->h[i] = w->h[0];
        }
    }
}
