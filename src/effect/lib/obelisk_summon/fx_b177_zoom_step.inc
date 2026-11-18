/*
 * Moves and draws a pool of model zoom blurs (FxB177Zoom, 0x14 bytes; b177): the model of `target` (a model slot with
 * flag 0x01, else the first monster of the handle mask) is drawn alone and copied into texture slot 3. The copy is laid
 * over the whole screen `count` times, the k-th time with its texture window shrunk by step * k from every side (so
 * the picture is zoomed in). Flag 0x02 sets the screen-copy flag, flag 0x04 doubles the quad and sorts at priority
 * 0x14 (else 1); `blend` is the blend mode.
 */
static s32 fx_b177_zoom_step(FxB177Zoom* e, GfxOT* ot, s32 count)
{
    FxQuadT q;
    s32 i;
    GameTexBuf* tex;
    s32 k;
    u32 prio;
    Mtx view;
    s32 side;
    s32 mon;
    s32 mask;
    s32 tick;
    s32 slot;
    f32 half_w;
    f32 half_h;
    f32 focal;
    f32 uv_far;
    f32 uv_near;

    cam_copy_view_mtx(view);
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
        if (e->flags & 1) {
            slot = e->target;
        } else {
            mask = e->target;
            if (battle_mask_pop(&mask, &side, &mon) == 0) {
                continue;
            }
            slot = battle_mon_model_slot(side, mon);
        }
        if (model_capture_simple(slot, 0) != NULL) {
            model_capture_end();
        }
        tex = (GameTexBuf*)fx_tex_slot_get(3);
        efb_tex_capture(tex, 0, 1);
        if (e->flags & 4) {
            prio = 0x14;
        } else {
            prio = 1;
        }
        q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.q.hdr.next = NULL;
        if (e->flags & 2) {
            q.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_mtx(&q.q.hdr, 2);
        prim_set_blend_mode(&q.q.hdr, e->blend);
        prim_set_tex(&q.q.hdr, tex, 0, 0, 0, 1, 1);
        q.q.v[0].color = q.q.v[1].color = q.q.v[2].color = q.q.v[3].color = e->color;
        half_w = 240.0f * cam_get_aspect(-1);
        half_h = 240.0f;
        focal = cam_get_focal_length(-1);
        if (e->flags & 4) {
            half_w *= 2.0f;
            half_h *= 2.0f;
            focal *= 2.0f;
        }
        q.q.v[1].pos.x = q.q.v[2].pos.x = half_w;
        q.q.v[0].pos.x = q.q.v[3].pos.x = -half_w;
        q.q.v[0].pos.y = q.q.v[1].pos.y = -half_h;
        q.q.v[3].pos.y = half_h;
        q.q.v[2].pos.y = half_h;
        q.q.v[3].pos.z = focal;
        q.q.v[2].pos.z = focal;
        q.q.v[1].pos.z = focal;
        q.q.v[0].pos.z = focal;
        for (k = 0; k < e->count; k++) {
            uv_near = e->step * (f32)k;
            uv_far = 1.0f - uv_near;
            {
                GfxUV uv0 = { 0.0f, 0.0f };

                uv0.u = uv_near;
                uv0.v = uv_near;
                q.q.v[0].uv = uv0;
            }
            {
                GfxUV uv1 = { 0.0f, 0.0f };

                uv1.u = uv_far;
                uv1.v = uv_near;
                q.q.v[1].uv = uv1;
            }
            {
                GfxUV uv2 = { 0.0f, 0.0f };

                uv2.u = uv_far;
                uv2.v = uv_far;
                q.q.v[2].uv = uv2;
            }
            {
                GfxUV uv3 = { 0.0f, 0.0f };

                uv3.u = uv_near;
                uv3.v = uv_far;
                q.q.v[3].uv = uv3;
            }
            gfx_submit(&q.q.hdr, ot, prio);
        }
    }
    return 1;
}
