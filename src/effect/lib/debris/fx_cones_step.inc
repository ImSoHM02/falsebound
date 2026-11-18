/*
 * Moves and draws a pool of swelling ellipses (FxCone, 0x34 bytes): a camera-facing quad of half-width ry and
 * half-height rx round the entry's position, and, while the position's height is below rx, a flat quad on the
 * ground of half-size half = sqrt(ry^2 - ry^2 * y^2 / rx^2) (the ellipse's cut at that height) at the position's
 * ground point. The position drifts along `vel` by a half cosine easing over the first `dur` frames, the radius
 * grows by `dr` per frame; flags 0x01 and 0x02 make rx and ry pulse (amplitude `amp`, rate `freq`), 0x04 turns
 * the camera-facing quad's screen-copy flag on, 0x40 keeps the alpha constant (otherwise it ramps down over the
 * last 16 frames).
 */
static s32 fx_cones_step(FxCone* e, GfxOT* ot, s32 count)
{
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    f32 depth[4];
    s32 i;
    GameTexBuf* tex;
    s32 tick;
    s32 age;
    f32 ease;
    f32 half;
    f32 ry;
    f32 rx;
    f32 wobble;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x13);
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
        age = e->life_max - e->life;
        if (age < e->dur) {
            ease = (f32)cos(3.1415927f * ((180.0f / (f32)e->dur) * (f32)age) / 180.0f);
            ease = 0.5f * (1.0f + ease);
            e->pos.x = e->pos.x + e->vel.x * ease;
            e->pos.y = e->pos.y + e->vel.y * ease;
            e->pos.z = e->pos.z + e->vel.z * ease;
            e->r = e->r + e->dr;
        }
        rx = e->r;
        ry = rx;
        wobble = e->r * e->amp * (f32)cos(3.1415927f * ((f32)age * e->freq) / 180.0f);
        if (e->flags & 2) {
            ry += wobble;
        }
        if (e->flags & 1) {
            rx += wobble;
        }
        if (e->pos.y < rx) {
            half = fx_sqrtf(ry * ry - (ry * ry * (e->pos.y * e->pos.y)) / (rx * rx));
            corners[0].x = corners[0].y = corners[0].z = 0.0f;
            corners[1] = e->pos;
            corners[1].y = 0.01f;
            math_mtx_euler(model_view, &corners[0]);
            math_mtx_translate_apply(model_view, &corners[1]);
            PSMTXConcat(view, model_view, model_view);
            quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
            quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
            quad.hdr.count_m1 = 3;
            quad.hdr.tex_layers = 0;
            quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
            quad.hdr.next = NULL;
            prim_set_tex(&quad.hdr, tex, 0, 0, 0, 1, 1);
            {
                static const GfxUV uv0 = { 0.0f, 0.0f };
                static const GfxUV uv1 = { 1.0f, 0.0f };
                static const GfxUV uv2 = { 1.0f, 1.0f };
                static const GfxUV uv3 = { 0.0f, 1.0f };

                quad.v[0].uv = uv0;
                quad.v[1].uv = uv1;
                quad.v[2].uv = uv2;
                quad.v[3].uv = uv3;
            }
            prim_set_blend_mode(&quad.hdr, 1);
            prim_set_mtx(&quad.hdr, 1);
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            quad.color = e->color;
            if (!(e->flags & 0x40) && e->life < 0x10) {
                quad.color.a = (e->color.a >> 4) * e->life;
            }
            corners[0].x = corners[3].x = -half;
            corners[1].x = corners[2].x = half;
            corners[0].z = corners[1].z = half;
            corners[2].z = corners[3].z = -half;
            corners[0].y = corners[1].y = corners[2].y = corners[3].y = 0.0f;
            if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &e->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        prim_set_tex(&quad.hdr, tex, 0, 0, 0, 1, 1);
        {
            static const GfxUV uv0 = { 0.0f, 0.0f };
            static const GfxUV uv1 = { 1.0f, 0.0f };
            static const GfxUV uv2 = { 1.0f, 1.0f };
            static const GfxUV uv3 = { 0.0f, 1.0f };

            quad.v[0].uv = uv0;
            quad.v[1].uv = uv1;
            quad.v[2].uv = uv2;
            quad.v[3].uv = uv3;
        }
        prim_set_blend_mode(&quad.hdr, 1);
        prim_set_mtx(&quad.hdr, 1);
        if (e->flags & 4) {
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        quad.color = e->color;
        if (!(e->flags & 0x40) && e->life < 0x10) {
            quad.color.a = (e->color.a >> 4) * e->life;
        }
        corners[0].x = corners[3].x = -ry;
        corners[1].x = corners[2].x = ry;
        corners[0].y = corners[1].y = rx;
        corners[2].y = corners[3].y = -rx;
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}
