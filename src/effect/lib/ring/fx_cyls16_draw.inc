/*
 * Draws the 16 cylinders of fx_cyls16_place: each of the 8 sides is a textured quad between two columns (bottom
 * and top point), the texture spread once round the cylinder (u in eighths, v from 0 to 0.95), all four vertices in
 * the work colour with the cylinder's alpha.
 */
typedef struct FxCyls16DrawWork {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ GameTexBuf* tex;
    /* 0x010 */ u8 pad10[0x280 - 0x10];
    /* 0x280 */ u8 col[3];
} FxCyls16DrawWork;

static void fx_cyls16_draw(FxOrbView* view3d, FxCyls16DrawWork* w, FxCyls16Scratch* s)
{
    FxQuadT quad;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    f32 u_right;
    f32 u_left;

    ot = gfx_get_ot();
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex, 0);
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
    for (i = 0; i < 16; i++) {
        quad.q.v[0].color.r = w->col[0];
        quad.q.v[0].color.g = w->col[1];
        quad.q.v[0].color.b = w->col[2];
        quad.q.v[0].color.a = s->alpha[i];
        quad.q.v[1].color.r = w->col[0];
        quad.q.v[1].color.g = w->col[1];
        quad.q.v[1].color.b = w->col[2];
        quad.q.v[1].color.a = s->alpha[i];
        quad.q.v[2].color.r = w->col[0];
        quad.q.v[2].color.g = w->col[1];
        quad.q.v[2].color.b = w->col[2];
        quad.q.v[2].color.a = s->alpha[i];
        quad.q.v[3].color.r = w->col[0];
        quad.q.v[3].color.g = w->col[1];
        quad.q.v[3].color.b = w->col[2];
        quad.q.v[3].color.a = s->alpha[i];
        for (j = 0; j < 8; j++) {
            u_left = (f32)j / 8.0f;
            u_right = u_left;
            u_right += 0.125f;
            quad.q.v[0].uv.u = u_left;
            quad.q.v[0].uv.v = 0.0f;
            quad.q.v[1].uv.u = u_right;
            quad.q.v[1].uv.v = 0.0f;
            quad.q.v[2].uv.u = u_right;
            quad.q.v[2].uv.v = 0.95f;
            quad.q.v[3].uv.u = u_left;
            quad.q.v[3].uv.v = 0.95f;
            pts[0] = s->pts[i][j][0];
            pts[1] = s->pts[i][j + 1][0];
            pts[2] = s->pts[i][j + 1][1];
            pts[3] = s->pts[i][j][1];
            math_prim_to_view(pts, view3d->view, &quad.q.hdr, depth);
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
