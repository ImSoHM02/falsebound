/*
 * Moves and draws a pool of homing prisms (FxRktPrism, 0x24 bytes): every frame the head moves 1 / life of the way
 * from its last place to attachment point `joint` of `target` (so it arrives when the life runs out); the prism runs
 * from the last place (with flag 0x02 from twice the step behind it) to the new head. Drawn like fx_prisms_step: a
 * cross of half-width `half` turned to the direction, four quads from the axis to the corners, faded over the last
 * 4 frames unless flag 0x40 is set.
 */
static s32 fx_rkt_hprisms_step(FxRktPrism* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 1.0f };
    static const GfxUV uv1 = { 2.0f, 1.0f };
    static const GfxUV uv2 = { 2.0f, 0.0f };
    static const GfxUV uv3 = { 0.0f, 0.0f };
    Vec* pp;
    s32 k;
    Vec* pq;
    FxRktPrismPts pts;
    FxQuad78 q;
    Mtx rm;
    Mtx view;
    Vec c[4];
    Vec head;
    Vec start;
    Vec d;
    f32 depth[4];
    Vec rot;
    s32 i;
    GameTexBuf* tex;
    s32 j;
    s32 tick;
    f32 w;
    f32 len;
    f32 lxz;

    tex = (GameTexBuf*)asset_get_image(4, 0, 2);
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
        head = e->head;
        start = e->head;
        battle_model_attach_pos(e->target, e->joint, &c[0]);
        head.x += (c[0].x - start.x) / (f32)e->life;
        head.y += (c[0].y - start.y) / (f32)e->life;
        head.z += (c[0].z - start.z) / (f32)e->life;
        e->head = head;
        if (e->flags & 2) {
            start.x -= 2.0f * ((c[0].x - start.x) / (f32)e->life);
            start.y -= 2.0f * ((c[0].y - start.y) / (f32)e->life);
            start.z -= 2.0f * ((c[0].z - start.z) / (f32)e->life);
        }
        q.hdr.flags = 0x886;
        q.hdr.tag = 0x78;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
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
        if (!(e->flags & 0x40) && e->life < 4) {
            q.v[0].color.a = q.v[1].color.a = (e->c1.a >> 2) * e->life;
            q.v[2].color.a = q.v[3].color.a = (e->c2.a >> 2) * e->life;
        }
        prim_set_tex(&q.hdr, tex, 0, 2, 2, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        d.x = head.x - start.x;
        d.y = head.y - start.y;
        d.z = head.z - start.z;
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
            pq->x += start.x;
            pq->y = pq->y + start.y;
            pq->z = pq->z + start.z;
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
