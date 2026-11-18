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
    Mtx model_view;
    Mtx view;
    Mtx rot;
    Vec corner[4];
    f32 depth[4];
    s32 i;
    s32 j;
    s32 n;
    s32 tick;
    f32 in_x;
    f32 out_x;
    f32 in_y;
    f32 out_y;
    f32 prev_in_x;
    f32 prev_in_y;
    f32 prev_out_x;
    f32 prev_out_y;
    f32 ang;
    f32 rate;
    f32 u_left;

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
        PSMTXConcat(view, rot, model_view);
        q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.q.hdr.next = NULL;
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_mtx(&q.q.hdr, 1);
        if (ring->flags & 1) {
            q.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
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
        in_x = ring->inner * (f32)cos(0.0);
        out_x = ring->outer * (f32)cos(0.0);
        in_y = ring->inner * (f32)sin(0.0);
        out_y = ring->outer * (f32)sin(0.0);
        for (j = 1; j < n * 4 + 1; j++) {
            prev_in_x = in_x;
            prev_in_y = in_y;
            prev_out_x = out_x;
            prev_out_y = out_y;
            ang = 3.1415927f * (rate * j) / 180.0f;
            in_x = ring->inner * (f32)cos(ang);
            out_x = ring->outer * (f32)cos(ang);
            in_y = ring->inner * (f32)sin(ang);
            out_y = ring->outer * (f32)sin(ang);
            u_left = (j - 1) * ring->du;
            {
                {
                    GfxUV uv = { 0.0f, 0.0f };

                    uv.u = u_left;
                    q.q.v[0].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.0f };

                    uv.u = u_left + ring->du;
                    q.q.v[1].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u_left + ring->du;
                    q.q.v[2].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u_left;
                    q.q.v[3].uv = uv;
                }
                corner[0].x = prev_in_x;
                corner[0].z = 0.0f;
                corner[0].y = prev_in_y;
                corner[1].x = in_x;
                corner[1].z = 0.0f;
                corner[1].y = in_y;
                corner[2].x = out_x + 0.5f * (in_x - out_x);
                corner[2].z = 0.0f;
                corner[2].y = out_y + 0.5f * (in_y - out_y);
                corner[3].x = prev_out_x + 0.5f * (prev_in_x - prev_out_x);
                corner[3].z = 0.0f;
                corner[3].y = prev_out_y + 0.5f * (prev_in_y - prev_out_y);
                if (math_prim_to_view(corner, model_view, &q.q.hdr, depth) != 0) {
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

                    uv.u = u_left;
                    q.q.v[0].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 1.0f };

                    uv.u = u_left + ring->du;
                    q.q.v[1].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u_left + ring->du;
                    q.q.v[2].uv = uv;
                }
                {
                    GfxUV uv = { 0.0f, 0.5f };

                    uv.u = u_left;
                    q.q.v[3].uv = uv;
                }
                corner[1].x = out_x;
                corner[1].z = 0.0f;
                corner[1].y = out_y;
                corner[0].x = prev_out_x;
                corner[0].z = 0.0f;
                corner[0].y = prev_out_y;
                if (math_prim_to_view(corner, model_view, &q.q.hdr, depth) != 0) {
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
