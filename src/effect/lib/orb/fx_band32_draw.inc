/*
 * Draws the band of fx_band32_place: for each of the 32 rings, 16 quads between the lower edge (colour 1 and the
 * ring's lower alpha) and the upper edge (colour 2 and the upper alpha), each drawn twice with the texture scrolled
 * by two pairs of rates times the frame (scroll_u_a/scroll_v_a for the first pass, scroll_u_b/scroll_v_b for the
 * second, which takes the next row of the texture). The blend mode comes from the work's +0x6C (0: prim_set_blend_mode
 * mode 0, else 1).
 */
typedef struct FxBand32DrawWork {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x60 - 0x4];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 pad64[0x6C - 0x64];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x15C - 0x70];
    /* 0x15C */ f32 scroll_u_a;
    /* 0x160 */ f32 scroll_u_b;
    /* 0x164 */ f32 scroll_v_a;
    /* 0x168 */ f32 scroll_v_b;
    /* 0x16C */ s16 tw;
    /* 0x16E */ s16 th;
    /* 0x170 */ s16 du;
    /* 0x172 */ s16 dv;
    /* 0x174 */ u8 col_low[4];
    /* 0x178 */ u8 col_high[4];
} FxBand32DrawWork;

static void fx_band32_draw(FxOrbView* view3d, FxBand32DrawWork* w, FxBand32Scratch* s)
{
    FxQuadT quad;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    s16 u_base_a;
    s16 v_base_a;
    s16 v_base_b;
    s16 u_base_b;
    s16 du;
    s16 dv;
    s16 scroll_u;
    s16 scroll_v;

    ot = gfx_get_ot();
    du = w->du;
    dv = w->dv;
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&quad.q.hdr, w->tex, 0);
        quad.q.v[0].uv.u = 0.0f;
        quad.q.v[0].uv.v = 0.0f;
        quad.q.v[1].uv.u = 1.0f;
        quad.q.v[1].uv.v = 0.0f;
        quad.q.v[2].uv.u = 1.0f;
        quad.q.v[2].uv.v = 1.0f;
        quad.q.v[3].uv.u = 0.0f;
        quad.q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&quad.q.hdr, 0);
    } else {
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
    }
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    u_base_a = w->scroll_u_a * w->frame;
    v_base_a = w->scroll_v_a * w->frame;
    v_base_b = w->scroll_v_b * w->frame;
    u_base_b = w->scroll_u_b * w->frame;
    for (i = 0; i < 32; i++) {
        quad.q.v[0].color.r = w->col_low[0];
        quad.q.v[0].color.g = w->col_low[1];
        quad.q.v[0].color.b = w->col_low[2];
        quad.q.v[0].color.a = s->alpha[i][0];
        quad.q.v[1].color.r = w->col_low[0];
        quad.q.v[1].color.g = w->col_low[1];
        quad.q.v[1].color.b = w->col_low[2];
        quad.q.v[1].color.a = s->alpha[i][0];
        quad.q.v[2].color.r = w->col_high[0];
        quad.q.v[2].color.g = w->col_high[1];
        quad.q.v[2].color.b = w->col_high[2];
        quad.q.v[2].color.a = s->alpha[i][1];
        quad.q.v[3].color.r = w->col_high[0];
        quad.q.v[3].color.g = w->col_high[1];
        quad.q.v[3].color.b = w->col_high[2];
        quad.q.v[3].color.a = s->alpha[i][1];
        for (j = 0; j < 16; j++) {
            scroll_v = v_base_a + i * w->dv;
            scroll_u = u_base_a + j * w->du;
            quad.q.v[0].uv.u = (f32)scroll_u / (f32)w->tw;
            quad.q.v[0].uv.v = (f32)scroll_v / (f32)w->th;
            quad.q.v[1].uv.u = (f32)(scroll_u + du) / (f32)w->tw;
            quad.q.v[1].uv.v = (f32)scroll_v / (f32)w->th;
            quad.q.v[2].uv.u = (f32)(scroll_u + du) / (f32)w->tw;
            quad.q.v[2].uv.v = (f32)(scroll_v + dv) / (f32)w->th;
            quad.q.v[3].uv.u = (f32)scroll_u / (f32)w->tw;
            quad.q.v[3].uv.v = (f32)(scroll_v + dv) / (f32)w->th;
            pts[0] = s->pts[i][j][0];
            pts[1] = s->pts[i][j + 1][0];
            pts[2] = s->pts[i][j + 1][1];
            pts[3] = s->pts[i][j][1];
            math_prim_to_view(pts, view3d->view, &quad.q.hdr, depth);
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
            scroll_v = v_base_b + (i + 1) * w->dv;
            scroll_u = u_base_b + j * w->du;
            quad.q.v[0].uv.u = (f32)scroll_u / (f32)w->tw;
            quad.q.v[0].uv.v = (f32)scroll_v / (f32)w->th;
            quad.q.v[1].uv.u = (f32)(scroll_u + du) / (f32)w->tw;
            quad.q.v[1].uv.v = (f32)scroll_v / (f32)w->th;
            quad.q.v[2].uv.u = (f32)(scroll_u + du) / (f32)w->tw;
            quad.q.v[2].uv.v = (f32)(scroll_v + dv) / (f32)w->th;
            quad.q.v[3].uv.u = (f32)scroll_u / (f32)w->tw;
            quad.q.v[3].uv.v = (f32)(scroll_v + dv) / (f32)w->th;
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
