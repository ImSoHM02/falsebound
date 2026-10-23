/*
 * Builds the four quads (16 vertices, a thin band and a wide band on each side) of a
 * line drawn between two view-space points `a` and `b`. The points are projected
 * to the screen (633 / -z scale, 640 x 480 window) only to find the direction of the
 * line; the band offsets (width w0 at a, w1 at b; k times wider for the outer band)
 * are applied in view space along the perpendicular, using the sine table
 * (fn_800A99F4, 0x8000 per half turn). depth[0] is raised to depth[1] when
 * depth[1] is larger. Returns depth[0].
 */
static f32 fx_line_quads(Vec* out, Vec* a, Vec* b, f32* depth, f32 w0, f32 w1, f32 k)
{
    Vec d;
    Vec pa;
    Vec pb;
    f32 ka;
    f32 kb;
    f32 wk0;
    f32 ang;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    s32 idx;
    f32 c;
    f32 s;
    f32 dx0;
    f32 dy0;
    f32 dx1;
    f32 wk1;
    f32 dy1;
    f32 dx2;
    f32 dy2;
    f32 dx3;
    f32 dy3;

    ka = 633.0f / -a->z;
    kb = 633.0f / -b->z;
    t0 = (a->x * ka) / 640.0f;
    t1 = (a->y * ka) / 480.0f;
    t2 = (b->x * kb) / 640.0f;
    t3 = (b->y * kb) / 480.0f;
    pa.z = a->z;
    pb.z = b->z;
    pa.x = t0;
    pa.y = t1;
    pb.x = t2;
    pb.y = t3;
    wk0 = w0 * k;
    wk1 = w1 * k;
    PSVECSubtract(&pa, &pb, &d);
    ang = fx_atan2(d.x, d.y);
    idx = (s32)(32768.0f * ang / 3.1415927f) + 0x4000;
    c = fn_800A99F4(idx);
    s = fn_800A99F4(idx + 0x4000);
    dx0 = c * w0;
    dy0 = s * w0;
    dx1 = c * w1;
    dy1 = s * w1;
    dx2 = c * wk0;
    dy2 = s * wk0;
    dx3 = c * wk1;
    dy3 = s * wk1;
    out[0] = *a;
    out[0].x = a->x + dx0;
    out[0].y = a->y + dy0;
    out[1] = *a;
    out[2] = *b;
    out[3] = *b;
    out[3].x = b->x + dx1;
    out[3].y = b->y + dy1;
    out[4] = *a;
    out[4].x = a->x - dx0;
    out[4].y = a->y - dy0;
    out[5] = *a;
    out[6] = *b;
    out[7] = *b;
    out[7].x = b->x - dx1;
    out[7].y = b->y - dy1;
    out[8] = *a;
    out[8].x = a->x + dx2;
    out[8].y = a->y + dy2;
    out[9] = out[0];
    out[10] = out[3];
    out[11] = *b;
    out[11].x = b->x + dx3;
    out[11].y = b->y + dy3;
    out[12] = *a;
    out[12].x = a->x - dx2;
    out[12].y = a->y - dy2;
    out[13] = out[4];
    out[14] = out[7];
    out[15] = *b;
    out[15].x = b->x - dx3;
    out[15].y = b->y - dy3;
    if (depth[1] > depth[0]) {
        depth[0] = depth[1];
    }
    return depth[0];
}
