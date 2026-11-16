/*
 * Builds the four quads (16 vertices, a thin band and a wide band on each side) of a
 * line drawn between two view-space points `a` and `b`. The points are projected
 * to the screen (633 / -z scale, 640 x 480 window) only to find the direction of the
 * line; the band offsets (width w0 at a, w1 at b; k times wider for the outer band)
 * are applied in view space along the perpendicular, using the sine table
 * (math_sin, 0x8000 per half turn). depth[0] is raised to depth[1] when
 * depth[1] is larger. Returns depth[0].
 */
static f32 fx_line_quads(Vec* out, Vec a, Vec b, f32* depth, f32 w0, f32 w1, f32 k)
{
    Vec span;
    Vec scr_a;
    Vec scr_b;
    f32 scale_a;
    f32 scale_b;
    f32 outer_w0;
    f32 ang;
    s32 turn;
    f32 sin_t;
    f32 outer_w1;
    f32 cos_t;
    f32 a_dx;
    f32 a_dy;
    f32 b_dx;
    f32 b_dy;
    f32 a_outer_dx;
    f32 a_outer_dy;
    f32 b_outer_dx;
    f32 b_outer_dy;

    scale_a = 633.0f / -a.z;
    scale_b = 633.0f / -b.z;
    scr_a.x = a.x * scale_a / 640.0f;
    scr_a.y = a.y * scale_a / 480.0f;
    scr_a.z = a.z;
    scr_b.x = b.x * scale_b / 640.0f;
    scr_b.y = b.y * scale_b / 480.0f;
    scr_b.z = b.z;
    outer_w0 = w0 * k;
    outer_w1 = w1 * k;
    PSVECSubtract(&scr_a, &scr_b, &span);
    ang = fx_atan2(span.x, span.y);
    turn = (s32)(32768.0f * ang / 3.1415927f) + 0x4000;
    sin_t = math_sin(turn);
    cos_t = math_sin(turn + 0x4000);
    a_dx = sin_t * w0;
    a_dy = cos_t * w0;
    b_dx = sin_t * w1;
    b_dy = cos_t * w1;
    a_outer_dx = sin_t * outer_w0;
    a_outer_dy = cos_t * outer_w0;
    b_outer_dx = sin_t * outer_w1;
    b_outer_dy = cos_t * outer_w1;
    out[0] = a;
    out[0].x = a.x + a_dx;
    out[0].y = a.y + a_dy;
    out[1] = a;
    out[2] = b;
    out[3] = b;
    out[3].x = b.x + b_dx;
    out[3].y = b.y + b_dy;
    out[4] = a;
    out[4].x = a.x - a_dx;
    out[4].y = a.y - a_dy;
    out[5] = a;
    out[6] = b;
    out[7] = b;
    out[7].x = b.x - b_dx;
    out[7].y = b.y - b_dy;
    out[8] = a;
    out[8].x = a.x + a_outer_dx;
    out[8].y = a.y + a_outer_dy;
    out[9] = out[0];
    out[10] = out[3];
    out[11] = b;
    out[11].x = b.x + b_outer_dx;
    out[11].y = b.y + b_outer_dy;
    out[12] = a;
    out[12].x = a.x - a_outer_dx;
    out[12].y = a.y - a_outer_dy;
    out[13] = out[4];
    out[14] = out[7];
    out[15] = b;
    out[15].x = b.x - b_outer_dx;
    out[15].y = b.y - b_outer_dy;
    if (depth[1] > depth[0]) {
        depth[0] = depth[1];
    }
    return depth[0];
}
