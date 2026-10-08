/*
 * Places the 9 points of a bolt: the bolt starts at the work-area origin plus the scratch direction scaled by
 * the progress / 16384, and its points are spread over the direction scaled by the remaining time (the time
 * left, clamped to 0..0x4000) in eighths.
 */
typedef struct FxLine9Work {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ Vec origin;
    /* 0x08C */ u8 pad8c[0xE8 - 0x8C];
    /* 0x0E8 */ s32 life;
    /* 0x0EC */ u8 padec[4];
    /* 0x0F0 */ s32 prog;
} FxLine9Work;

typedef struct FxLine9Scratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ u8 padc[0x624 - 0xC];
    /* 0x624 */ Vec pts[9];
} FxLine9Scratch;

static void fx_line9_place(void* unused, FxLine9Work* w, FxLine9Scratch* s)
{
    Vec e;
    s32 q;
    s32 r;
    s32 k;
    f32 fx;
    f32 fy;
    f32 fz;

    q = w->prog;
    if (q < 0) {
        q = 0;
    } else if (q > 0x4000) {
        q = 0x4000;
    }
    e.x = (s->dir.x * (f32)q) / 16384.0f;
    e.y = (s->dir.y * (f32)q) / 16384.0f;
    e.z = (s->dir.z * (f32)q) / 16384.0f;
    PSVECAdd(&w->origin, &e, &e);
    r = w->life - w->prog;
    if (r < 0) {
        r = 0;
    } else if (r > 0x4000) {
        r = 0x4000;
    }
    fx = (s->dir.x * (f32)r) / 16384.0f;
    fy = (s->dir.y * (f32)r) / 16384.0f;
    fz = (s->dir.z * (f32)r) / 16384.0f;
    for (k = 0; k <= 8; k++) {
        s->pts[k].x = fx * (f32)k * 0.125f;
        s->pts[k].y = fy * (f32)k * 0.125f;
        s->pts[k].z = fz * (f32)k * 0.125f;
        PSVECAdd(&e, &s->pts[k], &s->pts[k]);
    }
}
