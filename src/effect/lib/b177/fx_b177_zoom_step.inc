/*
 * Moves and draws a pool of model zoom blurs (FxB177Zoom, 0x14 bytes; b177): the model of `target` (a model slot with
 * flag 0x01, else the first monster of the handle mask) is drawn alone and copied into texture slot 3; the copy is laid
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
    f32 hw;
    f32 hh;
    f32 z;
    f32 u;
    f32 t;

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
        q.q.hdr.flags = 0x886;
        q.q.hdr.tag = 0x78;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        if (e->flags & 2) {
            q.q.hdr.flags |= 0x40000;
        }
        prim_set_mtx(&q.q.hdr, 2);
        prim_set_blend_mode(&q.q.hdr, e->blend);
        prim_set_tex(&q.q.hdr, tex, 0, 0, 0, 1, 1);
        q.q.v[0].color = q.q.v[1].color = q.q.v[2].color = q.q.v[3].color = e->color;
        hw = 240.0f * cam_get_aspect(-1);
        hh = 240.0f;
        z = cam_get_focal_length(-1);
        if (e->flags & 4) {
            hw *= 2.0f;
            hh *= 2.0f;
            z *= 2.0f;
        }
        q.q.v[1].pos.x = q.q.v[2].pos.x = hw;
        q.q.v[0].pos.x = q.q.v[3].pos.x = -hw;
        q.q.v[0].pos.y = q.q.v[1].pos.y = -hh;
        q.q.v[3].pos.y = hh;
        q.q.v[2].pos.y = hh;
        q.q.v[3].pos.z = z;
        q.q.v[2].pos.z = z;
        q.q.v[1].pos.z = z;
        q.q.v[0].pos.z = z;
        for (k = 0; k < e->count; k++) {
            t = e->step * (f32)k;
            u = 1.0f - t;
            {
                GfxUV t3 = { 0.0f, 0.0f };

                t3.u = t;
                t3.v = t;
                q.q.v[0].uv = t3;
            }
            {
                GfxUV t2 = { 0.0f, 0.0f };

                t2.u = u;
                t2.v = t;
                q.q.v[1].uv = t2;
            }
            {
                GfxUV t1 = { 0.0f, 0.0f };

                t1.u = u;
                t1.v = u;
                q.q.v[2].uv = t1;
            }
            {
                GfxUV t0 = { 0.0f, 0.0f };

                t0.u = t;
                t0.v = u;
                q.q.v[3].uv = t0;
            }
            gfx_submit(&q.q.hdr, ot, prio);
        }
    }
    return 1;
}
