/*
 * Draws the sphere of fx_osb17_sphere_place (z269, fn_43_2CB4): 16 x 16 textured quads, each drawn twice with the two
 * colour sets. Each quad shows one cell of an nu x nv grid over the texture window. The first pass scrolls the cell
 * by 4 texels a frame forward in u and v, the second backward (wrapping at the window size).
 */
static void fx_osb17_sphere_draw(FxWaveHost230* host, FxOsb17Work* w, FxOsb17Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot = gfx_get_ot();
    s32 j;
    s32 i;
    s32 col;
    s32 frame = w->frame;
    s32 tex_w = w->sph_tw;
    s32 tex_h = w->sph_th;
    s32 scroll_u = FX_MOD(frame * 4, tex_w);
    s32 scroll_v = FX_MOD(frame * 4, tex_h);
    s16 cell_du = FX_DIV(tex_w, w->sph_nu);
    s16 cell_dv = FX_DIV(tex_h, w->sph_nv);
    const s16 base_u = w->sph_u0;
    const s16 base_v = w->sph_v0;
    s32 blend;
    s16 row_v;
    s16 col_u;
    s16 cell_u;
    s16 cell_v;

    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    blend = w->sph_blend;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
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
    for (i = 0; i < 16; i++) {
        row_v = base_v + FX_DIV(w->sph_th * i, w->sph_nv);
        for (col = 0; col < 16; col++) {
            col_u = base_u + FX_DIV(w->sph_tw * col, w->sph_nu);
            pts[0] = s->sph[i][col];
            pts[1] = s->sph[i][col + 1];
            pts[2] = s->sph[i + 1][col + 1];
            pts[3] = s->sph[i + 1][col];
            math_prim_to_view(pts, host->view, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                cell_u = col_u;
                cell_v = row_v;
                if (j == 0) {
                    cell_u += scroll_u;
                    cell_v += scroll_v;
                } else {
                    cell_u -= scroll_u;
                    cell_v -= scroll_v;
                }
                q.q.v[0].uv.u = (f32)cell_u / (f32)w->sph_tw;
                q.q.v[0].uv.v = (f32)cell_v / (f32)w->sph_th;
                q.q.v[1].uv.u = (f32)(cell_u + cell_du) / (f32)w->sph_tw;
                q.q.v[1].uv.v = (f32)cell_v / (f32)w->sph_th;
                q.q.v[2].uv.u = (f32)(cell_u + cell_du) / (f32)w->sph_tw;
                q.q.v[2].uv.v = (f32)(cell_v + cell_dv) / (f32)w->sph_th;
                q.q.v[3].uv.u = (f32)cell_u / (f32)w->sph_tw;
                q.q.v[3].uv.v = (f32)(cell_v + cell_dv) / (f32)w->sph_th;
                q.q.v[0].color.r = w->sph_cr[j];
                q.q.v[0].color.g = w->sph_cg[j];
                q.q.v[0].color.b = w->sph_cb[j];
                q.q.v[0].color.a = s->sph_alpha[j];
                q.q.v[1].color.r = w->sph_cr[j];
                q.q.v[1].color.g = w->sph_cg[j];
                q.q.v[1].color.b = w->sph_cb[j];
                q.q.v[1].color.a = s->sph_alpha[j];
                q.q.v[2].color.r = w->sph_cr[j];
                q.q.v[2].color.g = w->sph_cg[j];
                q.q.v[2].color.b = w->sph_cb[j];
                q.q.v[2].color.a = s->sph_alpha[j];
                q.q.v[3].color.r = w->sph_cr[j];
                q.q.v[3].color.g = w->sph_cg[j];
                q.q.v[3].color.b = w->sph_cb[j];
                q.q.v[3].color.a = s->sph_alpha[j];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
