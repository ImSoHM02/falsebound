/* Retargeted from fx_funnel_line (same code at other offsets and constants). */
/*
 * The 9 points of the funnel's axis: start = p60 + dir * t84 / 16384
 * (t84 clamped to 0..0x4000, dir the scratch's first Vec), step = dir *
 * (t7c - t84, clamped the same way) / 16384; point k is start + step * k / 8.
 */
typedef struct FxFnLineWork_fxfunnelliner2 {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ Vec p60;
    /* 0x08C */ u8 pad8C[0x10];
    /* 0x09C */ s32 t7c;
    /* 0x0A0 */ u8 padA0[0x4];
    /* 0x0A4 */ s32 t84;
} FxFnLineWork_fxfunnelliner2;

typedef struct FxFnLineScratch_fxfunnelliner2 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dir;
    /* 0x018 */ u8 pad18[0x1320];
    /* 0x1338 */ Vec pt[9];
} FxFnLineScratch_fxfunnelliner2;

static void fx_funnel_line_r2(void* unused, FxFnLineWork_fxfunnelliner2* w, FxFnLineScratch_fxfunnelliner2* s)
{
    Vec v;
    s32 t;
    s32 u;
    s32 k;
    f32 dx;
    f32 dy;
    f32 dz;

    t = w->t84;
    if (t < 0) {
        t = 0;
    } else if (t > 0x4000) {
        t = 0x4000;
    }
    v.x = s->dir.x * (f32)t / 16384.0f;
    v.y = s->dir.y * (f32)t / 16384.0f;
    v.z = s->dir.z * (f32)t / 16384.0f;
    PSVECAdd(&w->p60, &v, &v);
    u = w->t7c - w->t84;
    if (u < 0) {
        u = 0;
    } else if (u > 0x4000) {
        u = 0x4000;
    }
    dx = s->dir.x * (f32)u / 16384.0f;
    dy = s->dir.y * (f32)u / 16384.0f;
    dz = s->dir.z * (f32)u / 16384.0f;
    for (k = 0; k <= 8; k++) {
        s->pt[k].x = dx * (f32)k * 0.125f;
        s->pt[k].y = dy * (f32)k * 0.125f;
        s->pt[k].z = dz * (f32)k * 0.125f;
        PSVECAdd(&v, &s->pt[k], &s->pt[k]);
    }
}
