/*
 * Moves and draws a pool of tubes (FxRktTube, 0x34 bytes): 4 * nseg (clamped to 9) quads on an elliptic cylinder
 * (radii rad_x, rad_z) `len` long, standing on attachment point `joint_a` of `target` and turned towards
 * attachment point `joint_b` (or along `dir` with flag 0x02). The texture v scrolls by `vscroll` on even lives.
 * With flag 0x04 the radii grow over the first 4 frames and shrink over the last 4. Flag 0x01 submits every quad
 * twice.
 */
static s32 fx_rkt_tubes_step(FxRktTube* t, GfxOT* ot, s32 count)
{
    FxQuad78 q;
    Mtx view;
    Mtx model_view;
    Vec pt[4];
    f32 depth[4];
    Vec axis;
    Vec rot;
    s32 n;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    f32 cur_rx;
    f32 cur_rz;
    f32 v_top;
    f32 rate;
    f32 v_scroll;
    f32 ang;
    f32 axis_xz;
    f32 seg_depth;
    f32 trig;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            t++;
        }
        if (t->life == 0) {
            tick = 0;
        } else if (t->delay != 0) {
            t->delay--;
            tick = 0;
        } else {
            t->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        n = t->nseg > 9 ? 9 : t->nseg;
        rate = 90.0f / n;
        battle_model_attach_pos(t->target, t->joint_a, &pt[0]);
        if (t->flags & 2) {
            axis = t->dir;
        } else {
            battle_model_attach_pos(t->target, t->joint_b, &pt[1]);
            axis.x = pt[1].x - pt[0].x;
            axis.y = pt[1].y - pt[0].y;
            axis.z = pt[1].z - pt[0].z;
        }
        axis_xz = fx_sqrtf(axis.x * axis.x + axis.z * axis.z);
        rot.x = fx_atan2(axis_xz, axis.y);
        rot.y = fx_atan2(axis.x, axis.z);
        rot.z = 0.0f;
        math_mtx_euler(model_view, &rot);
        math_mtx_translate_apply(model_view, &pt[0]);
        PSMTXConcat(view, model_view, model_view);
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.hdr.count_m1 = 3;
        q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_blend_mode(&q.hdr, 1);
        q.v[1].color = t->color_b;
        q.v[0].color = t->color_b;
        q.v[3].color = t->color_a;
        q.v[2].color = t->color_a;
        prim_set_tex(&q.hdr, t->tex, 0, 1, 1, 1, 1);
        if (t->life & 1) {
            v_scroll = 0.0f;
        } else {
            v_scroll = t->vscroll;
        }
        cur_rx = t->rad_x;
        cur_rz = t->rad_z;
        if (t->flags & 4) {
            age = t->life_max - t->life;
            if (age < 4) {
                cur_rx = t->rad_x / 4.0f * (f32)age;
                cur_rz = t->rad_z / 4.0f * (f32)age;
            }
            if (t->life < 4) {
                cur_rx = t->rad_x / 4.0f * (f32)t->life;
                cur_rz = t->rad_z / 4.0f * (f32)t->life;
            }
        }
        trig = cos(0.0);
        pt[1].x = cur_rx * trig;
        pt[1].y = 0.0f;
        trig = sin(0.0);
        pt[1].z = cur_rx * trig;
        trig = cos(0.0);
        pt[2].x = cur_rz * trig;
        pt[2].y = t->len;
        trig = sin(0.0);
        pt[2].z = cur_rz * trig;
        v_top = 1.0f + v_scroll;
        for (j = 1; j < n * 4 + 1; j++) {
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = v_top;
                q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = v_top;
                q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = v_scroll;
                q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = v_scroll;
                q.v[3].uv = uv;
            }
            pt[0] = pt[1];
            pt[3] = pt[2];
            ang = 3.14159274f * (rate * (f32)j) / 180.0f;
            trig = cos(ang);
            pt[1].x = cur_rx * trig;
            pt[1].y = 0.0f;
            trig = sin(ang);
            pt[1].z = cur_rx * trig;
            trig = cos(ang);
            pt[2].x = cur_rz * trig;
            pt[2].y = t->len;
            trig = sin(ang);
            pt[2].z = cur_rz * trig;
            math_prim_to_view(pt, model_view, &q.hdr, depth);
            seg_depth = depth[0];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth));
            if (t->flags & 1) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth));
            }
        }
    }
    return 1;
}
