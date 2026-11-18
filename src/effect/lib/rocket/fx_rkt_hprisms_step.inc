/*
 * Moves and draws a pool of homing prisms (FxRktPrism, 0x24 bytes): every frame the head moves 1 / life of the way
 * from its last place to attachment point `joint` of `target` (so it arrives when the life runs out). The prism runs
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
    Vec* side_pt;
    s32 k;
    Vec* cur_pt;
    FxRktPrismPts pts;
    FxQuad78 q;
    Mtx turn_mtx;
    Mtx view;
    Vec corner[4];
    Vec head;
    Vec start;
    Vec span;
    f32 depth[4];
    Vec rot;
    s32 i;
    GameTexBuf* tex;
    s32 j;
    s32 tick;
    f32 half_w;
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
        battle_model_attach_pos(e->target, e->joint, &corner[0]);
        head.x += (corner[0].x - start.x) / (f32)e->life;
        head.y += (corner[0].y - start.y) / (f32)e->life;
        head.z += (corner[0].z - start.z) / (f32)e->life;
        e->head = head;
        if (e->flags & 2) {
            start.x -= 2.0f * ((corner[0].x - start.x) / (f32)e->life);
            start.y -= 2.0f * ((corner[0].y - start.y) / (f32)e->life);
            start.z -= 2.0f * ((corner[0].z - start.z) / (f32)e->life);
        }
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_blend_mode(&q.hdr, 1);
        if ((e->flags | 1) != 0) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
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
        span.x = head.x - start.x;
        span.y = head.y - start.y;
        span.z = head.z - start.z;
        half_w = e->half;
        pts.lo.v[0].x = -half_w;
        pts.lo.v[0].y = 0.0f;
        pts.lo.v[0].z = 0.0f;
        pts.lo.v[1].x = 0.0f;
        pts.lo.v[1].y = 0.0f;
        pts.lo.v[1].z = -half_w;
        pts.lo.v[2].x = half_w;
        pts.lo.v[2].y = 0.0f;
        pts.lo.v[2].z = 0.0f;
        pts.lo.v[3].x = 0.0f;
        pts.lo.v[3].y = 0.0f;
        pts.lo.v[3].z = half_w;
        pts.lo.v[4].x = 0.0f;
        pts.lo.v[4].y = 0.0f;
        pts.lo.v[4].z = 0.0f;
        pts.hi = pts.lo;
        len = PSVECMag(&span);
        pts.hi.v[4].y = len;
        pts.hi.v[3].y = len;
        pts.hi.v[2].y = len;
        pts.hi.v[1].y = len;
        pts.hi.v[0].y = len;
        lxz = fx_sqrtf(span.x * span.x + span.z * span.z);
        rot.x = fx_atan2(lxz, span.y);
        rot.y = fx_atan2(span.x, span.z);
        rot.z = 0.0f;
        math_mtx_euler(turn_mtx, &rot);
        side_pt = (Vec*)&pts;
        cur_pt = side_pt;
        for (j = 0; j < 10; j++) {
            PSMTXMultVec(turn_mtx, cur_pt, cur_pt);
            cur_pt->x += start.x;
            cur_pt->y = cur_pt->y + start.y;
            cur_pt->z = cur_pt->z + start.z;
            cur_pt++;
        }
        corner[0] = pts.lo.v[4];
        corner[1] = pts.hi.v[4];
        for (k = 0; k < 4; k++) {
            corner[2] = side_pt[5];
            corner[3] = side_pt[0];
            math_prim_to_view(corner, view, &q.hdr, depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            side_pt++;
        }
    }
    return 1;
}
