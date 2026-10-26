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
    s32 e;
    FxSpline sp[2];
    FxQuadT q;
    Mtx view;
    Vec c[5];
    f32 depth[4];
    FxHist* h;
    s32 i;
    FxHist* hist;
    s32 j;
    s32 k;
    s32 tick;
    s32 total;
    s16 slot;
    f32 step;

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
        switch (rb->mode) {
        case 1:
            battle_model_attach_pos(rb->handle, rb->attach[0], &c[3]);
            battle_model_attach_pos(rb->handle, rb->attach[1], &c[4]);
            battle_model_attach_pos(rb->handle, rb->attach[2], &c[1]);
            c[0].x = (c[3].x + c[4].x) / 2.0f;
            c[0].y = (c[3].y + c[4].y) / 2.0f;
            c[0].z = (c[3].z + c[4].z) / 2.0f;
            break;
        default:
            battle_model_attach_pos(rb->handle, rb->attach[0], &c[0]);
            battle_model_attach_pos(rb->handle, rb->attach[1], &c[1]);
            break;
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
            h = &hist[rb->ring[0][0]];
            h->life = h->life2 = rb->life;
            h->zero = 0;
            h->pos.x = c[0].x;
            h->pos.y = c[0].y;
            h->pos.z = c[0].z;
        } else {
            rb->ring[0][0] = -1;
        }
        slot = fx_find_free_hist(hist, rb->hist_count);
        if (slot >= 0) {
            rb->ring[1][0] = slot;
            h = &hist[rb->ring[1][0]];
            h->life = h->life2 = rb->life;
            h->zero = 0;
            h->pos.x = c[1].x;
            h->pos.y = c[1].y;
            h->pos.z = c[1].z;
        } else {
            rb->ring[1][0] = -1;
        }
        for (j = 0; j < 2; j++) {
            sp[j].m = 6;
            sp[j].n = 0;
            for (k = 0; k < rb->n; k++) {
                if (rb->ring[j][k] >= 0) {
                    h = &hist[rb->ring[j][k]];
                    sp[j].x[sp[j].n] = h->pos.x;
                    sp[j].y[sp[j].n] = h->pos.y;
                    sp[j].z[sp[j].n] = h->pos.z;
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
            {
                GfxUV uv = { 0.0f, 0.0f };
                uv.v = step * (f32)e;
                q.q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };
                uv.v = step * (f32)e;
                q.q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };
                uv.v = step * (f32)(e + 1);
                q.q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };
                uv.v = step * (f32)(e + 1);
                q.q.v[3].uv = uv;
            }
            c[1].x = sp[1].out[e].x + rb->width * (sp[0].out[e].x - sp[1].out[e].x);
            c[1].y = sp[1].out[e].y + rb->width * (sp[0].out[e].y - sp[1].out[e].y);
            c[1].z = sp[1].out[e].z + rb->width * (sp[0].out[e].z - sp[1].out[e].z);
            c[2].x = sp[1].out[e + 1].x + rb->width * (sp[0].out[e + 1].x - sp[1].out[e + 1].x);
            c[2].y = sp[1].out[e + 1].y + rb->width * (sp[0].out[e + 1].y - sp[1].out[e + 1].y);
            c[2].z = sp[1].out[e + 1].z + rb->width * (sp[0].out[e + 1].z - sp[1].out[e + 1].z);
            c[0] = sp[1].out[e];
            c[3] = sp[1].out[e + 1];
            math_prim_to_view(c, view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            if (rb->flags & 1) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
