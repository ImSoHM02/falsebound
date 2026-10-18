/* Retargeted from fx_model8_draw (same code at other offsets and constants). */
/*
 * Draws the eight model shells of a model-chain effect (fx_model8_mtx built the matrices): for every model
 * whose progress is in (0, 0x4000) 24 quads, each taking its texture coordinates from the screen copy at the
 * outer grid (fx_quad_screen_uv) and its geometry from the inner grid, in the model's matrix, tinted with
 * the two shell colours. The depth of every quad is the work area's k14.
 */
typedef struct FxModel8DrawWork_fxmodel8drawr2 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x4C];
    /* 0x054 */ f32 k14;
    /* 0x058 */ u8 pad58[0x2B98];
    /* 0x2BF0 */ s32 k2460;
    /* 0x2BF4 */ Mtx mtx[8];
    /* 0x2D74 */ u8 pad2D74[0x60];
    /* 0x2DD4 */ Vec inner[2][25];
    /* 0x302C */ Vec outer[2][25];
    /* 0x3284 */ s32 prog[8];
    /* 0x32A4 */ u8 pad32A4[0x4];
    /* 0x32A8 */ u8 col[3][2];
} FxModel8DrawWork_fxmodel8drawr2;

typedef struct FxModel8Scratch_fxmodel8drawr2 {
    /* 0x000 */ u8 pad0[0x2A74];
    /* 0x2A74 */ u8 alpha[8][2];
} FxModel8Scratch_fxmodel8drawr2;

static void fx_model8_draw_r2(void* unused, FxModel8DrawWork_fxmodel8drawr2* w, FxModel8Scratch_fxmodel8drawr2* s)
{
    FxQuadT q;
    Vec pts[4];
    Vec p[4];
    f32 depth[2];
    s32 i;
    s32 k;
    GfxOT* ot;

    ot = fn_800A1998();
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    if (w->k2460 == 0) {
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
                p[0] = q.q.v[0].pos;
                p[1] = q.q.v[1].pos;
                p[2] = q.q.v[2].pos;
                p[3] = q.q.v[3].pos;
                fx_quad_screen_uv(&q.q, p, 1.0f);
                pts[0] = w->inner[0][k];
                pts[1] = w->inner[0][k + 1];
                pts[2] = w->inner[1][k + 1];
                pts[3] = w->inner[1][k];
                math_prim_to_view(pts, w->mtx[i], &q.q.hdr, depth);
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->k14));
            }
        }
    }
}
