/*
 * Draws z121's band (fx_vz121_band_place): for each of the 16 rings, 12 quads between the lower edge (band_c1 and
 * the ring's lower alpha) and the upper edge (band_c2 and the upper alpha), each drawn twice with the texture
 * scrolled by sa * frame (forwards, then backwards) and sb * frame (u steps tw / 12, v steps th / 16; blend mode
 * +0x70 unless it is -1). Then a third time as a screen-copy quad (fx_quad_texture mode 2): its texture coordinates
 * come from the wobbled points band2 (fx_quad_screen_uv2), its positions are the band quad's, tinted 80 70 60 with
 * 0x50 / band_c2[3] of the ring's alphas, sorted 2 units behind.
 */
static void fx_vz121_band_draw(FxOrbView* view3d, FxVz121Work* w, FxVz121Scratch* s)
{
    FxQuadT q;
    FxQuadT qs;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    s32 blend;
    s16 tsa;
    s16 tsb;
    s16 cell_u;
    s16 cell_v;
    s16 u_pos;
    s16 v_pos;
    s32 alpha_a;
    s32 alpha_b;

    ot = gfx_get_ot();
    cell_u = w->tw / 12;
    cell_v = w->th / 16;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    qs.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    qs.q.hdr.count_m1 = 3;
    qs.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    qs.q.hdr.tex_layers = 0;
    qs.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    qs.q.hdr.next = NULL;
    prim_set_mtx(&qs.q.hdr, 1);
    blend = w->blend;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[0], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.q.hdr, blend);
    }
    fx_quad_texture(&qs.q, w->tex[0], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    prim_set_flag_bits(&qs.q.hdr, 0x40000);
    tsa = w->sa * w->frame;
    tsb = w->sb * w->frame;
    for (i = 0; i < 16; i++) {
        q.q.v[0].color.r = w->band_c1[0];
        q.q.v[0].color.g = w->band_c1[1];
        q.q.v[0].color.b = w->band_c1[2];
        q.q.v[0].color.a = s->band_alpha[i][0];
        q.q.v[1].color.r = w->band_c1[0];
        q.q.v[1].color.g = w->band_c1[1];
        q.q.v[1].color.b = w->band_c1[2];
        q.q.v[1].color.a = s->band_alpha[i][0];
        q.q.v[2].color.r = w->band_c2[0];
        q.q.v[2].color.g = w->band_c2[1];
        q.q.v[2].color.b = w->band_c2[2];
        q.q.v[2].color.a = s->band_alpha[i][1];
        q.q.v[3].color.r = w->band_c2[0];
        q.q.v[3].color.g = w->band_c2[1];
        q.q.v[3].color.b = w->band_c2[2];
        q.q.v[3].color.a = s->band_alpha[i][1];
        for (j = 0; j < 12; j++) {
            v_pos = tsb + (w->th * i) / 16;
            u_pos = tsa + (w->tw * j) / 12;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[1].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[2].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            pts[0] = s->band[i][j][0];
            pts[1] = s->band[i][j + 1][0];
            pts[2] = s->band[i][j + 1][1];
            pts[3] = s->band[i][j][1];
            math_prim_to_view(pts, view3d->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            v_pos = tsb + (w->th * i) / 16;
            u_pos = (w->tw * j) / 12 - tsa;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[1].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[2].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            alpha_a = s->band_alpha[i][0];
            alpha_b = s->band_alpha[i][1];
            alpha_a = FX_DIV(alpha_a * 0x50, w->band_c2[3]);
            qs.q.v[0].color.r = 0x80;
            qs.q.v[0].color.g = 0x70;
            qs.q.v[0].color.b = 0x60;
            alpha_b = FX_DIV(alpha_b * 0x50, w->band_c2[3]);
            qs.q.v[1].color.r = 0x80;
            qs.q.v[1].color.g = 0x70;
            qs.q.v[1].color.b = 0x60;
            qs.q.v[2].color.r = 0x80;
            qs.q.v[0].color.a = alpha_a;
            qs.q.v[1].color.a = alpha_a;
            qs.q.v[2].color.g = 0x70;
            qs.q.v[2].color.b = 0x60;
            qs.q.v[2].color.a = alpha_b;
            qs.q.v[3].color.r = 0x80;
            qs.q.v[3].color.g = 0x70;
            qs.q.v[3].color.b = 0x60;
            qs.q.v[3].color.a = alpha_b;
            pts[0] = s->band2[i][j][0];
            pts[1] = s->band2[i][j + 1][0];
            pts[2] = s->band2[i][j + 1][1];
            pts[3] = s->band2[i][j][1];
            math_prim_to_view(pts, view3d->view, &qs.q.hdr, &depth[1]);
            fx_quad_screen_uv2(&qs.q, 0, 0.0f);
            qs.q.v[0].pos = q.q.v[0].pos;
            qs.q.v[1].pos = q.q.v[1].pos;
            qs.q.v[2].pos = q.q.v[2].pos;
            qs.q.v[3].pos = q.q.v[3].pos;
            gfx_submit(&qs.q.hdr, ot, (u32)(4.0f * (2.0f + depth[0])));
        }
    }
}
