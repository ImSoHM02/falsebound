/*
 * Ribbons that follow two attachment points of a battle model (FxRibbon2,
 * 0x48 bytes). Every frame the two points are looked up (point A is the mean
 * of two attachment points in mode 1) and appended to two ring buffers of
 * history indices (up to n entries, the entries live in a shared table of
 * 16-byte records, 0 = free); the history of each side is then run through a
 * cubic spline (fx_spline3, 6 samples per segment) and the ribbon is drawn as
 * one textured quad per sample pair, between the spline of side B and the
 * point between both sides given by `width`. Flag 0x01 draws everything twice.
 */
static s32 fx_splines_step(FxRibbon2* rb, GfxOT* ot, s32 count)
{
    FxQuadT q;
    Mtx view;
    Vec pa;
    Vec pb;
    Vec p0;
    Vec p1;
    Vec c[4];
    f32 depth;
    FxSpline sp[2];
    FxHist* hist;
    s32 i;
    s32 j;
    s32 k;
    s32 e;
    s32 tick;
    s32 total;
    s16 slot;
    f32 step;
    f32 t0;
    f32 t1;

    hist = rb->hist;
    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            rb++;
        }
        if (rb->life == 0) {
            tick = 0;
        } else if (rb->delay != 0) {
            rb->delay--;
            tick = 0;
        } else {
            rb->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        if (rb->mode == 1) {
            fn_800ACE40(rb->handle, rb->attach[0], &p0);
            fn_800ACE40(rb->handle, rb->attach[1], &p1);
            fn_800ACE40(rb->handle, rb->attach[2], &pb);
            pa.x = (p0.x + p1.x) * 0.5f;
            pa.y = (p0.y + p1.y) * 0.5f;
            pa.z = (p0.z + p1.z) * 0.5f;
        } else {
            fn_800ACE40(rb->handle, rb->attach[0], &pa);
            fn_800ACE40(rb->handle, rb->attach[1], &pb);
        }
        for (j = 0; j < 2; j++) {
            for (k = rb->n; k > 0; k--) {
                if (rb->ring[j][k - 1] >= 0) {
                    hist[rb->ring[j][k - 1]].life = rb->life;
                }
                rb->ring[j][k] = rb->ring[j][k - 1];
            }
            if (rb->ring[j][rb->n] >= 0) {
                hist[rb->ring[j][rb->n]].life = 0;
                rb->ring[j][rb->n] = -1;
            }
        }
        if (rb->life == 0) {
            continue;
        }
        slot = fx_find_free_hist(hist, rb->hist_count);
        if (slot >= 0) {
            rb->ring[0][0] = slot;
            hist[rb->ring[0][0]].life2 = rb->life;
            hist[rb->ring[0][0]].life = rb->life;
            hist[rb->ring[0][0]].zero = 0;
            hist[rb->ring[0][0]].pos.x = pa.x;
            hist[rb->ring[0][0]].pos.y = pa.y;
            hist[rb->ring[0][0]].pos.z = pa.z;
        } else {
            rb->ring[0][0] = -1;
        }
        slot = fx_find_free_hist(hist, rb->hist_count);
        if (slot >= 0) {
            rb->ring[1][0] = slot;
            hist[rb->ring[1][0]].life2 = rb->life;
            hist[rb->ring[1][0]].life = rb->life;
            hist[rb->ring[1][0]].zero = 0;
            hist[rb->ring[1][0]].pos.x = pb.x;
            hist[rb->ring[1][0]].pos.y = pb.y;
            hist[rb->ring[1][0]].pos.z = pb.z;
        } else {
            rb->ring[1][0] = -1;
        }
        for (j = 0; j < 2; j++) {
            sp[j].m = 6;
            sp[j].n = 0;
            for (k = 0; k < rb->n; k++) {
                if (rb->ring[j][k] >= 0) {
                    sp[j].x[sp[j].n] = hist[rb->ring[j][k]].pos.x;
                    sp[j].y[sp[j].n] = hist[rb->ring[j][k]].pos.y;
                    sp[j].z[sp[j].n] = hist[rb->ring[j][k]].pos.z;
                    sp[j].n++;
                }
            }
        }
        if (sp[0].n != sp[1].n) {
            continue;
        }
        if (fx_spline3(&sp[0]) == 0) {
            continue;
        }
        if (fx_spline3(&sp[1]) == 0) {
            continue;
        }
        q.q.hdr.flags = 0x886;
        total = (sp[0].n - 1) * sp[0].m;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = 0x78;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        prim_set_mtx(&q.q.hdr, 1);
        prim_set_blend_mode(&q.q.hdr, 1);
        q.q.v[3].color = rb->color_b;
        q.q.v[0].color = rb->color_b;
        q.q.v[2].color = rb->color_a;
        q.q.v[1].color = rb->color_a;
        prim_set_tex(&q.q.hdr, rb->tex, 0, 0, 0, 1, 1);
        step = 1.0f / (f32)(total - 1);
        for (e = 0; e < total - 1; e++) {
            GfxUV t[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f } };

            t0 = step * (f32)e;
            t1 = step * (f32)(e + 1);
            t[0].v = t0;
            t[1].v = t0;
            t[2].v = t1;
            t[3].v = t1;
            q.q.v[0].uv = t[0];
            q.q.v[1].uv = t[1];
            q.q.v[2].uv = t[2];
            q.q.v[3].uv = t[3];
            c[0] = sp[1].out[e];
            c[3] = sp[1].out[e + 1];
            c[1].x = sp[1].out[e].x + rb->width * (sp[0].out[e].x - sp[1].out[e].x);
            c[1].y = sp[1].out[e].y + rb->width * (sp[0].out[e].y - sp[1].out[e].y);
            c[1].z = sp[1].out[e].z + rb->width * (sp[0].out[e].z - sp[1].out[e].z);
            c[2].x = sp[1].out[e + 1].x + rb->width * (sp[0].out[e + 1].x - sp[1].out[e + 1].x);
            c[2].y = sp[1].out[e + 1].y + rb->width * (sp[0].out[e + 1].y - sp[1].out[e + 1].y);
            c[2].z = sp[1].out[e + 1].z + rb->width * (sp[0].out[e + 1].z - sp[1].out[e + 1].z);
            math_prim_to_view(c, view, &q.q.hdr, &depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            if (rb->flags & 1) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
