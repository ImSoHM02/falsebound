/*
 * Strip between two camera-space points, see fxlib.h. The points are
 * projected on the 640 x 480 screen (focal length 633) to find the direction
 * of the strip on screen; the corners are then offset perpendicular to it by
 * half the width, at the depth of the point.
 */
extern f64 atan2(f64, f64);
f32 fn_800A99F4(s32 angle);

static f32 fx_strip_quad(Vec* out, Vec* a, Vec* b, f32* zrange, f32 wa, f32 wb)
{
    Vec d, pa, pb;
    f32 sa, sb, ang, s, c, dx, dy;
    s32 t;

    sa = 633.0f / -a->z;
    sb = 633.0f / -b->z;
    pa.x = a->x * sa;
    pa.y = a->y * sa;
    pb.x = b->x * sb;
    pb.y = b->y * sb;
    pa.x /= 640.0f;
    pa.y /= 480.0f;
    pb.x /= 640.0f;
    pb.y /= 480.0f;
    pa.z = a->z;
    pb.z = b->z;
    PSVECSubtract(&pa, &pb, &d);
    if (d.y == 0.0f) {
        if (d.x >= 0.0f) {
            ang = 1.5707964f;
        } else {
            ang = -1.5707964f;
        }
    } else {
        ang = atan2(d.x, d.y);
    }
    t = (s32)(32768.0f * ang / 3.1415927f) + 0x4000;
    s = fn_800A99F4(t);
    c = fn_800A99F4(t + 0x4000);
    out[0] = *a;
    out[0].x = a->x + s * wa * 0.5f;
    out[0].y = a->y + c * wa * 0.5f;
    out[1] = *a;
    out[1].x = a->x - s * wa * 0.5f;
    out[1].y = a->y - c * wa * 0.5f;
    out[2] = *b;
    out[2].x = b->x - s * wb * 0.5f;
    out[2].y = b->y - c * wb * 0.5f;
    out[3] = *b;
    out[3].x = b->x + s * wb * 0.5f;
    out[3].y = b->y + c * wb * 0.5f;
    if (zrange[1] < zrange[0]) {
        zrange[0] = zrange[1];
    }
    return zrange[0];
}
