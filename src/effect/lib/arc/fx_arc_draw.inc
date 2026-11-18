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
    f32 seg_depth[2];
    FxProjSlot tmp;
    FxQuadCP plain;
    FxQuadT q;
    FxLineOut cur;
    FxLineOut prev;
    f32 depth[6][25];
    GfxOT* ot;
    f32 cell_dv;
    f32 base;
    f32 v_pos;
    s32 i;
    s32 j;
    s32 m;
    u8 col0_r, col0_g, col0_b, col0_a;
    u8 col1_r, col1_g, col1_b, col1_a;

    ot = gfx_get_ot();
    cell_dv = 1.0f / (f32)FX_DIV(w->tex_w, w->tex_cells);
    base = (f32)w->scroll / (f32)w->tex_w;
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    plain.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    plain.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    plain.hdr.count_m1 = 3;
    plain.hdr.tex_layers = 0;
    plain.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    plain.hdr.next = NULL;
    prim_set_mtx(&plain.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_blend_mode(&plain.hdr, 1);
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&plain.hdr, 0x40000);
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
        col0_r = w->col0[0];
        col0_g = w->col0[1];
        col0_b = w->col0[2];
        col0_a = w->col0[3];
        col1_r = w->col1[0];
        col1_g = w->col1[1];
        col1_b = w->col1[2];
        col1_a = w->col1[3];
        for (i = 0; i <= 24; i++) {
            math_world_to_view(&s->pts[j][i], host->view, &tmp.pos, &depth[j][i]);
            s->pts[j][i] = tmp.pos;
        }
        for (i = 0; i < 24; i++) {
            seg_depth[0] = depth[j][i];
            seg_depth[1] = depth[j][i + 1];
            v_pos = ((f32)i * cell_dv + (f32)j * cell_dv) - base;
            fx_line_quads3(cur.v, s->pts[j][i], s->pts[j][i + 1], seg_depth, w->width, w->width, w->outer_k);
            for (m = 0; m < 1; m++) {
                if (i + 1 == 24) {
                    switch (m) {
                    case 0:
                        q.q.v[0].color.r = col0_r;
                        q.q.v[0].color.g = col0_g;
                        q.q.v[0].color.b = col0_b;
                        q.q.v[0].color.a = col0_a;
                        q.q.v[1].color.r = col0_r;
                        q.q.v[1].color.g = col0_g;
                        q.q.v[1].color.b = col0_b;
                        q.q.v[1].color.a = col0_a;
                        q.q.v[2].color.r = col0_r;
                        q.q.v[2].color.g = col0_g;
                        q.q.v[2].color.b = col0_b;
                        q.q.v[2].color.a = 0;
                        q.q.v[3].color.r = col0_r;
                        q.q.v[3].color.g = col0_g;
                        q.q.v[3].color.b = col0_b;
                        q.q.v[3].color.a = 0;
                        break;
                    case 1:
                    case 2:
                        plain.v[0].color.r = col1_r;
                        plain.v[0].color.g = col1_g;
                        plain.v[0].color.b = col1_b;
                        plain.v[0].color.a = 0;
                        plain.v[1].color.r = col1_r;
                        plain.v[1].color.g = col1_g;
                        plain.v[1].color.b = col1_b;
                        plain.v[1].color.a = col1_a;
                        plain.v[2].color.r = col1_r;
                        plain.v[2].color.g = col1_g;
                        plain.v[2].color.b = col1_b;
                        plain.v[2].color.a = 0;
                        plain.v[3].color.r = col1_r;
                        plain.v[3].color.g = col1_g;
                        plain.v[3].color.b = col1_b;
                        plain.v[3].color.a = 0;
                        break;
                    }
                } else {
                    switch (m) {
                    case 0:
                        q.q.v[0].color.r = col0_r;
                        q.q.v[0].color.g = col0_g;
                        q.q.v[0].color.b = col0_b;
                        q.q.v[0].color.a = col0_a;
                        q.q.v[1].color.r = col0_r;
                        q.q.v[1].color.g = col0_g;
                        q.q.v[1].color.b = col0_b;
                        q.q.v[1].color.a = col0_a;
                        q.q.v[2].color.r = col0_r;
                        q.q.v[2].color.g = col0_g;
                        q.q.v[2].color.b = col0_b;
                        q.q.v[2].color.a = col0_a;
                        q.q.v[3].color.r = col0_r;
                        q.q.v[3].color.g = col0_g;
                        q.q.v[3].color.b = col0_b;
                        q.q.v[3].color.a = col0_a;
                        break;
                    case 1:
                    case 2:
                        plain.v[0].color.r = col1_r;
                        plain.v[0].color.g = col1_g;
                        plain.v[0].color.b = col1_b;
                        plain.v[0].color.a = 0;
                        plain.v[1].color.r = col1_r;
                        plain.v[1].color.g = col1_g;
                        plain.v[1].color.b = col1_b;
                        plain.v[1].color.a = col1_a;
                        plain.v[2].color.r = col1_r;
                        plain.v[2].color.g = col1_g;
                        plain.v[2].color.b = col1_b;
                        plain.v[2].color.a = col1_a;
                        plain.v[3].color.r = col1_r;
                        plain.v[3].color.g = col1_g;
                        plain.v[3].color.b = col1_b;
                        plain.v[3].color.a = 0;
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
                    q.q.v[0].uv.v = v_pos;
                    q.q.v[1].uv.u = 1.0f;
                    q.q.v[1].uv.v = v_pos;
                    q.q.v[2].uv.u = 1.0f;
                    q.q.v[2].uv.v = v_pos + cell_dv;
                    q.q.v[3].uv.u = 0.0f;
                    q.q.v[3].uv.v = v_pos + cell_dv;
                    gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (seg_depth[0] - 20.0f)));
                } else {
                    if (i == 0) {
                        plain.v[0].pos = cur.v[m * 4];
                        plain.v[1].pos = cur.v[m * 4 + 1];
                        plain.v[2].pos = cur.v[m * 4 + 2];
                        plain.v[3].pos = cur.v[m * 4 + 3];
                    } else {
                        plain.v[0].pos = prev.v[m * 4 + 3];
                        plain.v[1].pos = prev.v[m * 4 + 2];
                        plain.v[2].pos = cur.v[m * 4 + 2];
                        plain.v[3].pos = cur.v[m * 4 + 3];
                    }
                    gfx_submit(&plain.hdr, ot, (u32)(4.0f * (seg_depth[0] - 20.0f)));
                }
            }
            prev = cur;
        }
    }
}
