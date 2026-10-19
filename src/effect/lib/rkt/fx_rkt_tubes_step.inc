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
    Mtx mm;
    Vec pt[4];
    f32 depth[4];
    Vec d;
    Vec rot;
    s32 n;
    s32 i;
    s32 j;
    s32 n4;
    s32 tick;
    s32 age;
    f32 rz;
    f32 rx;
    f32 rate;
    f32 vs;
    f32 ang;
    f32 h;
    f32 z;
    f32 c;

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
        n = 9;
        if (t->nseg <= 9) {
            n = t->nseg;
        }
        rate = 90.0f / n;
        fn_800ACE40(t->target, t->joint_a, &pt[0]);
        if (t->flags & 2) {
            d = t->dir;
        } else {
            fn_800ACE40(t->target, t->joint_b, &pt[1]);
            d.x = pt[1].x - pt[0].x;
            d.y = pt[1].y - pt[0].y;
            d.z = pt[1].z - pt[0].z;
        }
        h = fx_sqrtf(d.x * d.x + d.z * d.z);
        rot.x = fx_atan2(h, d.y);
        rot.y = fx_atan2(d.x, d.z);
        rot.z = 0.0f;
        math_mtx_euler(mm, &rot);
        math_mtx_translate_apply(mm, &pt[0]);
        PSMTXConcat(view, mm, mm);
        q.hdr.flags = 0x886;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x78;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_blend_mode(&q.hdr, 1);
        q.v[1].color = t->color_b;
        q.v[0].color = t->color_b;
        q.v[3].color = t->color_a;
        q.v[2].color = t->color_a;
        prim_set_tex(&q.hdr, t->tex, 0, 1, 1, 1, 1);
        if (t->life & 1) {
            vs = 0.0f;
        } else {
            vs = t->vscroll;
        }
        rx = t->rad_x;
        rz = t->rad_z;
        if (t->flags & 4) {
            age = t->life_max - t->life;
            if (age < 4) {
                rx = t->rad_x / 4.0f * (f32)age;
                rz = t->rad_z / 4.0f * (f32)age;
            }
            if (t->life < 4) {
                rx = t->rad_x / 4.0f * (f32)t->life;
                rz = t->rad_z / 4.0f * (f32)t->life;
            }
        }
        c = cos(0.0);
        pt[1].x = rx * c;
        pt[1].y = 0.0f;
        c = sin(0.0);
        pt[1].z = rx * c;
        c = cos(0.0);
        pt[2].x = rz * c;
        pt[2].y = t->len;
        c = sin(0.0);
        pt[2].z = rz * c;
        n4 = n * 4;
        for (j = 1; j < n4 + 1; j++) {
            ang = 3.14159274f * (rate * (f32)j) / 180.0f;
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = 1.0f + vs;
                q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = 1.0f + vs;
                q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = vs;
                q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = vs;
                q.v[3].uv = uv;
            }
            pt[0] = pt[1];
            pt[3] = pt[2];
            c = cos(ang);
            pt[1].x = rx * c;
            pt[1].y = 0.0f;
            c = sin(ang);
            pt[1].z = rx * c;
            c = cos(ang);
            pt[2].x = rz * c;
            pt[2].y = t->len;
            c = sin(ang);
            pt[2].z = rz * c;
            math_prim_to_view(pt, mm, &q.hdr, depth);
            z = depth[0];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * z));
            if (t->flags & 1) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * z));
            }
        }
    }
    return 1;
}
