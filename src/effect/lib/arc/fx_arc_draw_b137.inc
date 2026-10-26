/*
 * b137's band draw (fn_138_2584): fx_arc_draw over the twelve wave rings (17 points each, in the scratch records) with
 * all three bands of each segment (the textured band and the two outer ones), the texture window from the work area
 * (step 1/4, offset h1ec / h1e8) and no depth bias.
 */
static void fx_arc_draw_b137(FxWaveHost* host, FxWaveWork_b137* w, FxWaveScratch* s)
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
    f32 depth[12][17];
    f32 dv;
    f32 base;
    f32 vv;
    s32 i;
    s32 j;
    s32 m;
    GfxOT* ot;
    u8 r0, g0, b0, a0;
    u8 r1, g1, b1, a1;

    ot = gfx_get_ot();
    dv = 0.25f;
    base = (f32)w->h1ec / (f32)w->h1e8;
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
    prim_set_tex_keep_mode(&q.q.hdr, w->tex_c, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    for (j = 0; j < 12; j++) {
        r0 = w->col0.r;
        g0 = w->col0.g;
        b0 = w->col0.b;
        a0 = w->col0.a;
        r1 = w->col1.r;
        g1 = w->col1.g;
        b1 = w->col1.b;
        a1 = w->col1.a;
        for (i = 0; i <= 16; i++) {
            math_world_to_view(&(&s->rec[j].v34)[i], host->view, &tmp.pos, &depth[j][i]);
            (&s->rec[j].v34)[i] = tmp.pos;
        }
        for (i = 0; i < 16; i++) {
            dp[0] = depth[j][i];
            dp[1] = depth[j][i + 1];
            vv = ((f32)i * dv + (f32)j * dv) - base;
            pb = (&s->rec[j].v34)[i + 1];
            pa = (&s->rec[j].v34)[i];
            fx_line_quads3(cur.v, &pa, &pb, dp, w->line_w, w->line_w, w->line_k);
            for (m = 0; m < 3; m++) {
            if (i + 1 == 16) {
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
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * dp[0]));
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
                gfx_submit(&p3.hdr, ot, (u32)(4.0f * dp[0]));
            }
            }
            prev = cur;
        }
    }
}
