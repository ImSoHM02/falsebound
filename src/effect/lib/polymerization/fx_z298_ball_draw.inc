/*
 * Draws z298's ball as 48 strips of tex[1] from the centre to each ball point (fx_strip_quad, widths bw1 at the
 * centre and bw2 at the point), bcol0 with the ball alpha at the centre and bcol1 with alpha 0 at the point. Nothing
 * while the ball has not started growing. A one-vertex prim is set up and never drawn. A shell library body
 * instantiated for one shell (the j loop over the [1] arrays, as in fx_z298_ball_place).
 */
static void fx_z298_ball_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadT quad;
    Vec out[4];
    FxPrim1 dead;
    Vec ends[2];
    f32 depth[2];
    GfxOT* ot;
    f32 width0;
    f32 width1;
    int i;
    int j;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex[1], 0);
    quad.q.v[0].uv.u = 0.0f;
    quad.q.v[0].uv.v = 0.0f;
    quad.q.v[1].uv.u = 1.0f;
    quad.q.v[1].uv.v = 0.0f;
    quad.q.v[2].uv.u = 1.0f;
    quad.q.v[2].uv.v = 1.0f;
    quad.q.v[3].uv.u = 0.0f;
    quad.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (j = 0; j < 1; j++) {
        if (w->bprog > 0) {
            ends[0] = s->bcenter[j];
            width0 = s->bw1;
            width1 = s->bw2;
            for (i = 0; i < 48; i++) {
                u8 r0 = w->bcol0[0];
                u8 g0 = w->bcol0[1];
                u8 b0 = w->bcol0[2];
                u8 a0 = s->balpha[j];
                u8 r1 = w->bcol1[0];
                u8 g1 = w->bcol1[1];
                u8 b1 = w->bcol1[2];

                quad.q.v[0].color.r = r0;
                quad.q.v[0].color.g = g0;
                quad.q.v[0].color.b = b0;
                quad.q.v[0].color.a = a0;
                quad.q.v[1].color.r = r0;
                quad.q.v[1].color.g = g0;
                quad.q.v[1].color.b = b0;
                quad.q.v[1].color.a = a0;
                quad.q.v[2].color.r = r1;
                quad.q.v[2].color.g = g1;
                quad.q.v[2].color.b = b1;
                quad.q.v[2].color.a = 0;
                quad.q.v[3].color.r = r1;
                quad.q.v[3].color.g = g1;
                quad.q.v[3].color.b = b1;
                quad.q.v[3].color.a = 0;
                ends[1] = s->bpts[j][i];
                fx_strip_quad(out, ends[0], ends[1], depth, width0, width1);
                quad.q.v[0].pos = out[0];
                quad.q.v[1].pos = out[1];
                quad.q.v[2].pos = out[2];
                quad.q.v[3].pos = out[3];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        }
    }
}
