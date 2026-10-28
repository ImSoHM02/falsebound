/*
 * Draws a pool of screen-space zoom blurs (FxBlur, 0x14 bytes each) around the screen position of a battle model.
 * The screen copy is taken (model_capture_end when the model slot is drawn, fx_tex_slot_get(3) is its texture) and drawn
 * back as `count` layers; layer l covers the screen as four quads that meet in the projected model position
 * (fx, fy), their texture coordinates pulled toward (fx, fy) by step * l. The priority of the quads follows the
 * model's depth (flag 0x01: behind it, otherwise in front), flag 0x80 puts them first and flag 0x02 at 2.
 */
static s32 fx_blur_step(FxBlur* b, GfxOT* ot, s32 count)
{
    s32 i;
    s32 k;
    s32 l;
    s32 tex;
    s32 tick;
    u32 prio;
    FxQuadT q;
    Mtx view;
    Vec pv[2];
    f32 depth;
    s32 side;
    s32 mon;
    s32 mask;
    f32 fx;
    f32 fy;
    f32 u1;
    f32 c;
    f32 a;
    f32 v1;
    u8 fl;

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
        if (model_capture_simple(battle_mon_model_slot(side, mon), 0) != NULL) { /* the original passes the model slot that battle_mon_model_slot leaves in r3 */
            model_capture_end();
        }
        efb_tex_capture(fx_tex_slot_get(3), 0, 1); /* the original calls efb_tex_capture with the texture of slot 3 that fx_tex_slot_get leaves in r3 (it was written as a call with NULL, which crashes the host) */
        gfx_cmd_color_update(1);
        gfx_cmd_alpha_update(1);
        gfx_set_z_mode(3);
        gfx_fill_backdrop();
        gfx_set_z_mode(-1);
        gfx_cmd_alpha_update(-1);
        gfx_cmd_color_update(-1);
        battle_model_center(b->handle, &pv[0]);
        math_world_to_view(&pv[0], view, &pv[1], &depth);
        fl = b->flags;
        fx = pv[1].x * (633.0f / depth);
        fy = -pv[1].y * (633.0f / depth);
        if (fl & 1) {
            prio = (u32)(4.0f * depth) + 10;
        } else {
            prio = (u32)(4.0f * depth) - 10;
        }
        if (fl & 0x80) {
            prio = 0;
        }
        if (fl & 2) {
            prio = 2;
        }
        tex = (s32)fx_tex_slot_get(3);
        q.q.hdr.flags = 0x886;
        q.q.hdr.tag = 0x78;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        q.q.hdr.flags |= 0x40000;
        prim_set_mtx(&q.q.hdr, 2);
        prim_set_blend_mode(&q.q.hdr, b->blend);
        prim_set_tex(&q.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        q.q.v[0].pos.z = q.q.v[1].pos.z = q.q.v[2].pos.z = q.q.v[3].pos.z = 633.0f;
        q.q.v[0].color = q.q.v[1].color = q.q.v[2].color = q.q.v[3].color = b->color;
        u1 = (320.0f + fx) / 640.0f;
        v1 = (240.0f + fy) / 480.0f;
        for (l = 0; l < b->count; l++) {
            a = b->step * (f32)l;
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
                    q.q.v[3].pos.x = -320.0f;
                    q.q.v[0].pos.x = -320.0f;
                    q.q.v[2].pos.x = fx;
                    q.q.v[1].pos.x = fx;
                    q.q.v[1].pos.y = -240.0f;
                    q.q.v[0].pos.y = -240.0f;
                    q.q.v[3].pos.y = fy;
                    q.q.v[2].pos.y = fy;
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
                    q.q.v[2].pos.x = 320.0f;
                    q.q.v[1].pos.x = 320.0f;
                    q.q.v[3].pos.x = fx;
                    q.q.v[0].pos.x = fx;
                    q.q.v[1].pos.y = -240.0f;
                    q.q.v[0].pos.y = -240.0f;
                    q.q.v[3].pos.y = fy;
                    q.q.v[2].pos.y = fy;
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
                    q.q.v[3].pos.x = -320.0f;
                    q.q.v[0].pos.x = -320.0f;
                    q.q.v[2].pos.x = fx;
                    q.q.v[1].pos.x = fx;
                    q.q.v[3].pos.y = 240.0f;
                    q.q.v[2].pos.y = 240.0f;
                    q.q.v[1].pos.y = fy;
                    q.q.v[0].pos.y = fy;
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
                    q.q.v[3].pos.x = fx;
                    q.q.v[0].pos.x = fx;
                    q.q.v[2].pos.x = 320.0f;
                    q.q.v[1].pos.x = 320.0f;
                    q.q.v[1].pos.y = fy;
                    q.q.v[0].pos.y = fy;
                    q.q.v[3].pos.y = 240.0f;
                    q.q.v[2].pos.y = 240.0f;
                    q.q.v[0].uv = t0;
                    q.q.v[1].uv = t1;
                    q.q.v[2].uv = t2;
                    q.q.v[3].uv = t3;
                    break;
                }
                }
                gfx_submit(&q.q.hdr, ot, prio);
            }
        }
    }
    return 1;
}
