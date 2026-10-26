/*
 * Draws the six ribbons (FxArcWork): the 25 points of every ribbon are moved to screen space, then each of the 24
 * segments is a textured quad (fx_line_quads3 builds the band of width w->width; the quad joins the end of the
 * previous segment to the end of this one) with colour 0 and the texture window scrolling along the ribbon (a
 * cell of 1 / (tex_w / tex_cells) per segment, ribbon j starts j cells further, minus the scroll). The last
 * segment fades to alpha 0. The band loop is the library body (b137's instance draws three bands, the funnel
 * draws four) instantiated for one band here, so the untextured prim with colour 1 (bands 1 and 2) is set up
 * and never drawn.
 */
static void fx_arc_draw(FxWaveHost230* host, FxArcWork* w, FxArcScratch* s)
{
    GfxPrim dead;
    Vec pa;
    Vec pb;
    f32 dp[2];
    FxProjSlot tmp;
    FxQuadCP p3;
    FxQuadT q;
    FxLineOut cur;
    FxLineOut prev;
    f32 depth[6][25];
    GfxOT* ot;
    f32 dv;
    f32 base;
    f32 vv;
    s32 i;
    s32 j;
    s32 m;
    u8 r0, g0, b0, a0;
    u8 r1, g1, b1, a1;

    ot = gfx_get_ot();
    dv = 1.0f / (f32)FX_DIV(w->tex_w, w->tex_cells);
    base = (f32)w->scroll / (f32)w->tex_w;
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    p3.hdr.flags = 0x86;
    p3.hdr.tag = 0x58;
    p3.hdr.count_m1 = 3;
    p3.hdr.tex_layers = 0;
    p3.hdr.vtx_prog = 0x9B9B9B9Bull;
    p3.hdr.next = NULL;
    prim_set_mtx(&p3.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_blend_mode(&p3.hdr, 1);
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&p3.hdr, 0x40000);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    prim_set_tex_keep_mode(&q.q.hdr, (GameTexBuf*)w->tex[2], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    for (j = 0; j < 6; j++) {
        r0 = w->col0[0];
        g0 = w->col0[1];
        b0 = w->col0[2];
        a0 = w->col0[3];
        r1 = w->col1[0];
        g1 = w->col1[1];
        b1 = w->col1[2];
        a1 = w->col1[3];
        for (i = 0; i <= 24; i++) {
            math_world_to_view(&s->pts[j][i], host->view, &tmp.pos, &depth[j][i]);
            s->pts[j][i] = tmp.pos;
        }
        for (i = 0; i < 24; i++) {
            dp[0] = depth[j][i];
            dp[1] = depth[j][i + 1];
            vv = ((f32)i * dv + (f32)j * dv) - base;
            pb = s->pts[j][i + 1];
            pa = s->pts[j][i];
            fx_line_quads3(cur.v, &pa, &pb, dp, w->width, w->width, w->outer_k);
            for (m = 0; m < 1; m++) {
                if (i + 1 == 24) {
                    switch (m) {
                    case 0:
                        q.q.v[0].color.r = r0;
                        q.q.v[0].color.g = g0;
                        q.q.v[0].color.b = b0;
                        q.q.v[0].color.a = a0;
                        q.q.v[1].color.r = r0;
                        q.q.v[1].color.g = g0;
                        q.q.v[1].color.b = b0;
                        q.q.v[1].color.a = a0;
                        q.q.v[2].color.r = r0;
                        q.q.v[2].color.g = g0;
                        q.q.v[2].color.b = b0;
                        q.q.v[2].color.a = 0;
                        q.q.v[3].color.r = r0;
                        q.q.v[3].color.g = g0;
                        q.q.v[3].color.b = b0;
                        q.q.v[3].color.a = 0;
                        break;
                    case 1:
                    case 2:
                        p3.v[0].color.r = r1;
                        p3.v[0].color.g = g1;
                        p3.v[0].color.b = b1;
                        p3.v[0].color.a = 0;
                        p3.v[1].color.r = r1;
                        p3.v[1].color.g = g1;
                        p3.v[1].color.b = b1;
                        p3.v[1].color.a = a1;
                        p3.v[2].color.r = r1;
                        p3.v[2].color.g = g1;
                        p3.v[2].color.b = b1;
                        p3.v[2].color.a = 0;
                        p3.v[3].color.r = r1;
                        p3.v[3].color.g = g1;
                        p3.v[3].color.b = b1;
                        p3.v[3].color.a = 0;
                        break;
                    }
                } else {
                    switch (m) {
                    case 0:
                        q.q.v[0].color.r = r0;
                        q.q.v[0].color.g = g0;
                        q.q.v[0].color.b = b0;
                        q.q.v[0].color.a = a0;
                        q.q.v[1].color.r = r0;
                        q.q.v[1].color.g = g0;
                        q.q.v[1].color.b = b0;
                        q.q.v[1].color.a = a0;
                        q.q.v[2].color.r = r0;
                        q.q.v[2].color.g = g0;
                        q.q.v[2].color.b = b0;
                        q.q.v[2].color.a = a0;
                        q.q.v[3].color.r = r0;
                        q.q.v[3].color.g = g0;
                        q.q.v[3].color.b = b0;
                        q.q.v[3].color.a = a0;
                        break;
                    case 1:
                    case 2:
                        p3.v[0].color.r = r1;
                        p3.v[0].color.g = g1;
                        p3.v[0].color.b = b1;
                        p3.v[0].color.a = 0;
                        p3.v[1].color.r = r1;
                        p3.v[1].color.g = g1;
                        p3.v[1].color.b = b1;
                        p3.v[1].color.a = a1;
                        p3.v[2].color.r = r1;
                        p3.v[2].color.g = g1;
                        p3.v[2].color.b = b1;
                        p3.v[2].color.a = a1;
                        p3.v[3].color.r = r1;
                        p3.v[3].color.g = g1;
                        p3.v[3].color.b = b1;
                        p3.v[3].color.a = 0;
                        break;
                    }
                }
                if (m == 0) {
                    if (i == 0) {
                        q.q.v[0].pos = cur.v[m * 4];
                        q.q.v[1].pos = cur.v[m * 4 + 1];
                        q.q.v[2].pos = cur.v[m * 4 + 2];
                        q.q.v[3].pos = cur.v[m * 4 + 3];
                    } else {
                        q.q.v[0].pos = prev.v[m * 4 + 3];
                        q.q.v[1].pos = prev.v[m * 4 + 2];
                        q.q.v[2].pos = cur.v[m * 4 + 2];
                        q.q.v[3].pos = cur.v[m * 4 + 3];
                    }
                    q.q.v[0].uv.u = 0.0f;
                    q.q.v[0].uv.v = vv;
                    q.q.v[1].uv.u = 1.0f;
                    q.q.v[1].uv.v = vv;
                    q.q.v[2].uv.u = 1.0f;
                    q.q.v[2].uv.v = vv + dv;
                    q.q.v[3].uv.u = 0.0f;
                    q.q.v[3].uv.v = vv + dv;
                    gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (dp[0] - 20.0f)));
                } else {
                    if (i == 0) {
                        p3.v[0].pos = cur.v[m * 4];
                        p3.v[1].pos = cur.v[m * 4 + 1];
                        p3.v[2].pos = cur.v[m * 4 + 2];
                        p3.v[3].pos = cur.v[m * 4 + 3];
                    } else {
                        p3.v[0].pos = prev.v[m * 4 + 3];
                        p3.v[1].pos = prev.v[m * 4 + 2];
                        p3.v[2].pos = cur.v[m * 4 + 2];
                        p3.v[3].pos = cur.v[m * 4 + 3];
                    }
                    gfx_submit(&p3.hdr, ot, (u32)(4.0f * (dp[0] - 20.0f)));
                }
            }
            prev = cur;
        }
    }
}
