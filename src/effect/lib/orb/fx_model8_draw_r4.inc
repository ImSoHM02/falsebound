/*
 * The model shells of b009's model-chain effect (see fx_model8_draw): one pass only, over the outer grid, with
 * the quads' texture window taken from the screen copy at 0.6 of the full scale. The depth key of every quad is 0.
 * The work area is the one fx_model8_mtx_r1 builds (matrices at +0x2198, progress at +0x25D0).
 */
typedef struct FxModel8DrawR4Work {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ GameTexBuf* tex;
    /* 0x0008 */ u8 pad8[0x2198 - 0x8];
    /* 0x2198 */ Mtx mtx[8];
    /* 0x2318 */ u8 pad2318[0x2378 - 0x2318];
    /* 0x2378 */ Vec outer[2][25];
    /* 0x25D0 */ s32 prog[8];
    /* 0x25F0 */ u8 pad25f0[4];
    /* 0x25F4 */ u8 col[3][2];
} FxModel8DrawR4Work;

static void fx_model8_draw_r4(void* unused, FxModel8DrawR4Work* w, FxModel8MtxR8Scratch* s)
{
    FxQuadT quad;
    Vec pts[4];
    Vec screen_pts[4];
    f32 depth[2];
    s32 i;
    s32 k;
    GfxOT* ot;

    ot = gfx_get_ot();
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    fx_quad_texture(&quad.q, w->tex, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            quad.q.v[0].color.r = w->col[0][0];
            quad.q.v[0].color.g = w->col[1][0];
            quad.q.v[0].color.b = w->col[2][0];
            quad.q.v[0].color.a = s->alpha[i][0];
            quad.q.v[1].color.r = w->col[0][0];
            quad.q.v[1].color.g = w->col[1][0];
            quad.q.v[1].color.b = w->col[2][0];
            quad.q.v[1].color.a = s->alpha[i][0];
            quad.q.v[2].color.r = w->col[0][1];
            quad.q.v[2].color.g = w->col[1][1];
            quad.q.v[2].color.b = w->col[2][1];
            quad.q.v[2].color.a = s->alpha[i][1];
            quad.q.v[3].color.r = w->col[0][1];
            quad.q.v[3].color.g = w->col[1][1];
            quad.q.v[3].color.b = w->col[2][1];
            quad.q.v[3].color.a = s->alpha[i][1];
            for (k = 0; k < 24; k++) {
                pts[0] = w->outer[0][k];
                pts[1] = w->outer[0][k + 1];
                pts[2] = w->outer[1][k + 1];
                pts[3] = w->outer[1][k];
                math_prim_to_view(pts, w->mtx[i], &quad.q.hdr, depth);
                screen_pts[0] = quad.q.v[0].pos;
                screen_pts[1] = quad.q.v[1].pos;
                screen_pts[2] = quad.q.v[2].pos;
                screen_pts[3] = quad.q.v[3].pos;
                fx_quad_screen_uv(&quad.q, screen_pts, 0.6f);
                quad.q.v[0].pos = screen_pts[0];
                quad.q.v[1].pos = screen_pts[1];
                quad.q.v[2].pos = screen_pts[2];
                quad.q.v[3].pos = screen_pts[3];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        }
    }
}
