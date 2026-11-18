/*
 * Draws the 16 helices of the wave field (fx_wave_helices built their 32 points each) whose progress n16 is
 * in (0, 0x4000): the helix position is moved to view space, and every one of its points becomes a textured
 * strip from the helix position to the point (fx_strip_quad, widths wa16/wb16 of the helix), the colour
 * running from the helix colour A (with the helix alpha) at the position to colour B (alpha 0) at the point.
 */
static void fx_wave_helices_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space centre and point */
    Vec a;
    Vec b;
    f32 width_a;
    f32 width_b;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    s32 k;
    s32 e;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr2;
    u8 cg2;
    u8 cb2;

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
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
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
    for (e = 0; e < 16; e++) {
        vp = &dead.pos;
        if (w->n16[e] > 0 && w->n16[e] < 0x4000) {
            width_a = w->wa16[e];
            width_b = w->wb16[e];
            math_world_to_view(&w->helix_pos[e], host->view, vp, &seg_depth[0]);
            seg_view[0] = *vp;
            for (k = 0; k < 32; k++) {
                vp = &dead.pos;
                zp = &seg_depth[1];
                cr = w->hela_r[e];
                cg = w->hela_g[e];
                cb = w->hela_b[e];
                ca = s->helix_alpha[e];
                cr2 = w->helb_r[e];
                cg2 = w->helb_g[e];
                cb2 = w->helb_b[e];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                q.q.v[2].color.r = cr2;
                q.q.v[2].color.g = cg2;
                q.q.v[2].color.b = cb2;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = cr2;
                q.q.v[3].color.g = cg2;
                q.q.v[3].color.b = cb2;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->helix[e][k], host->view, vp, zp);
                seg_view[1] = *vp;
                b = seg_view[1];
                a = seg_view[0];
                fx_strip_quad(out, a, b, seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}
