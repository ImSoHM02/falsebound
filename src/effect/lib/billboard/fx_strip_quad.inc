/*
 * Strip between two camera-space points, see fxlib.h. The points are
 * projected on the 640 x 480 screen (focal length 633) to find the direction
 * of the strip on screen. The corners are then offset perpendicular to it by
 * half the width, at the depth of the point.
 */
static f32 fx_strip_quad(Vec* out, Vec a, Vec b, f32* zrange, f32 wa, f32 wb)
{
    Vec span;
    Vec scr_a;
    Vec scr_b;
    f32 scale_a;
    f32 scale_b;
    f32 ang;
    f32 sin_t;
    f32 cos_t;
    s32 turn;

    scale_a = 633.0f / -a.z;
    scale_b = 633.0f / -b.z;
    scr_a.x = a.x * scale_a / 640.0f;
    scr_a.y = a.y * scale_a / 480.0f;
    scr_a.z = a.z;
    scr_b.x = b.x * scale_b / 640.0f;
    scr_b.y = b.y * scale_b / 480.0f;
    scr_b.z = b.z;
    PSVECSubtract(&scr_a, &scr_b, &span);
    ang = fx_atan2(span.x, span.y);
    turn = (s32)(32768.0f * ang / 3.1415927f) + 0x4000;
    sin_t = math_sin(turn);
    cos_t = math_sin(turn + 0x4000);
    out[0] = a;
    out[0].x = a.x + sin_t * wa / 2.0f;
    out[0].y = a.y + cos_t * wa / 2.0f;
    out[1] = a;
    out[1].x = a.x - sin_t * wa / 2.0f;
    out[1].y = a.y - cos_t * wa / 2.0f;
    out[2] = b;
    out[2].x = b.x - sin_t * wb / 2.0f;
    out[2].y = b.y - cos_t * wb / 2.0f;
    out[3] = b;
    out[3].x = b.x + sin_t * wb / 2.0f;
    out[3].y = b.y + cos_t * wb / 2.0f;
    if (zrange[1] < zrange[0]) {
        zrange[0] = zrange[1];
    }
    return zrange[0];
}
