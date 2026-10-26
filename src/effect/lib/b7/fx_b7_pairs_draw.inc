/*
 * Draws the strip pairs of part B of the b007 family (fx_burst_q_pairs_draw for five groups of forty) while their
 * group's progress is inside (0, 0x4000): every strip runs between the two stored view points (fx_strip_quad, width
 * width_c at the first end and half of it at the second), colour 2 (alpha 0) at the first end and colour 1 with the
 * group's alpha at the second. The depth is the distance of the first point.
 */
static void fx_b7_pairs_draw(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    FxQuadT q;
    f32 zr[2];
    Vec pv[2];
    Vec out[4];
    FxPrim1 dead;
    s32 i;
    s32 j;
    GfxOT* ot;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 al;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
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
            r1 = w->col_c1[0];
            g1 = w->col_c1[1];
            b1 = w->col_c1[2];
            r2 = w->col_c2[0];
            g2 = w->col_c2[1];
            b2 = w->col_c2[2];
            al = s->calpha[i];
            q.q.v[0].color.r = r2;
            q.q.v[0].color.g = g2;
            q.q.v[0].color.b = b2;
            q.q.v[0].color.a = 0;
            q.q.v[1].color.r = r2;
            q.q.v[1].color.g = g2;
            q.q.v[1].color.b = b2;
            q.q.v[1].color.a = 0;
            q.q.v[2].color.r = r1;
            q.q.v[2].color.g = g1;
            q.q.v[2].color.b = b1;
            q.q.v[2].color.a = al;
            q.q.v[3].color.r = r1;
            q.q.v[3].color.g = g1;
            q.q.v[3].color.b = b1;
            q.q.v[3].color.a = al;
            for (j = 0; j < 40; j++) {
                math_world_to_view(&s->pairs[i][j][0], ctl->view, &dead.pos, &zr[0]);
                pv[0] = dead.pos;
                math_world_to_view(&s->pairs[i][j][1], ctl->view, &dead.pos, &zr[1]);
                pv[1] = dead.pos;
                fx_strip_quad(out, pv[0], pv[1], zr, w->width_c, w->width_c / 2.0f);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]) - 1);
            }
        }
    }
}
