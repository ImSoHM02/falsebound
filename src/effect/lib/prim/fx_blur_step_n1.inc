/*
 * The blur of fx_blur_step (b080 family) for a pool of 0x20-byte entries (b180, z180): every entry takes the model
 * capture, but only the last entry of the pool draws. The centre is the world position stored in the entry (`pos`),
 * the priority is the depth minus 10 (flag 0x80: first) and the alpha fades over the last 16 frames of life.
 */
static s32 fx_blur_step_n1(FxBlur2* b, GfxOT* ot, s32 count)
{
    s32 i;
    s32 k;
    s32 layer;
    s32 tex;
    s32 tick;
    u32 prio;
    FxQuadT quad;
    Mtx view;
    Vec pv[2]; /* only pv[1] (the view-space centre) is used; fx_blur_step's layout */
    f32 depth;
    s32 side;
    s32 mon;
    s32 mask;
    f32 screen_x;
    f32 screen_y;
    f32 mid_u;
    f32 far_uv;
    f32 inset_uv;
    f32 mid_v;
    u8 flag_bits;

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
        mask = b->handle;
        if (battle_mask_pop(&mask, &side, &mon) == 0) {
            continue;
        }
        /* The original passes the model slot that battle_mon_model_slot returned (still in the return register). */
        if (model_capture_simple(battle_mon_model_slot(side, mon), 0) != NULL) {
            model_capture_end();
        }
        if (i < count - 1) {
            continue;
        }
        /* The original passes the slot 3 texture that fx_tex_slot_get returned (still in the return register). */
        efb_tex_capture(fx_tex_slot_get(3), 0, 1);
        gfx_cmd_color_update(1);
        gfx_cmd_alpha_update(1);
        gfx_set_z_mode(3);
        gfx_fill_backdrop();
        gfx_set_z_mode(-1);
        gfx_cmd_alpha_update(-1);
        gfx_cmd_color_update(-1);
        math_world_to_view(&b->pos, view, &pv[1], &depth);
        flag_bits = b->flags;
        screen_x = pv[1].x * (633.0f / depth);
        screen_y = -pv[1].y * (633.0f / depth);
        prio = (u32)(4.0f * depth) - 10;
        if (flag_bits & 0x80) {
            prio = 0;
        }
        tex = (s32)fx_tex_slot_get(3);
        quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.q.hdr.count_m1 = 3;
        quad.q.hdr.tex_layers = 0;
        quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.q.hdr.next = NULL;
        quad.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_mtx(&quad.q.hdr, 2);
        prim_set_blend_mode(&quad.q.hdr, b->blend);
        prim_set_tex(&quad.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        quad.q.v[0].pos.z = quad.q.v[1].pos.z = quad.q.v[2].pos.z = quad.q.v[3].pos.z = 633.0f;
        mid_u = (320.0f + screen_x) / 640.0f;
        mid_v = (240.0f + screen_y) / 480.0f;
        quad.q.v[0].color = quad.q.v[1].color = quad.q.v[2].color = quad.q.v[3].color = b->color;
        if (b->life < 0x10) {
            quad.q.v[0].color.a = quad.q.v[1].color.a = quad.q.v[2].color.a = quad.q.v[3].color.a = (b->color.a >> 4) * b->life;
        }
        for (layer = 0; layer < b->count; layer++) {
            inset_uv = b->step * (f32)layer;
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
                    quad.q.v[3].pos.x = -320.0f;
                    quad.q.v[0].pos.x = -320.0f;
                    quad.q.v[2].pos.x = screen_x;
                    quad.q.v[1].pos.x = screen_x;
                    quad.q.v[1].pos.y = -240.0f;
                    quad.q.v[0].pos.y = -240.0f;
                    quad.q.v[3].pos.y = screen_y;
                    quad.q.v[2].pos.y = screen_y;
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
                    quad.q.v[2].pos.x = 320.0f;
                    quad.q.v[1].pos.x = 320.0f;
                    quad.q.v[3].pos.x = screen_x;
                    quad.q.v[0].pos.x = screen_x;
                    quad.q.v[1].pos.y = -240.0f;
                    quad.q.v[0].pos.y = -240.0f;
                    quad.q.v[3].pos.y = screen_y;
                    quad.q.v[2].pos.y = screen_y;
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
                    quad.q.v[3].pos.x = -320.0f;
                    quad.q.v[0].pos.x = -320.0f;
                    quad.q.v[2].pos.x = screen_x;
                    quad.q.v[1].pos.x = screen_x;
                    quad.q.v[3].pos.y = 240.0f;
                    quad.q.v[2].pos.y = 240.0f;
                    quad.q.v[1].pos.y = screen_y;
                    quad.q.v[0].pos.y = screen_y;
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
                    quad.q.v[3].pos.x = screen_x;
                    quad.q.v[0].pos.x = screen_x;
                    quad.q.v[2].pos.x = 320.0f;
                    quad.q.v[1].pos.x = 320.0f;
                    quad.q.v[1].pos.y = screen_y;
                    quad.q.v[0].pos.y = screen_y;
                    quad.q.v[3].pos.y = 240.0f;
                    quad.q.v[2].pos.y = 240.0f;
                    quad.q.v[0].uv = t0;
                    quad.q.v[1].uv = t1;
                    quad.q.v[2].uv = t2;
                    quad.q.v[3].uv = t3;
                    break;
                }
                }
                gfx_submit(&quad.q.hdr, ot, prio);
            }
        }
    }
    return 1;
}
