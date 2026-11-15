/* Same code as fx_funnel_line, with other field offsets and constants. */
/*
 * The 9 points of the funnel's axis: start = p60 + dir * t84 / 16384
 * (t84 clamped to 0..0x4000, dir the scratch's first Vec), step = dir *
 * (t7c - t84, clamped the same way) / 16384; point k is start + step * k / 8.
 */
typedef struct FxFunnelLineR2Work {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ Vec p60;
    /* 0x08C */ u8 pad8C[0x10];
    /* 0x09C */ s32 t7c;
    /* 0x0A0 */ u8 padA0[0x4];
    /* 0x0A4 */ s32 t84;
} FxFunnelLineR2Work;

typedef struct FxFunnelLineR2Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dir;
    /* 0x018 */ u8 pad18[0x1320];
    /* 0x1338 */ Vec pt[9];
} FxFunnelLineR2Scratch;

static void fx_funnel_line_r2(void* unused, FxFunnelLineR2Work* w, FxFunnelLineR2Scratch* s)
{
    Vec start;
    s32 start_prog;
    s32 span_prog;
    s32 k;
    f32 dx;
    f32 dy;
    f32 dz;

    start_prog = w->t84;
    if (start_prog < 0) {
        start_prog = 0;
    } else if (start_prog > 0x4000) {
        start_prog = 0x4000;
    }
    start.x = s->dir.x * (f32)start_prog / 16384.0f;
    start.y = s->dir.y * (f32)start_prog / 16384.0f;
    start.z = s->dir.z * (f32)start_prog / 16384.0f;
    PSVECAdd(&w->p60, &start, &start);
    span_prog = w->t7c - w->t84;
    if (span_prog < 0) {
        span_prog = 0;
    } else if (span_prog > 0x4000) {
        span_prog = 0x4000;
    }
    dx = s->dir.x * (f32)span_prog / 16384.0f;
    dy = s->dir.y * (f32)span_prog / 16384.0f;
    dz = s->dir.z * (f32)span_prog / 16384.0f;
    for (k = 0; k <= 8; k++) {
        s->pt[k].x = dx * (f32)k / 8.0f;
        s->pt[k].y = dy * (f32)k / 8.0f;
        s->pt[k].z = dz * (f32)k / 8.0f;
        PSVECAdd(&start, &s->pt[k], &s->pt[k]);
    }
}
