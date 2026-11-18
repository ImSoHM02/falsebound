/*
 * fx_fnscreen_draw of the Ra effects (z164, z182; matrices at +0x288, grids at +0x468 / +0x6C0): always texture mode 0,
 * colours 80 70 60 (near edge) and FF C0 A0 (far edge).
 */
static void fx_fnscreen_draw_ra(void* unused, FxFnScreenDrawWork_ra* w, FxFnScreenScratch_ra* s)
{
    FxQuadT q;
    Vec pts[4];
    Vec corners[4];
    f32 depth[2];
    s32 i;
    s32 k;
    GfxOT* ot;

    ot = gfx_get_ot();
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            q.q.v[0].color.r = 0x80;
            q.q.v[0].color.g = 0x70;
            q.q.v[0].color.b = 0x60;
            q.q.v[0].color.a = s->alpha[i][0];
            q.q.v[1].color.r = 0x80;
            q.q.v[1].color.g = 0x70;
            q.q.v[1].color.b = 0x60;
            q.q.v[1].color.a = s->alpha[i][0];
            q.q.v[2].color.r = 0xFF;
            q.q.v[2].color.g = 0xC0;
            q.q.v[2].color.b = 0xA0;
            q.q.v[2].color.a = s->alpha[i][1];
            q.q.v[3].color.r = 0xFF;
            q.q.v[3].color.g = 0xC0;
            q.q.v[3].color.b = 0xA0;
            q.q.v[3].color.a = s->alpha[i][1];
            for (k = 0; k < 24; k++) {
                pts[0] = w->outer[0][k];
                pts[1] = w->outer[0][k + 1];
                pts[2] = w->outer[1][k + 1];
                pts[3] = w->outer[1][k];
                math_prim_to_view(pts, w->mtx[i], &q.q.hdr, depth);
                corners[0] = q.q.v[0].pos;
                corners[1] = q.q.v[1].pos;
                corners[2] = q.q.v[2].pos;
                corners[3] = q.q.v[3].pos;
                fx_quad_screen_uv(&q.q, corners, 1.0f);
                pts[0] = w->inner[0][k];
                pts[1] = w->inner[0][k + 1];
                pts[2] = w->inner[1][k + 1];
                pts[3] = w->inner[1][k];
                math_prim_to_view(pts, w->mtx[i], &q.q.hdr, depth);
                gfx_submit(&q.q.hdr, ot, 0);
            }
        }
    }
}
