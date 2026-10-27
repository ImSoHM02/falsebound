/*
 * Draws z298's ball as 48 strips of tex[1] from the centre to each ball point (fx_strip_quad, widths bw1 at the
 * centre and bw2 at the point), bcol0 with the ball alpha at the centre and bcol1 with alpha 0 at the point; nothing
 * while the ball has not started growing. A one-vertex prim is set up and never drawn. A shell library body
 * instantiated for one shell (the j loop over the [1] arrays, as in fx_z298_ball_place).
 */
static void fx_z298_ball_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 p2;
    Vec pv[2];
    f32 zr[2];
    GfxOT* ot;
    f32 w1;
    f32 w2;
    int i;
    int j;

    ot = gfx_get_ot();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.tag = 0x78;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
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
    for (j = 0; j < 1; j++) {
        if (w->bprog > 0) {
            pv[0] = s->bcenter[j];
            w1 = s->bw1;
            w2 = s->bw2;
            for (i = 0; i < 48; i++) {
                u8 r0 = w->bcol0[0];
                u8 g0 = w->bcol0[1];
                u8 b0 = w->bcol0[2];
                u8 a0 = s->balpha[j];
                u8 r1 = w->bcol1[0];
                u8 g1 = w->bcol1[1];
                u8 b1 = w->bcol1[2];

                q.q.v[0].color.r = r0;
                q.q.v[0].color.g = g0;
                q.q.v[0].color.b = b0;
                q.q.v[0].color.a = a0;
                q.q.v[1].color.r = r0;
                q.q.v[1].color.g = g0;
                q.q.v[1].color.b = b0;
                q.q.v[1].color.a = a0;
                q.q.v[2].color.r = r1;
                q.q.v[2].color.g = g1;
                q.q.v[2].color.b = b1;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = r1;
                q.q.v[3].color.g = g1;
                q.q.v[3].color.b = b1;
                q.q.v[3].color.a = 0;
                pv[1] = s->bpts[j][i];
                fx_strip_quad(out, pv[0], pv[1], zr, w1, w2);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, 0);
            }
        }
    }
}
