/*
 * Draws z121's 16 cylinders (fx_cyls16_place_r2; fx_cyls16_draw without the prim_set_flag_bits call): each of the 8
 * sides is a textured quad between two columns, the texture spread once round the cylinder, all four vertices in
 * cyl_col with the cylinder's alpha. Each quad is submitted twice, the second time at sort key 0.
 */
static void fx_vz121_cyls_draw(FxOrbView* view3d, FxVz121Work* w, FxVz121Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    f32 u_right;
    f32 u_left;

    ot = gfx_get_ot();
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[3], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    for (i = 0; i < 16; i++) {
        q.q.v[0].color.r = w->cyl_col[0];
        q.q.v[0].color.g = w->cyl_col[1];
        q.q.v[0].color.b = w->cyl_col[2];
        q.q.v[0].color.a = s->cyl_alpha[i];
        q.q.v[1].color.r = w->cyl_col[0];
        q.q.v[1].color.g = w->cyl_col[1];
        q.q.v[1].color.b = w->cyl_col[2];
        q.q.v[1].color.a = s->cyl_alpha[i];
        q.q.v[2].color.r = w->cyl_col[0];
        q.q.v[2].color.g = w->cyl_col[1];
        q.q.v[2].color.b = w->cyl_col[2];
        q.q.v[2].color.a = s->cyl_alpha[i];
        q.q.v[3].color.r = w->cyl_col[0];
        q.q.v[3].color.g = w->cyl_col[1];
        q.q.v[3].color.b = w->cyl_col[2];
        q.q.v[3].color.a = s->cyl_alpha[i];
        for (j = 0; j < 8; j++) {
            u_left = (f32)j / 8.0f;
            u_right = u_left;
            u_right += 0.125f;
            q.q.v[0].uv.u = u_left;
            q.q.v[0].uv.v = 0.0f;
            q.q.v[1].uv.u = u_right;
            q.q.v[1].uv.v = 0.0f;
            q.q.v[2].uv.u = u_right;
            q.q.v[2].uv.v = 0.95f;
            q.q.v[3].uv.u = u_left;
            q.q.v[3].uv.v = 0.95f;
            pts[0] = s->cyl[i][j][0];
            pts[1] = s->cyl[i][j + 1][0];
            pts[2] = s->cyl[i][j + 1][1];
            pts[3] = s->cyl[i][j][1];
            math_prim_to_view(pts, view3d->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            gfx_submit(&q.q.hdr, ot, 0);
        }
    }
}
