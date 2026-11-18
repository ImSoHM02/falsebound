/*
 * Moves and draws a pool of ground cracks (FxBgdCrack, 0x20 bytes; z008): `size` grows by `dsize` every frame; for
 * each segment of the point path a camera-facing diamond is projected at both ends, and three textured quads (texture
 * id 0xB) run from the middle of the first diamond to the middle of the second, to its left, right and top corners
 * (colour_a at the middles, colour_b at the corners). The last segment ends in a point. The colours fade in over the
 * first 8 frames and out over the last 8 unless flag 0x40 is set; flag 0x80 sorts at priority 1. As in the b159
 * bridges, the original tests `(flags | 1) != 0` for the screen-copy flag, so it is always set.
 */
static inline void fx_bgd_prim_hdr(GfxPrim* p, u32 flags, u32 tag, u64 prog)
{
    p->flags = flags;
    p->tag = tag;
    p->count_m1 = 3;
    p->tex_layers = 0;
    p->vtx_prog = prog;
    p->next = NULL;
}

static s32 fx_bgd_cracks_step(FxBgdCrack* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 0.5f, 0.0f };
    static const GfxUV uv2 = { 0.5f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuadPos end_q[2];
    FxQuadT q;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    Vec ends[2];
    Vec pt;
    f32 depth[4];
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    s32 k;
    s32 n;
    GameTexBuf* tex;
    f32 half;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0xB);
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
        e->size = e->size + e->dsize;
        age = e->life_max - e->life;
        fx_bgd_prim_hdr(&q.q.hdr, GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS, GFX_PRIM_SIZE_COLOR_UV_POS_X4, GFX_VTX_PROG_COLOR_UV_POS_X4);
        fx_bgd_prim_hdr(&end_q[0].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        fx_bgd_prim_hdr(&end_q[1].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        prim_set_mtx(&q.q.hdr, 1);
        prim_set_mtx(&end_q[0].hdr, 1);
        prim_set_mtx(&end_q[1].hdr, 1);
        if ((e->flags | 1) != 0) {
            q.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            end_q[0].hdr.flags |= GFX_PRIM_Z_ALWAYS;
            end_q[1].hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_tex(&q.q.hdr, tex, 0, 0, 0, 1, 1);
        q.q.v[0].uv = uv0;
        q.q.v[1].uv = uv1;
        q.q.v[2].uv = uv2;
        q.q.v[3].uv = uv3;
        half = e->size;
        corner[0].x = -half;
        corner[2].x = half;
        corner[1].x = corner[3].x = 0.0f;
        corner[1].y = half;
        corner[3].y = -half;
        corner[0].y = corner[2].y = 0.0f;
        corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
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
            PSMTXConcat(view, m, model_view);
            math_prim_to_view(corner, model_view, &end_q[0].hdr, depth);
            ends[0].x = end_q[0].pos[1].x;
            ends[0].y = end_q[0].pos[0].y;
            ends[0].z = end_q[0].pos[0].z;
            pt.x = e->xs[k + 1];
            pt.z = e->zs[k + 1];
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &pt);
            PSMTXConcat(view, m, model_view);
            math_prim_to_view(corner, model_view, &end_q[1].hdr, depth);
            ends[1].x = end_q[1].pos[1].x;
            ends[1].y = end_q[1].pos[0].y;
            ends[1].z = end_q[1].pos[0].z;
            q.q.v[1].pos = ends[0];
            q.q.v[2].pos = ends[1];
            for (j = 0; j < 3; j++) {
                switch (j) {
                case 0:
                    q.q.v[3].pos.x = end_q[1].pos[0].x;
                    q.q.v[3].pos.y = ends[1].y;
                    q.q.v[3].pos.z = ends[1].z;
                    q.q.v[0].pos.x = end_q[0].pos[0].x;
                    q.q.v[0].pos.y = ends[0].y;
                    q.q.v[0].pos.z = ends[0].z;
                    break;
                case 1:
                    q.q.v[3].pos.x = end_q[1].pos[2].x;
                    q.q.v[3].pos.y = ends[1].y;
                    q.q.v[3].pos.z = ends[1].z;
                    q.q.v[0].pos.x = end_q[0].pos[2].x;
                    q.q.v[0].pos.y = ends[0].y;
                    q.q.v[0].pos.z = ends[0].z;
                    break;
                case 2:
                    q.q.v[3].pos.x = ends[1].x;
                    q.q.v[3].pos.y = end_q[1].pos[1].y;
                    q.q.v[3].pos.z = ends[1].z;
                    q.q.v[0].pos.x = ends[0].x;
                    q.q.v[0].pos.y = end_q[0].pos[1].y;
                    q.q.v[0].pos.z = ends[0].z;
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
