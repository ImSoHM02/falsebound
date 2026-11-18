/*
 * Draws b105's streams: each stream as 16 untextured quads over its points (j, j + 1, j + 2, j + 3 for every third
 * point), all four vertices in the stream colour, sorted by depth.
 */
static void fx_b105_streams_draw(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    FxQuadCP q;
    f32 depth;
    int i;
    int j;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    GfxOT* ot = gfx_get_ot();

    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_LINE_STRIP;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9B;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 0x30; j += 3) {
            ca = w->col[3];
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];

            q.v[0].color.r = cr;
            q.v[0].color.g = cg;
            q.v[0].color.b = cb;
            q.v[0].color.a = ca;
            q.v[1].color.r = cr;
            q.v[1].color.g = cg;
            q.v[1].color.b = cb;
            q.v[1].color.a = ca;
            q.v[2].color.r = cr;
            q.v[2].color.g = cg;
            q.v[2].color.b = cb;
            q.v[2].color.a = ca;
            q.v[3].color.r = cr;
            q.v[3].color.g = cg;
            q.v[3].color.b = cb;
            q.v[3].color.a = ca;
            math_prim_to_view(&s->pts[i][j], ctl->view, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, 4.0f * depth);
        }
    }
}
