/* Same code as fx_funnel_mesh, with other field offsets and constants. */
/*
 * The 9 x 9 grid of the funnel mesh: row m lies at the height start_y + m * span_y / 8
 * where start_y = origin.z * sweep_start / 16384 (sweep_start clamped to 0..0x4000) and span_y = origin.z *
 * (sweep_end - sweep_start) / 16384 (clamped the same way); the points of a row are
 * on a circle of radius radius, 8 steps of 45 degrees (the last repeats the first).
 */
typedef struct FxFunnelMeshR2Work {
    /* 0x000 */ u8 pad0[0x114];
    /* 0x114 */ s32 sweep_end;
    /* 0x118 */ u8 pad118[0x4];
    /* 0x11C */ s32 sweep_start;
    /* 0x120 */ u8 pad120[0x3C];
    /* 0x15C */ f32 radius;
} FxFunnelMeshR2Work;

static void fx_funnel_mesh_r2(void* unused, FxFunnelMeshR2Work* w, FxFnScratch* s)
{
    s32 start_prog;
    s32 span_prog;
    s32 row;
    s32 k;
    s32 angle;
    f32 radius;
    f32 row_y;
    f32 span_y;
    f32 start_y;

    start_prog = w->sweep_start;
    if (start_prog < 0) {
        start_prog = 0;
    } else if (start_prog > 0x4000) {
        start_prog = 0x4000;
    }
    start_y = s->origin.z * (f32)start_prog / 16384.0f;
    span_prog = w->sweep_end - w->sweep_start;
    if (span_prog < 0) {
        span_prog = 0;
    } else if (span_prog > 0x4000) {
        span_prog = 0x4000;
    }
    span_y = s->origin.z * (f32)span_prog / 16384.0f;
    radius = w->radius;
    for (row = 0; row <= 8; row++) {
        row_y = start_y + span_y * (f32)row / 8.0f;
        for (k = 0; k <= 8; k++) {
            angle = (k << 16) / 8;
            s->grid[row][k].x = radius * math_sin(angle);
            s->grid[row][k].y = row_y;
            s->grid[row][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
