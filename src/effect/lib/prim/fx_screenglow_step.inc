/*
 * Draws a pool of screen-space glows (FxScreenGlow, 0x20 bytes each): the screen is cut into four quads that meet in
 * the projected screen position of `pos`. The corner at that position has colour 1, the other vertices colour 2 (a
 * radial blend over the whole screen). Like fx_blur_step the texture coordinates are pulled in by `inset` towards
 * the projected position. Flag 0x01 fades the colour alpha out over the last 16 frames of life.
 */
static s32 fx_screenglow_step(FxScreenGlow* b, GfxOT* ot, s32 count)
{
    f32 far_uv;
    FxQuadT quad;
    Mtx view;
    Vec cen_screen;
    f32 depth;
    s32 i;
    s32 k;
    s32 tex;
    s32 tick;
    f32 mid_u;
    f32 mid_v;
    f32 persp;
    f32 inset_uv;
    GXColor c2;
    GXColor c1;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            b++;
        }
        if (b->life == 0) {
            tick = 0;
        } else if (b->delay != 0) {
            b->delay--;
            tick = 0;
        } else {
            b->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        math_world_to_view(&b->pos, view, &cen_screen, &depth);
        persp = 633.0f / depth;
        cen_screen.x = cen_screen.x * persp;
        cen_screen.y = -cen_screen.y * persp;
        tex = (s32)fx_tex_slot_get(0);
        quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.q.hdr.count_m1 = 3;
        quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.q.hdr.tex_layers = 0;
        quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.q.hdr.next = NULL;
        quad.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_mtx(&quad.q.hdr, 2);
        prim_set_blend_mode(&quad.q.hdr, b->blend);
        prim_set_tex(&quad.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        quad.q.v[3].pos.z = 633.0f;
        quad.q.v[2].pos.z = 633.0f;
        quad.q.v[1].pos.z = 633.0f;
        quad.q.v[0].pos.z = 633.0f;
        c1 = b->color1;
        c2 = b->color2;
        if (b->flags & 1) {
            if (b->life < 0x10) {
                c1.a = (c1.a >> 4) * b->life;
                c2.a = (c2.a >> 4) * b->life;
            }
        }
        mid_u = (320.0f + cen_screen.x) / 640.0f;
        mid_v = (240.0f + cen_screen.y) / 480.0f;
        inset_uv = b->inset;
        far_uv = 1.0f - inset_uv;
        for (k = 0; k < 4; k++) {
            switch (k) {
            case 0: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = inset_uv;
                t0.v = inset_uv;
                t1.u = mid_u;
                t1.v = inset_uv;
                t2.u = mid_u;
                t2.v = mid_v;
                t3.u = inset_uv;
                t3.v = mid_v;
                quad.q.v[3].color = c2;
                quad.q.v[1].color = c2;
                quad.q.v[0].color = c2;
                quad.q.v[2].color = c1;
                quad.q.v[3].pos.x = -320.0f;
                quad.q.v[0].pos.x = -320.0f;
                quad.q.v[2].pos.x = cen_screen.x;
                quad.q.v[1].pos.x = cen_screen.x;
                quad.q.v[1].pos.y = -240.0f;
                quad.q.v[0].pos.y = -240.0f;
                quad.q.v[3].pos.y = cen_screen.y;
                quad.q.v[2].pos.y = cen_screen.y;
                quad.q.v[0].uv = t0;
                quad.q.v[1].uv = t1;
                quad.q.v[2].uv = t2;
                quad.q.v[3].uv = t3;
                break;
            }
            case 1: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = mid_u;
                t0.v = inset_uv;
                t1.u = far_uv;
                t1.v = inset_uv;
                t2.u = far_uv;
                t2.v = mid_v;
                t3.u = mid_u;
                t3.v = mid_v;
                quad.q.v[2].color = c2;
                quad.q.v[1].color = c2;
                quad.q.v[0].color = c2;
                quad.q.v[3].color = c1;
                quad.q.v[2].pos.x = 320.0f;
                quad.q.v[1].pos.x = 320.0f;
                quad.q.v[3].pos.x = cen_screen.x;
                quad.q.v[0].pos.x = cen_screen.x;
                quad.q.v[1].pos.y = -240.0f;
                quad.q.v[0].pos.y = -240.0f;
                quad.q.v[3].pos.y = cen_screen.y;
                quad.q.v[2].pos.y = cen_screen.y;
                quad.q.v[0].uv = t0;
                quad.q.v[1].uv = t1;
                quad.q.v[2].uv = t2;
                quad.q.v[3].uv = t3;
                break;
            }
            case 2: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = inset_uv;
                t0.v = mid_v;
                t1.u = mid_u;
                t1.v = mid_v;
                t2.u = mid_u;
                t2.v = far_uv;
                t3.u = inset_uv;
                t3.v = far_uv;
                quad.q.v[3].color = c2;
                quad.q.v[2].color = c2;
                quad.q.v[0].color = c2;
                quad.q.v[1].color = c1;
                quad.q.v[3].pos.x = -320.0f;
                quad.q.v[0].pos.x = -320.0f;
                quad.q.v[2].pos.x = cen_screen.x;
                quad.q.v[1].pos.x = cen_screen.x;
                quad.q.v[3].pos.y = 240.0f;
                quad.q.v[2].pos.y = 240.0f;
                quad.q.v[1].pos.y = cen_screen.y;
                quad.q.v[0].pos.y = cen_screen.y;
                quad.q.v[0].uv = t0;
                quad.q.v[1].uv = t1;
                quad.q.v[2].uv = t2;
                quad.q.v[3].uv = t3;
                break;
            }
            case 3: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = mid_u;
                t0.v = mid_v;
                t1.u = far_uv;
                t1.v = mid_v;
                t2.u = far_uv;
                t2.v = far_uv;
                t3.u = mid_u;
                t3.v = far_uv;
                quad.q.v[3].color = c2;
                quad.q.v[2].color = c2;
                quad.q.v[1].color = c2;
                quad.q.v[0].color = c1;
                quad.q.v[3].pos.x = cen_screen.x;
                quad.q.v[0].pos.x = cen_screen.x;
                quad.q.v[2].pos.x = 320.0f;
                quad.q.v[1].pos.x = 320.0f;
                quad.q.v[1].pos.y = cen_screen.y;
                quad.q.v[0].pos.y = cen_screen.y;
                quad.q.v[3].pos.y = 240.0f;
                quad.q.v[2].pos.y = 240.0f;
                quad.q.v[0].uv = t0;
                quad.q.v[1].uv = t1;
                quad.q.v[2].uv = t2;
                quad.q.v[3].uv = t3;
                break;
            }
            }
            gfx_submit(&quad.q.hdr, ot, 1);
        }
    }
    return 1;
}
