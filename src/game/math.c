#include <game/math.h>

#include <dolphin/mtx.h>
#include <game/camera.h>

/*
 * The game calls these libm functions through plain externs. <math.h> would
 * pull in an inline sqrtf (math_ppc.h) that is C++-mangled. The original
 * does not have it, so they are declared here.
 */
float sinf(float x);
float cosf(float x);
float atan2f(float y, float x);
double __frsqrte(double x);

/*
 * The original unit had an `extern inline float sqrtf` in scope (plain C, so
 * the symbol is not mangled). With -inline off every call stays a bl and the
 * compiler emits the body as a weak function right after the first caller
 * (math_plane_from_points). The linker keeps MSL's strong sqrtf and drops this copy. Its
 * only trace in the retail binary is the pair of double literals 0.5 and 3.0
 * in this unit's .rodata, which this definition reproduces.
 */
extern inline float sqrtf(float x)
{
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte((double) x);

        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (float) (x * guess);
        return y;
    }
    return x;
}

/*
 * Not referenced by the retail binary (the linker dropped them). The unit's .rodata starts
 * with a zeroed 0x30-byte aggregate and the literals 0.0, the signed int-to-float constant,
 * 320, 10, 633, 0.1, 16383.999 and the unsigned int-to-float constant. They come before any of
 * the functions below loads a literal, so the original file had unreferenced code in front of
 * them. These placeholders only recreate those literals in that order. There are two functions
 * because the conversion constants of a function come after its other literals.
 * Matching shape: docs/hard-functions.md, math_dead_a.
 */
f32 math_dead_a(int n, Mtx out)
{
    Mtx m = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };

    PSMTXCopy(m, out);
    out[0][3] = 0.0f;
    return (f32) n;
}

/* Matching shape: docs/hard-functions.md, math_dead_a. */
f32 math_dead_b(u32 u, f32 depth)
{
    depth = depth * 320.0f;
    depth = depth + 10.0f;
    depth = depth / 633.0f;
    if (depth < 0.1f) {
        depth = 0.1f;
    }
    depth = depth * 16383.999f;
    return depth + (f32) u;
}

/* Intersection of the line a to b with the plane, not clamped to the segment. Returns 0 when the line is parallel to
   it. */
s32 math_plane_intersect_line(GamePlane* plane, Vec* a, Vec* b, Vec* out)
{
    f32 num = -plane->d - (plane->normal.x * a->x + plane->normal.y * a->y + plane->normal.z * a->z);
    f32 dx = b->x - a->x;
    f32 denom = plane->normal.x * dx + plane->normal.y * (b->y - a->y) + plane->normal.z * (b->z - a->z);
    f32 frac;

    if (((denom >= 0.0f) ? denom : -denom) < 0.000001f) {
        return 0;
    }
    frac = num / denom;
    out->x = frac * dx + a->x;
    out->y = frac * (b->y - a->y) + a->y;
    out->z = frac * (b->z - a->z) + a->z;
    return 1;
}

/* Signed distance of p from the plane; 0.0 for a degenerate plane. */
f32 math_plane_distance(GamePlane* plane, Vec* p)
{
    f32 len = plane->len;

    if (((len >= 0.0f) ? len : -len) < 0.000001f) {
        return 0.0f;
    }
    return (plane->d + (plane->normal.x * p->x + plane->normal.y * p->y + plane->normal.z * p->z)) / len;
}

/* Plane through three points. */
void math_plane_from_points(Vec* a, Vec* b, Vec* c, GamePlane* out)
{
    out->normal.x = a->y * (b->z - c->z) + b->y * (c->z - a->z) + c->y * (a->z - b->z);
    out->normal.y = a->z * (b->x - c->x) + b->z * (c->x - a->x) + c->z * (a->x - b->x);
    out->normal.z = a->x * (b->y - c->y) + b->x * (c->y - a->y) + c->x * (a->y - b->y);
    out->d = a->x * (b->z * c->y - b->y * c->z) + a->y * (b->x * c->z - b->z * c->x) + a->z * (b->y * c->x - b->x * c->y);
    out->len = sqrtf(out->normal.x * out->normal.x + out->normal.y * out->normal.y + out->normal.z * out->normal.z);
}

/* Intersection of the 2D segments p0 to p1 and q0 to q1. Returns 0 when they are parallel or do not meet. */
s32 math_segment_intersect_2d(Vec2* p0, Vec2* p1, Vec2* q0, Vec2* q1, Vec2* out)
{
    f32 dpx = p1->x - p0->x;
    f32 dpy = p1->y - p0->y;
    f32 dqx = q1->x - q0->x;
    f32 cross = dqx * dpy - dpx * (q1->y - q0->y);
    f32 frac_p;
    f32 s;

    if (((cross >= 0.0f) ? cross : -cross) < 0.000001f) {
        return 0;
    }
    frac_p = (dpx * (q0->y - p0->y) - dpy * (q0->x - p0->x)) / cross;
    if (frac_p < 0.0f || frac_p > 1.0f) {
        return 0;
    }
    s = ((frac_p * dqx + q0->x) - p0->x) / dpx;
    if (s < 0.0f || s > 1.0f) {
        return 0;
    }
    out->x = s * dpx + p0->x;
    out->y = s * dpy + p0->y;
    return 1;
}

/* Centroid of count points. Returns 0 when count is 0. */
s32 math_centroid(s32 count, Vec* points, Vec* out)
{
    s32 n;

    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (count == 0) {
        return 0;
    }
    for (n = count; n > 0; n--) {
        out->x += points->x;
        out->y += points->y;
        out->z += points->z;
        points++;
    }
    out->x /= (f32) count;
    out->y /= (f32) count;
    out->z /= (f32) count;
    return 1;
}

/* Depth of v in view space (-z after the view matrix); a NULL view takes the current camera's. */
f32 math_view_depth(MtxPtr view, Vec* v)
{
    Vec p;

    if (view == NULL) {
        view = cam_get_view_mtx_ptr();
    }
    PSMTXMultVec(view, v, &p);
    return -p.z;
}

/* Turns a camera-space point into world space with the current camera's inverse view matrix. Returns 0 when out is
   NULL. */
s32 math_cam_to_world(Vec* out, f32 x, f32 y, f32 z)
{
    Mtx m;

    if (out == NULL) {
        return 0;
    }
    out->x = x;
    out->y = y;
    out->z = z;
    cam_copy_inv_view_mtx(m);
    PSMTXMultVec(m, out, out);
    return 1;
}

/* Turns a point of the image plane (z = -633, the focal length of the 640 by 480 screen) into world space. */
s32 math_image_plane_to_world(Vec* out, f32 x, f32 y)
{
    return math_cam_to_world(out, x, y, -633.0f);
}

/* Transforms count_m1 + 1 vertices of src through view into the position slots of prim. Returns whether their average
   depth is at least 0.1, which goes to *depth when given. */
s32 math_prim_to_view(register Vec* src, register MtxPtr view, GfxPrim* prim, f32* depth)
{
    register f32* out = (f32*) GFX_PRIM_DATA(prim);
    u64 prog = prim->vtx_prog;
    f32 sum;
    s32 count = prim->count_m1 + 1;
    f32 view_depth;

    sum = 0.0f;
    if (view == NULL) {
        view = cam_get_view_mtx_ptr();
    }
    asm {
        psq_l f4, 0(view), 0, 0
        psq_l f5, 8(view), 0, 0
        psq_l f6, 16(view), 0, 0
        psq_l f7, 24(view), 0, 0
        psq_l f8, 32(view), 0, 0
        psq_l f9, 40(view), 0, 0
    }
    while ((prog & 0xF) != 0) {
        switch (prog & 0xF) {
        case 9:
            asm {
                psq_l f10, 0(src), 0, 0
                psq_l f11, 8(src), 1, 0
                addi src, src, 12
                ps_mul f12, f4, f10
                ps_madd f12, f5, f11, f12
                ps_sum0 f13, f12, f13, f12
                ps_mul f12, f6, f10
                psq_st f13, 0(out), 1, 0
                ps_madd f12, f7, f11, f12
                ps_sum0 f13, f12, f13, f12
                ps_mul f12, f8, f10
                psq_st f13, 4(out), 1, 0
                ps_madd f12, f9, f11, f12
                ps_sum0 f13, f12, f13, f12
                psq_st f13, 8(out), 1, 0
            }
            sum += out[2];
            out += 3;
            break;
        case 0xB:
            out += 1;
            break;
        case 0xD:
            out += 2;
            break;
        }
        prog >>= 4;
    }
    view_depth = -(sum / (f32) count);
    if (depth != NULL) {
        *depth = view_depth;
    }
    if (view_depth < 0.1f) {
        return 0;
    }
    return 1;
}

/* Transforms pos through view; *depth gets -z. Returns 1 when the depth is at least 0.1. */
s32 math_world_to_view(Vec* pos, MtxPtr view, Vec* view_pos, f32* depth)
{
    f32 view_depth;

    if (view == NULL) {
        view = cam_get_view_mtx_ptr();
    }
    PSMTXMultVec(view, pos, view_pos);
    view_depth = -view_pos->z;
    if (depth != NULL) {
        *depth = view_depth;
    }
    if (view_depth < 0.1f) {
        return 0;
    }
    return 1;
}

/* Builds scale, then rotation, then translation into out; each part is optional. */
void math_build_srt(Mtx out, Vec* scale, Vec* rot, Vec* trans)
{
    Mtx m;

    if (scale != NULL) {
        math_mtx_scale(out, scale);
    } else {
        PSMTXIdentity(out);
    }
    if (rot != NULL) {
        math_mtx_euler(m, rot);
        PSMTXConcat(m, out, out);
    }
    if (trans != NULL) {
        math_mtx_translate(m, trans);
        PSMTXConcat(m, out, out);
    }
}

/* m = translate(t) * m. */
void math_mtx_translate_apply(Mtx m, Vec* t)
{
    PSMTXTransApply(m, m, t->x, t->y, t->z);
}

/* m = translate(t). */
void math_mtx_translate(Mtx m, Vec* t)
{
    PSMTXTrans(m, t->x, t->y, t->z);
}

/* m = Rz(rot.z) * Ry(rot.y) * Rx(rot.x), no translation. */
void math_mtx_euler(Mtx m, Vec* rot)
{
    f32 sx = sinf(rot->x);
    f32 cx = cosf(rot->x);
    f32 sy = sinf(rot->y);
    f32 cy = cosf(rot->y);
    f32 sz = sinf(rot->z);
    f32 cz = cosf(rot->z);

    m[0][0] = cy * cz;
    m[1][0] = cy * sz;
    m[2][0] = -sy;
    m[0][1] = cz * (sx * sy) - cx * sz;
    m[1][1] = sz * (sx * sy) + cx * cz;
    m[2][1] = sx * cy;
    m[0][2] = cz * (cx * sy) + sx * sz;
    m[1][2] = sz * (cx * sy) - sx * cz;
    m[2][2] = cx * cy;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
}

/* m = scale(s) * m. */
void math_mtx_scale_apply(Mtx m, Vec* s)
{
    PSMTXScaleApply(m, m, s->x, s->y, s->z);
}

/* m = scale(s). */
void math_mtx_scale(Mtx m, Vec* s)
{
    PSMTXScale(m, s->x, s->y, s->z);
}

/* Rotation matrix that looks along dir. */
void math_mtx_look_dir(Vec* dir, Mtx out)
{
    Vec angles;

    math_dir_to_euler(dir, &angles);
    math_mtx_euler(out, &angles);
}

/* Pitch and yaw (z 0) of a direction. */
void math_dir_to_euler(Vec* dir, Vec* out)
{
    f32 hyp = sqrtf(dir->x * dir->x + dir->z * dir->z);

    out->x = -math_atan2(dir->y, hyp);
    out->y = 1.5707964f - math_atan2(dir->z, dir->x);
    out->z = 0.0f;
}

/* atan2f(y, x) with x == 0 answered as +-pi/2. */
f32 math_atan2(f32 y, f32 x)
{
    if (x == 0.0f) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return atan2f(y, x);
}

/*
 * Not referenced by the retail binary (the linker dropped it). Recreates the literals pi,
 * 32768.0 and the double 0.0 that end the unit's .rodata after the last function.
 */
s32 math_dead_angle(f32 a)
{
    f64 zero = 0.0;
    f32 val = a / 3.1415927f;

    val = val * 32768.0f;
    if (val < zero) {
        return 0;
    }
    return (s32) val;
}
