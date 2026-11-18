/* Same code as fx_fnscreen_draw, with other field offsets and constants. */
/*
 * Draws the eight model shells of a funnel (fx_funnel_orbs placed the sparks, fx_model matrices built by the
 * builder): like fx_model8_draw with the grids at +0x4BC / +0x714 and the matrices at +0x2DC. Every quad is
 * drawn at depth 0.
 */
typedef struct FxFnscreenDrawR2Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x24D8];
    /* 0x24E0 */ s32 flag;
    /* 0x24E4 */ Mtx mtx[8];
    /* 0x2664 */ u8 pad2664[0x60];
    /* 0x26C4 */ Vec inner[2][25];
    /* 0x291C */ Vec outer[2][25];
    /* 0x2B74 */ s32 prog[8];
    /* 0x2B94 */ u8 pad2B94[0x4];
    /* 0x2B98 */ u8 col[3][2];
} FxFnscreenDrawR2Work;

typedef struct FxFnscreenDrawR2Scratch {
    /* 0x000 */ u8 pad0[0x42B0];
    /* 0x42B0 */ u8 alpha[8][2];
} FxFnscreenDrawR2Scratch;

static void fx_fnscreen_draw_r2(void* unused, FxFnscreenDrawR2Work* w, FxFnscreenDrawR2Scratch* s)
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
    if (w->flag == 0) {
        fx_quad_texture(&q.q, w->tex, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&q.q, w->tex, 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            q.q.v[0].color.r = w->col[0][0];
            q.q.v[0].color.g = w->col[1][0];
            q.q.v[0].color.b = w->col[2][0];
            q.q.v[0].color.a = s->alpha[i][0];
            q.q.v[1].color.r = w->col[0][0];
            q.q.v[1].color.g = w->col[1][0];
            q.q.v[1].color.b = w->col[2][0];
            q.q.v[1].color.a = s->alpha[i][0];
            q.q.v[2].color.r = w->col[0][1];
            q.q.v[2].color.g = w->col[1][1];
            q.q.v[2].color.b = w->col[2][1];
            q.q.v[2].color.a = s->alpha[i][1];
            q.q.v[3].color.r = w->col[0][1];
            q.q.v[3].color.g = w->col[1][1];
            q.q.v[3].color.b = w->col[2][1];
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
