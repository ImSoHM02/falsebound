/*
 * Draws the 16 rings of the wave field (fx_wave_rings16 filled the sine tables): each ring is a polyline of
 * 17 points in the scratch record, moved to view space here, and every segment is drawn as four bands
 * (fx_line_quads, 16 vertices): the two inner ones fade in from the first colour and the two outer ones
 * fade between the second colour and nothing. Each band quad joins the end of the previous segment to the
 * end of this one, the alpha of the vertices stepping by 1/16 of the end alphas per segment.
 */
static void fx_wave_rings16_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s)
{
    f32 depth[16][17];
    FxLineOut cur;
    FxLineOut prev;
    GfxPrim dead;
    f32 seg_depth[2];
    FxProjSlot view_pt;
    FxQuadCP q;
    s32 e;
    s32 m;
    s32 k;
    s32 left;
    GfxOT* ot;
    u8 r0, g0, b0, r1, g1, b1;
    s32 left1;
    s32 alpha0;
    u8 al1_left, al0_left, al1_left1, al0_left1;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 16; e++) {
        r0 = w->col0.r;
        g0 = w->col0.g;
        b0 = w->col0.b;
        r1 = w->col1.r;
        g1 = w->col1.g;
        b1 = w->col1.b;
        for (k = 0; k <= 16; k++) {
            math_world_to_view(&(&s->rec[e].v34)[k], host->view, &view_pt.pos, &depth[e][k]);
            (&s->rec[e].v34)[k] = view_pt.pos;
        }
        for (m = 0; m < 4; m++) {
            for (k = 0; k < 16; k++) {
                left = 16 - k;
                alpha0 = w->col0.a;
                left1 = left + 1;
                al1_left = (w->col1.a * left) / 16;
                al0_left = (alpha0 * left) / 16;
                al1_left1 = (w->col1.a * left1) / 16;
                al0_left1 = (alpha0 * left1) / 16;
                switch (m) {
                case 0:
                case 1:
                    q.v[0].color.r = r1;
                    q.v[0].color.g = g1;
                    q.v[0].color.b = b1;
                    q.v[0].color.a = al1_left1;
                    q.v[1].color.r = r0;
                    q.v[1].color.g = g0;
                    q.v[1].color.b = b0;
                    q.v[1].color.a = al0_left1;
                    q.v[2].color.r = r0;
                    q.v[2].color.g = g0;
                    q.v[2].color.b = b0;
                    q.v[2].color.a = al0_left;
                    q.v[3].color.r = r1;
                    q.v[3].color.g = g1;
                    q.v[3].color.b = b1;
                    q.v[3].color.a = al1_left;
                    break;
                case 2:
                case 3:
                    q.v[0].color.r = 0;
                    q.v[0].color.g = 0;
                    q.v[0].color.b = 0;
                    q.v[0].color.a = 0;
                    q.v[1].color.r = r1;
                    q.v[1].color.g = g1;
                    q.v[1].color.b = b1;
                    q.v[1].color.a = al1_left1;
                    q.v[2].color.r = r1;
                    q.v[2].color.g = g1;
                    q.v[2].color.b = b1;
                    q.v[2].color.a = al1_left;
                    q.v[3].color.r = 0;
                    q.v[3].color.g = 0;
                    q.v[3].color.b = 0;
                    q.v[3].color.a = 0;
                    break;
                }
                seg_depth[0] = depth[e][k];
                seg_depth[1] = depth[e][k + 1];
                fx_line_quads(cur.v, (&s->rec[e].v34)[k], (&s->rec[e].v34)[k + 1], seg_depth, w->line_w, w->line_w, w->line_k);
                if (k == 0) {
                    q.v[0].pos = cur.v[m * 4];
                    q.v[1].pos = cur.v[m * 4 + 1];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                } else {
                    q.v[0].pos = prev.v[m * 4 + 3];
                    q.v[1].pos = prev.v[m * 4 + 2];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                }
                prev = cur;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}
