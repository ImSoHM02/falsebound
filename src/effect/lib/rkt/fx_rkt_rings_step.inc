/*
 * Moves and draws a pool of rings that face the camera (FxRktRing, 0x3C bytes): 4 * segs (clamped to 9) segments
 * between the radii `inner` and `outer` (which grow by d_inner, d_outer per frame), each drawn as two quads that meet
 * at the middle circle (texture v 0 at the inner rim, 0.5 in the middle, 1 at the outer rim). With flag 0x02 the
 * ring rides on attachment point `joint` of `target`. The colours fade out over the last 8 frames unless flag 0x40 is
 * set; flag 0x80 sorts the quads at priority 1 instead of by depth.
 */
static s32 fx_rkt_rings_step(FxRktRing* ring, GfxOT* ot, s32 count)
{
    FxQuadT q;
    Mtx mv;
    Mtx view;
    Mtx rot;
    Vec corner[4];
    f32 depth[4];
    s32 i;
    s32 j;
    s32 n;
    s32 tick;
    f32 pix;
    f32 piy;
    f32 pox;
    f32 poy;
    f32 ix;
    f32 ox;
    f32 iy;
    f32 oy;
    f32 ang;
    f32 rate;
    f32 u0;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            ring++;
        }
        if (ring->life == 0) {
            tick = 0;
        } else if (ring->delay != 0) {
            ring->delay--;
            tick = 0;
        } else {
            ring->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        ring->inner = ring->inner + ring->d_inner;
        ring->outer = ring->outer + ring->d_outer;
        if (ring->flags & 2) {
            battle_model_attach_pos(ring->target, ring->joint, &ring->pos);
        }
        n = ring->segs;
        n = n > 9 ? 9 : n;
        rate = 90.0f / n;
        cam_get_billboard_mtx(rot);
        math_mtx_translate_apply(rot, &ring->pos);
        PSMTXConcat(view, rot, mv);
        q.q.hdr.flags = 0x886;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = 0x78;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_mtx(&q.q.hdr, 1);
        if (ring->flags & 1) {
            q.q.hdr.flags |= 0x40000;
        }
        q.q.v[1].color = ring->color_a;
        q.q.v[0].color = ring->color_a;
        q.q.v[3].color = ring->color_b;
        q.q.v[2].color = ring->color_b;
        if (ring->life < 8 && !(ring->flags & 0x40)) {
            q.q.v[0].color.a = q.q.v[1].color.a = (ring->color_a.a >> 3) * ring->life;
            q.q.v[2].color.a = q.q.v[3].color.a = (ring->color_b.a >> 3) * ring->life;
        }
        prim_set_tex(&q.q.hdr, ring->tex, 0, 1, 0, 1, 1);
        pix = ring->inner * (f32)cos(0.0);
        piy = ring->outer * (f32)cos(0.0);
        pox = ring->inner * (f32)sin(0.0);
        poy = ring->outer * (f32)sin(0.0);
        for (j = 1; j < n * 4 + 1; j++) {
            ix = pix;
            ox = pox;
            iy = piy;
            oy = poy;
            ang = 3.1415927f * (rate * j) / 180.0f;
            pix = ring->inner * (f32)cos(ang);
            piy = ring->outer * (f32)cos(ang);
            pox = ring->inner * (f32)sin(ang);
            poy = ring->outer * (f32)sin(ang);
            u0 = (j - 1) * ring->du;
            {
                {
                    GfxUV uv = { 0.0f, 0.0f };

                    uv.u = u0;
                    q.q.v[0].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.0f };

                    uv.u = u0 + ring->du;
                    q.q.v[1].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u0 + ring->du;
                    q.q.v[2].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u0;
                    q.q.v[3].uv = uv;
                }
                corner[0].x = ix;
                corner[0].z = 0.0f;
                corner[0].y = ox;
                corner[1].x = pix;
                corner[1].z = 0.0f;
                corner[1].y = pox;
                corner[2].x = piy + 0.5f * (pix - piy);
                corner[2].z = 0.0f;
                corner[2].y = poy + 0.5f * (pox - poy);
                corner[3].x = iy + 0.5f * (ix - iy);
                corner[3].z = 0.0f;
                corner[3].y = oy + 0.5f * (ox - oy);
                if (math_prim_to_view(corner, mv, &q.q.hdr, depth) != 0) {
                    if (ring->flags & 0x80) {
                        gfx_submit(&q.q.hdr, ot, 1);
                    } else {
                        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                    }
                }
            }
            {
                {
                    GfxUV uv = { 0.0f, 1.0f };

                    uv.u = u0;
                    q.q.v[0].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 1.0f };

                    uv.u = u0 + ring->du;
                    q.q.v[1].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u0 + ring->du;
                    q.q.v[2].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u0;
                    q.q.v[3].uv = uv;
                }
                corner[1].x = piy;
                corner[1].z = 0.0f;
                corner[1].y = poy;
                corner[0].x = iy;
                corner[0].z = 0.0f;
                corner[0].y = oy;
                if (math_prim_to_view(corner, mv, &q.q.hdr, depth) != 0) {
                    if (ring->flags & 0x80) {
                        gfx_submit(&q.q.hdr, ot, 1);
                    } else {
                        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                    }
                }
            }
        }
    }
    return 1;
}
