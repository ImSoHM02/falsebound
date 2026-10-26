/*
 * Draws a pool of screen-space glows (FxScreenGlow, 0x20 bytes each): the screen is cut into four quads that meet in
 * the projected screen position of `pos`; the corner at that position has colour 1, the other vertices colour 2 (a
 * radial blend over the whole screen). Like fx_blur_step the texture coordinates are pulled in by `inset` towards
 * the projected position. Flag 0x01 fades the colour alpha out over the last 16 frames of life.
 */
static s32 fx_screenglow_step(FxScreenGlow* b, GfxOT* ot, s32 count)
{
    f32 c;
    FxQuadT q;
    Mtx view;
    Vec vp;
    f32 depth;
    s32 i;
    s32 k;
    s32 tex;
    s32 tick;
    f32 u1;
    f32 v1;
    f32 su;
    f32 a;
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
        math_world_to_view(&b->pos, view, &vp, &depth);
        su = 633.0f / depth;
        vp.x = vp.x * su;
        vp.y = -vp.y * su;
        tex = (s32)fx_tex_slot_get(0);
        q.q.hdr.flags = 0x886;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = 0x78;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        q.q.hdr.flags |= 0x40000;
        prim_set_mtx(&q.q.hdr, 2);
        prim_set_blend_mode(&q.q.hdr, b->blend);
        prim_set_tex(&q.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        q.q.v[3].pos.z = 633.0f;
        q.q.v[2].pos.z = 633.0f;
        q.q.v[1].pos.z = 633.0f;
        q.q.v[0].pos.z = 633.0f;
        c1 = b->color1;
        c2 = b->color2;
        if (b->flags & 1) {
            if (b->life < 0x10) {
                c1.a = (c1.a >> 4) * b->life;
                c2.a = (c2.a >> 4) * b->life;
            }
        }
        u1 = (320.0f + vp.x) / 640.0f;
        v1 = (240.0f + vp.y) / 480.0f;
        a = b->inset;
        c = 1.0f - a;
        for (k = 0; k < 4; k++) {
            switch (k) {
            case 0: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = a;
                t0.v = a;
                t1.u = u1;
                t1.v = a;
                t2.u = u1;
                t2.v = v1;
                t3.u = a;
                t3.v = v1;
                q.q.v[3].color = c2;
                q.q.v[1].color = c2;
                q.q.v[0].color = c2;
                q.q.v[2].color = c1;
                q.q.v[3].pos.x = -320.0f;
                q.q.v[0].pos.x = -320.0f;
                q.q.v[2].pos.x = vp.x;
                q.q.v[1].pos.x = vp.x;
                q.q.v[1].pos.y = -240.0f;
                q.q.v[0].pos.y = -240.0f;
                q.q.v[3].pos.y = vp.y;
                q.q.v[2].pos.y = vp.y;
                q.q.v[0].uv = t0;
                q.q.v[1].uv = t1;
                q.q.v[2].uv = t2;
                q.q.v[3].uv = t3;
                break;
            }
            case 1: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = u1;
                t0.v = a;
                t1.u = c;
                t1.v = a;
                t2.u = c;
                t2.v = v1;
                t3.u = u1;
                t3.v = v1;
                q.q.v[2].color = c2;
                q.q.v[1].color = c2;
                q.q.v[0].color = c2;
                q.q.v[3].color = c1;
                q.q.v[2].pos.x = 320.0f;
                q.q.v[1].pos.x = 320.0f;
                q.q.v[3].pos.x = vp.x;
                q.q.v[0].pos.x = vp.x;
                q.q.v[1].pos.y = -240.0f;
                q.q.v[0].pos.y = -240.0f;
                q.q.v[3].pos.y = vp.y;
                q.q.v[2].pos.y = vp.y;
                q.q.v[0].uv = t0;
                q.q.v[1].uv = t1;
                q.q.v[2].uv = t2;
                q.q.v[3].uv = t3;
                break;
            }
            case 2: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = a;
                t0.v = v1;
                t1.u = u1;
                t1.v = v1;
                t2.u = u1;
                t2.v = c;
                t3.u = a;
                t3.v = c;
                q.q.v[3].color = c2;
                q.q.v[2].color = c2;
                q.q.v[0].color = c2;
                q.q.v[1].color = c1;
                q.q.v[3].pos.x = -320.0f;
                q.q.v[0].pos.x = -320.0f;
                q.q.v[2].pos.x = vp.x;
                q.q.v[1].pos.x = vp.x;
                q.q.v[3].pos.y = 240.0f;
                q.q.v[2].pos.y = 240.0f;
                q.q.v[1].pos.y = vp.y;
                q.q.v[0].pos.y = vp.y;
                q.q.v[0].uv = t0;
                q.q.v[1].uv = t1;
                q.q.v[2].uv = t2;
                q.q.v[3].uv = t3;
                break;
            }
            case 3: {
                GfxUV t0 = { 0.0f, 0.0f };
                GfxUV t1 = { 0.0f, 0.0f };
                GfxUV t2 = { 0.0f, 0.0f };
                GfxUV t3 = { 0.0f, 0.0f };

                t0.u = u1;
                t0.v = v1;
                t1.u = c;
                t1.v = v1;
                t2.u = c;
                t2.v = c;
                t3.u = u1;
                t3.v = c;
                q.q.v[3].color = c2;
                q.q.v[2].color = c2;
                q.q.v[1].color = c2;
                q.q.v[0].color = c1;
                q.q.v[3].pos.x = vp.x;
                q.q.v[0].pos.x = vp.x;
                q.q.v[2].pos.x = 320.0f;
                q.q.v[1].pos.x = 320.0f;
                q.q.v[1].pos.y = vp.y;
                q.q.v[0].pos.y = vp.y;
                q.q.v[3].pos.y = 240.0f;
                q.q.v[2].pos.y = 240.0f;
                q.q.v[0].uv = t0;
                q.q.v[1].uv = t1;
                q.q.v[2].uv = t2;
                q.q.v[3].uv = t3;
                break;
            }
            }
            gfx_submit(&q.q.hdr, ot, 1);
        }
    }
    return 1;
}
