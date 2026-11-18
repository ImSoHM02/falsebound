/*
 * Draws the strip pairs of part B of the b007 family (fx_burst_q_pairs_draw for five groups of forty) while their
 * group's progress is inside (0, 0x4000): every strip runs between the two stored view points (fx_strip_quad, width
 * width_c at the first end and half of it at the second), colour 2 (alpha 0) at the first end and colour 1 with the
 * group's alpha at the second. The depth is the distance of the first point.
 */
static void fx_b7_pairs_draw(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec out[4];
    FxPrim1 dead;
    s32 i;
    s32 j;
    GfxOT* ot;
    u8 col1_r;
    u8 col1_g;
    u8 col1_b;
    u8 col2_r;
    u8 col2_g;
    u8 col2_b;
    u8 alpha;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[2], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        if (w->prog_c[i] > 0 && w->prog_c[i] < 0x4000) {
            col1_r = w->col_c1[0];
            col1_g = w->col_c1[1];
            col1_b = w->col_c1[2];
            col2_r = w->col_c2[0];
            col2_g = w->col_c2[1];
            col2_b = w->col_c2[2];
            alpha = s->calpha[i];
            q.q.v[0].color.r = col2_r;
            q.q.v[0].color.g = col2_g;
            q.q.v[0].color.b = col2_b;
            q.q.v[0].color.a = 0;
            q.q.v[1].color.r = col2_r;
            q.q.v[1].color.g = col2_g;
            q.q.v[1].color.b = col2_b;
            q.q.v[1].color.a = 0;
            q.q.v[2].color.r = col1_r;
            q.q.v[2].color.g = col1_g;
            q.q.v[2].color.b = col1_b;
            q.q.v[2].color.a = alpha;
            q.q.v[3].color.r = col1_r;
            q.q.v[3].color.g = col1_g;
            q.q.v[3].color.b = col1_b;
            q.q.v[3].color.a = alpha;
            for (j = 0; j < 40; j++) {
                math_world_to_view(&s->pairs[i][j][0], ctl->view, &dead.pos, &seg_depth[0]);
                seg_view[0] = dead.pos;
                math_world_to_view(&s->pairs[i][j][1], ctl->view, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, w->width_c, w->width_c / 2.0f);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]) - 1);
            }
        }
    }
}
