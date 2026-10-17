/*
 * Untextured variant of fx_prisms_step for z168 (FxHrpBar, 0x2C bytes): the same four-sided beam from `start` to `end`
 * drawn as four colour-only quads (tag 0x58), always sorted by depth and never faded (the float at +4 and flag 0x40 unused).
 */
static s32 fx_hrp_prisms_step(FxHrpBar* e, GfxOT* ot, s32 count)
{
    Vec* pp;
    s32 k;
    Vec* pq;
    FxHrpPrismPts pts;
    FxQuadCP q;
    Mtx rm;
    Mtx view;
    Vec c[4];
    Vec d;
    f32 depth[4];
    Vec rot;
    s32 i;
    s32 j;
    s32 tick;
    f32 w;
    f32 len;
    f32 lxz;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            e++;
        }
        if (e->life == 0) {
            tick = 0;
        } else if (e->delay != 0) {
            e->delay--;
            tick = 0;
        } else {
            e->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        q.hdr.flags = 0x86;
        q.hdr.tag = 0x58;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9B9B9B9Bull;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_blend_mode(&q.hdr, 1);
        if ((e->flags | 1) != 0) {
            q.hdr.flags |= 0x40000;
        }
        q.v[1].color = e->c1;
        q.v[0].color = e->c1;
        q.v[3].color = e->c2;
        q.v[2].color = e->c2;
        d.x = e->end.x - e->start.x;
        d.y = e->end.y - e->start.y;
        d.z = e->end.z - e->start.z;
        w = e->half;
        pts.lo.v[0].x = -w;
        pts.lo.v[0].y = 0.0f;
        pts.lo.v[0].z = 0.0f;
        pts.lo.v[1].x = 0.0f;
        pts.lo.v[1].y = 0.0f;
        pts.lo.v[1].z = -w;
        pts.lo.v[2].x = w;
        pts.lo.v[2].y = 0.0f;
        pts.lo.v[2].z = 0.0f;
        pts.lo.v[3].x = 0.0f;
        pts.lo.v[3].y = 0.0f;
        pts.lo.v[3].z = w;
        pts.lo.v[4].x = 0.0f;
        pts.lo.v[4].y = 0.0f;
        pts.lo.v[4].z = 0.0f;
        pts.hi = pts.lo;
        len = PSVECMag(&d);
        pts.hi.v[4].y = len;
        pts.hi.v[3].y = len;
        pts.hi.v[2].y = len;
        pts.hi.v[1].y = len;
        pts.hi.v[0].y = len;
        lxz = fx_sqrtf(d.x * d.x + d.z * d.z);
        rot.x = fx_atan2(lxz, d.y);
        rot.y = fx_atan2(d.x, d.z);
        rot.z = 0.0f;
        math_mtx_euler(rm, &rot);
        pp = (Vec*)&pts;
        pq = pp;
        for (j = 0; j < 10; j++) {
            PSMTXMultVec(rm, pq, pq);
            pq->x += e->start.x;
            pq->y = pq->y + e->start.y;
            pq->z = pq->z + e->start.z;
            pq++;
        }
        c[0] = pts.lo.v[4];
        c[1] = pts.hi.v[4];
        for (k = 0; k < 4; k++) {
            c[2] = pp[5];
            c[3] = pp[0];
            math_prim_to_view(c, view, &q.hdr, depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            pp++;
        }
    }
    return 1;
}
