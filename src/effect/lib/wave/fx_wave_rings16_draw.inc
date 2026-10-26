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
    Vec pa;
    Vec pb;
    f32 dp[2];
    FxProjSlot tmpx;
    FxQuadCP q;
    s32 e;
    s32 m;
    s32 k;
    s32 n;
    GfxOT* ot;
    u8 r0, g0, b0, r1, g1, b1;
    s32 n1;
    s32 a0;
    u8 x1, x2, x3, x4;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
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
            math_world_to_view(&(&s->rec[e].v34)[k], host->view, &tmpx.pos, &depth[e][k]);
            (&s->rec[e].v34)[k] = tmpx.pos;
        }
        for (m = 0; m < 4; m++) {
            for (k = 0; k < 16; k++) {
                n = 16 - k;
                a0 = w->col0.a;
                n1 = n + 1;
                x1 = (w->col1.a * n) / 16;
                x2 = (a0 * n) / 16;
                x3 = (w->col1.a * n1) / 16;
                x4 = (a0 * n1) / 16;
                switch (m) {
                case 0:
                case 1:
                    q.v[0].color.r = r1;
                    q.v[0].color.g = g1;
                    q.v[0].color.b = b1;
                    q.v[0].color.a = x3;
                    q.v[1].color.r = r0;
                    q.v[1].color.g = g0;
                    q.v[1].color.b = b0;
                    q.v[1].color.a = x4;
                    q.v[2].color.r = r0;
                    q.v[2].color.g = g0;
                    q.v[2].color.b = b0;
                    q.v[2].color.a = x2;
                    q.v[3].color.r = r1;
                    q.v[3].color.g = g1;
                    q.v[3].color.b = b1;
                    q.v[3].color.a = x1;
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
                    q.v[1].color.a = x3;
                    q.v[2].color.r = r1;
                    q.v[2].color.g = g1;
                    q.v[2].color.b = b1;
                    q.v[2].color.a = x1;
                    q.v[3].color.r = 0;
                    q.v[3].color.g = 0;
                    q.v[3].color.b = 0;
                    q.v[3].color.a = 0;
                    break;
                }
                dp[0] = depth[e][k];
                dp[1] = depth[e][k + 1];
                pb = (&s->rec[e].v34)[k + 1];
                pa = (&s->rec[e].v34)[k];
                fx_line_quads(cur.v, &pa, &pb, dp, w->line_w, w->line_w, w->line_k);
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
                gfx_submit(&q.hdr, ot, (u32)(4.0f * dp[0]));
            }
        }
    }
}
