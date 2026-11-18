/*
 * Moves and draws a pool of flat rings (FxRing, 0x58 bytes each). Each ring
 * grows (inner/outer radius by their rates), moves and turns (pos/rot by their
 * rates), then is drawn as 4 * segs textured quads, each a ring segment on
 * the XZ plane between the inner and outer radius. The texture runs once
 * round the ring in steps of du. It fades out over its last 8 frames unless
 * flag 0x40 is set; flag 0x01 turns the prim's screen-copy flag (0x40000) on.
 */
static s32 fx_rings_step(FxRing* ring, GfxOT* ot, s32 count)
{
    FxQuadT quad;
    Mtx model_view;
    Mtx view;
    Mtx model_mtx;
    Vec corner[4];
    f32 depth[4];
    s32 n;
    s32 segs;
    s32 i;
    s32 j;
    s32 tick;
    f32 pix;
    f32 piy;
    f32 ix;
    f32 ox;
    f32 iy;
    f32 oy;
    f32 pox;
    f32 poy;
    f32 angle;
    f32 rate;
    f32 u1;
    f32 u0;
    f32 trig;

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
        n = 9;
        ring->inner = ring->inner + ring->d_inner;
        ring->outer = ring->outer + ring->d_outer;
        ring->pos.x = ring->pos.x + ring->dpos.x;
        ring->pos.y = ring->pos.y + ring->dpos.y;
        ring->pos.z = ring->pos.z + ring->dpos.z;
        ring->rot.x = ring->rot.x + ring->drot.x;
        ring->rot.y = ring->rot.y + ring->drot.y;
        ring->rot.z = ring->rot.z + ring->drot.z;
        if (ring->segs <= 9) {
            n = ring->segs;
        }
        rate = 90.0f / n;
        math_mtx_euler(model_mtx, &ring->rot);
        math_mtx_translate_apply(model_mtx, &ring->pos);
        PSMTXConcat(view, model_mtx, model_view);
        quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.q.hdr.count_m1 = 3;
        quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.q.hdr.tex_layers = 0;
        quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.q.hdr.next = NULL;
        prim_set_blend_mode(&quad.q.hdr, 1);
        prim_set_mtx(&quad.q.hdr, 1);
        if (ring->flags & 1) {
            quad.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        quad.q.v[0].color = quad.q.v[1].color = ring->color_a;
        quad.q.v[2].color = quad.q.v[3].color = ring->color_b;
        if (ring->life < 8 && !(ring->flags & 0x40)) {
            quad.q.v[0].color.a = quad.q.v[1].color.a = (ring->color_a.a >> 3) * ring->life;
            quad.q.v[2].color.a = quad.q.v[3].color.a = (ring->color_b.a >> 3) * ring->life;
        }
        prim_set_tex(&quad.q.hdr, ring->tex, 0, 1, 0, 1, 1);
        pix = ring->inner * (f32)cos(0.0);
        piy = ring->outer * (f32)cos(0.0);
        pox = ring->inner * (f32)sin(0.0);
        poy = ring->outer * (f32)sin(0.0);
        segs = n * 4 + 1;
        for (j = 1; j < segs; j++) {
            ix = pix;
            ox = pox;
            iy = piy;
            oy = poy;
            u0 = (j - 1) * ring->du;
            u1 = u0 + ring->du;
            angle = 3.1415927f * (rate * j) / 180.0f;
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.u = u0;
                quad.q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.u = u1;
                quad.q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 1.0f };

                uv.u = u1;
                quad.q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 1.0f };

                uv.u = u0;
                quad.q.v[3].uv = uv;
            }
            trig = cos(angle);
            pix = ring->inner * trig;
            trig = cos(angle);
            piy = ring->outer * trig;
            trig = sin(angle);
            pox = ring->inner * trig;
            trig = sin(angle);
            poy = ring->outer * trig;
            corner[0].x = ix;
            corner[0].y = 0.0f;
            corner[0].z = ox;
            corner[1].x = pix;
            corner[1].y = 0.0f;
            corner[1].z = pox;
            corner[2].x = piy;
            corner[2].y = 0.0f;
            corner[2].z = poy;
            corner[3].x = iy;
            corner[3].y = 0.0f;
            corner[3].z = oy;
            if (math_prim_to_view(corner, model_view, &quad.q.hdr, depth) != 0) {
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
