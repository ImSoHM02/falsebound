/*
 * fx_line_quads with three quads (12 vertices): one band of width w0 at a and w1 at b on both sides of the line, and
 * the two outer edges (k times wider) as separate quads. The quads are drawn by the flat lightning effect (b082, b137).
 * Same projection, angle and depth rule as fx_line_quads.
 */
static f32 fx_line_quads3(Vec* out, Vec a, Vec b, f32* depth, f32 w0, f32 w1, f32 k)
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
    out[1].x = a.x - a_dx;
    out[1].y = a.y - a_dy;
    out[2] = b;
    out[2].x = b.x - b_dx;
    out[2].y = b.y - b_dy;
    out[3] = b;
    out[3].x = b.x + b_dx;
    out[3].y = b.y + b_dy;
    out[4] = a;
    out[4].x = a.x + a_outer_dx;
    out[4].y = a.y + a_outer_dy;
    out[5] = a;
    out[6] = b;
    out[7] = b;
    out[7].x = b.x + b_outer_dx;
    out[7].y = b.y + b_outer_dy;
    out[8] = a;
    out[8].x = a.x - a_outer_dx;
    out[8].y = a.y - a_outer_dy;
    out[9] = a;
    out[10] = b;
    out[11] = b;
    out[11].x = b.x - b_outer_dx;
    out[11].y = b.y - b_outer_dy;
    if (depth[1] > depth[0]) {
        depth[0] = depth[1];
    }
    return depth[0];
}
