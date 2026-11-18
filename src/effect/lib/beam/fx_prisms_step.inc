/*
 * Moves and draws a pool of light prisms (FxPrism, 0x2C bytes): a four-sided beam from `start` to `end`, a cross
 * of half-width `half` that is turned to the direction of the beam, drawn as four quads that each run from the
 * axis to one corner (the quad's alpha fades over the last 4 frames unless flag 0x40 is set; flag 0x02 sorts it by
 * the entry's own priority `prio`).
 */
typedef struct FxVec5 {
    Vec v[5];
} FxVec5;

typedef struct FxPrismPts {
    FxVec5 lo;
    FxVec5 hi;
} FxPrismPts;

static s32 fx_prisms_step(FxPrism* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 1.0f };
    static const GfxUV uv1 = { 2.0f, 1.0f };
    static const GfxUV uv2 = { 2.0f, 0.0f };
    static const GfxUV uv3 = { 0.0f, 0.0f };
    Vec* side_pt;
    s32 k;
    Vec* cur_pt;
    FxPrismPts pts;
    FxQuad78 q;
    Mtx turn_mtx;
    Mtx view;
    Vec corner[4];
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
        span.x = e->end.x - e->start.x;
        span.y = e->end.y - e->start.y;
        span.z = e->end.z - e->start.z;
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
            cur_pt->x += e->start.x;
            cur_pt->y = cur_pt->y + e->start.y;
            cur_pt->z = cur_pt->z + e->start.z;
            cur_pt++;
        }
        corner[0] = pts.lo.v[4];
        corner[1] = pts.hi.v[4];
        for (k = 0; k < 4; k++) {
            corner[2] = side_pt[5];
            corner[3] = side_pt[0];
            math_prim_to_view(corner, view, &q.hdr, depth);
            if (e->flags & 2) {
                gfx_submit(&q.hdr, ot, e->prio);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            side_pt++;
        }
    }
    return 1;
}
