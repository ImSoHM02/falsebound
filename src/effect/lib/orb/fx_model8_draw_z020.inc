/* Copied from fx_model8_draw_r3 (z020: one texture call with the texture mode from k288c, the nearest depth kept). */
/*
 * Draws the eight model shells of a model-chain effect (fx_model8_mtx built the matrices): for every model
 * whose progress is in (0, 0x4000) 24 quads, each taking its texture coordinates from the screen copy at the
 * outer grid (fx_quad_screen_uv) and its geometry from the inner grid, in the model's matrix, tinted with
 * the two shell colours. The depth of every quad is the work area's depth. z020 keeps the smallest depth of the inner
 * grid in near_depth.
 */
typedef struct FxModel8DrawR3Z020Work {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ GameTexBuf* tex;
    /* 0x044 */ u8 pad44[0x18];
    /* 0x05C */ f32 depth;
    /* 0x060 */ u8 pad60[0xEC];
    /* 0x14C */ f32 near_depth;
    /* 0x150 */ u8 pad150[0x273C];
    /* 0x288C */ s32 tex_mode;
    /* 0x2890 */ Mtx mtx[8];
    /* 0x2A10 */ u8 pad2A10[0x60];
    /* 0x2A70 */ Vec inner[2][25];
    /* 0x2CC8 */ Vec outer[2][25];
    /* 0x2F20 */ s32 prog[8];
    /* 0x2F40 */ u8 pad2F40[0x4];
    /* 0x2F44 */ u8 col[3][2];
} FxModel8DrawR3Z020Work;

typedef struct FxModel8DrawR3Z020Scratch {
    /* 0x000 */ u8 pad0[0x3F50];
    /* 0x3F50 */ u8 alpha[8][2];
} FxModel8DrawR3Z020Scratch;

static void fx_model8_draw_z020(void* unused, FxModel8DrawR3Z020Work* w, FxModel8DrawR3Z020Scratch* s)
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
    fx_quad_texture(&quad.q, w->tex, 8, 0, w->tex_mode, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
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
                fx_quad_screen_uv(&quad.q, screen_pts, 1.0f);
                pts[0] = w->inner[0][k];
                pts[1] = w->inner[0][k + 1];
                pts[2] = w->inner[1][k + 1];
                pts[3] = w->inner[1][k];
                math_prim_to_view(pts, w->mtx[i], &quad.q.hdr, depth);
                if (depth[0] < w->near_depth) {
                    w->near_depth = depth[0];
                }
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * w->depth));
            }
        }
    }
}
