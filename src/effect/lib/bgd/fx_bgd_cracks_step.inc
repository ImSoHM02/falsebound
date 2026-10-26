/*
 * Moves and draws a pool of ground cracks (FxBgdCrack, 0x20 bytes; z008): `size` grows by `dsize` every frame; for
 * each segment of the point path a camera-facing diamond is projected at both ends, and three textured quads (texture
 * id 0xB) run from the middle of the first diamond to the middle of the second, to its left, right and top corners
 * (colour_a at the middles, colour_b at the corners). The last segment ends in a point. The colours fade in over the
 * first 8 frames and out over the last 8 unless flag 0x40 is set; flag 0x80 sorts at priority 1. As in the b159
 * bridges, the original tests `(flags | 1) != 0` for the screen-copy flag, so it is always set.
 */
static s32 fx_bgd_cracks_step(FxBgdCrack* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 0.5f, 0.0f };
    static const GfxUV uv2 = { 0.5f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuadPos qp[2];
    FxQuadT q;
    Mtx mm;
    Mtx view;
    Mtx m;
    Vec c[4];
    Vec pb;
    Vec pa;
    Vec pt;
    f32 depth[4];
    GameTexBuf* tex;
    FxQuadPos* pb2;
    s32 i;
    s32 k;
    s32 j;
    s32 n;
    s32 tick;
    s32 age;
    f32 s;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0xB);
    for (i = 0; i < count; i++) {
        pb2 = qp + 1;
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
        e->size = e->size + e->dsize;
        q.q.hdr.flags = 0x886;
        age = e->life_max - e->life;
        q.q.hdr.tag = 0x78;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        qp[0].hdr.flags = 6;
        qp[0].hdr.tag = 0x48;
        qp[0].hdr.count_m1 = 3;
        qp[0].hdr.tex_layers = 0;
        qp[0].hdr.vtx_prog = 0x9999Bull;
        qp[0].hdr.next = NULL;
        pb2->hdr.flags = 6;
        pb2->hdr.tag = 0x48;
        pb2->hdr.count_m1 = 3;
        pb2->hdr.tex_layers = 0;
        qp[1].hdr.vtx_prog = 0x9999Bull;
        qp[1].hdr.next = NULL;
        prim_set_mtx(&q.q.hdr, 1);
        prim_set_mtx(&qp[0].hdr, 1);
        prim_set_mtx(&pb2->hdr, 1);
        if ((e->flags | 1) != 0) {
            q.q.hdr.flags |= 0x40000;
            qp[0].hdr.flags |= 0x40000;
            pb2->hdr.flags |= 0x40000;
        }
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_tex(&q.q.hdr, tex, 0, 0, 0, 1, 1);
        q.q.v[0].uv = uv0;
        q.q.v[1].uv = uv1;
        q.q.v[2].uv = uv2;
        q.q.v[3].uv = uv3;
        s = e->size;
        c[0].x = -s;
        c[0].y = 0.0f;
        c[0].z = 0.0f;
        c[1].x = 0.0f;
        c[1].y = s;
        c[1].z = 0.0f;
        c[2].x = s;
        c[2].y = 0.0f;
        c[2].z = 0.0f;
        c[3].x = 0.0f;
        c[3].y = -s;
        c[3].z = 0.0f;
        n = e->npts - 1;
        if ((e->flags & 2) && age < n) {
            n = age;
        }
        for (k = 0; k < n; k++) {
            pt.x = e->xs[k];
            pt.z = e->zs[k];
            pt.y = 0.1f;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &pt);
            PSMTXConcat(view, m, mm);
            math_prim_to_view(c, mm, &qp[0].hdr, depth);
            pt.x = e->xs[k + 1];
            pt.z = e->zs[k + 1];
            pa.x = qp[0].pos[1].x;
            pa.y = qp[0].pos[0].y;
            pa.z = qp[0].pos[0].z;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &pt);
            PSMTXConcat(view, m, mm);
            math_prim_to_view(c, mm, &pb2->hdr, depth);
            pb.x = qp[1].pos[1].x;
            pb.y = qp[1].pos[0].y;
            pb.z = qp[1].pos[0].z;
            q.q.v[1].pos = pa;
            q.q.v[2].pos = pb;
            for (j = 0; j < 3; j++) {
                switch (j) {
                case 0:
                    q.q.v[3].pos.x = qp[1].pos[0].x;
                    q.q.v[3].pos.y = pb.y;
                    q.q.v[3].pos.z = pb.z;
                    q.q.v[0].pos.x = qp[0].pos[0].x;
                    q.q.v[0].pos.y = pa.y;
                    q.q.v[0].pos.z = pa.z;
                    break;
                case 1:
                    q.q.v[3].pos.x = qp[1].pos[2].x;
                    q.q.v[3].pos.y = pb.y;
                    q.q.v[3].pos.z = pb.z;
                    q.q.v[0].pos.x = qp[0].pos[2].x;
                    q.q.v[0].pos.y = pa.y;
                    q.q.v[0].pos.z = pa.z;
                    break;
                case 2:
                    q.q.v[3].pos.x = pb.x;
                    q.q.v[3].pos.y = qp[1].pos[1].y;
                    q.q.v[3].pos.z = pb.z;
                    q.q.v[0].pos.x = pa.x;
                    q.q.v[0].pos.y = qp[0].pos[1].y;
                    q.q.v[0].pos.z = pa.z;
                    break;
                }
                q.q.v[1].color = q.q.v[2].color = e->color_a;
                q.q.v[0].color = q.q.v[3].color = e->color_b;
                if (e->life < 8 && !(e->flags & 0x40)) {
                    q.q.v[1].color.a = q.q.v[2].color.a = (e->color_a.a >> 3) * e->life;
                    q.q.v[0].color.a = q.q.v[3].color.a = (e->color_b.a >> 3) * e->life;
                }
                if (age < 8 && !(e->flags & 0x40)) {
                    q.q.v[1].color.a = q.q.v[2].color.a = (e->color_a.a >> 3) * age;
                    q.q.v[0].color.a = q.q.v[3].color.a = (e->color_b.a >> 3) * age;
                }
                if (k == n - 1) {
                    q.q.v[3].pos = q.q.v[2].pos;
                }
                if (e->flags & 0x80) {
                    gfx_submit(&q.q.hdr, ot, 1);
                } else {
                    gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
        }
    }
    return 1;
}
