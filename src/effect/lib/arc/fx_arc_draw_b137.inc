/*
 * b137's band draw (fn_138_2584): fx_arc_draw over the twelve wave rings (17 points each, in the scratch records) with
 * all three bands of each segment (the textured band and the two outer ones), the texture window from the work area
 * (step 1/4, offset h1ec / h1e8) and no depth bias.
 */
static void fx_arc_draw_b137(FxWaveHost* host, FxWaveB137Work* w, FxWaveScratch* s)
{
    GfxPrim dead;
    f32 seg_depth[2];
    FxProjSlot tmp;
    FxQuadCP plain;
    FxQuadT q;
    FxLineOut cur;
    FxLineOut prev;
    f32 depth[12][17];
    f32 cell_dv;
    f32 base;
    f32 v_pos;
    s32 i;
    s32 j;
    s32 m;
    GfxOT* ot;
    u8 col0_r, col0_g, col0_b, col0_a;
    u8 col1_r, col1_g, col1_b, col1_a;

    ot = gfx_get_ot();
    cell_dv = 0.25f;
    base = (f32)w->h1ec / (f32)w->h1e8;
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
        col0_r = w->col0.r;
        col0_g = w->col0.g;
        col0_b = w->col0.b;
        col0_a = w->col0.a;
        col1_r = w->col1.r;
        col1_g = w->col1.g;
        col1_b = w->col1.b;
        col1_a = w->col1.a;
        for (i = 0; i <= 16; i++) {
            math_world_to_view(&(&s->rec[j].v34)[i], host->view, &tmp.pos, &depth[j][i]);
            (&s->rec[j].v34)[i] = tmp.pos;
        }
        for (i = 0; i < 16; i++) {
            v_pos = ((f32)i * cell_dv + (f32)j * cell_dv) - base;
            seg_depth[0] = depth[j][i];
            seg_depth[1] = depth[j][i + 1];
            fx_line_quads3(cur.v, (&s->rec[j].v34)[i], (&s->rec[j].v34)[i + 1], seg_depth, w->line_w, w->line_w, w->line_k);
            for (m = 0; m < 3; m++) {
            if (i + 1 == 16) {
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
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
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
                gfx_submit(&plain.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
            }
            prev = cur;
        }
    }
}
