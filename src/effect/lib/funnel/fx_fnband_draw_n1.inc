/* Same code as fx_fnband_draw, with other field offsets and constants. */
/*
 * Draws the mesh of a funnel (fx_funnel_mesh placed the 9 x 9 grid) as 8 x 8 textured quads, scrolled with the
 * frame counter, coloured from colour 1 (row above) to colour 2. Every quad is drawn twice, the second time with
 * the texture mirrored. The view matrix is the one kept in the work area (+0x14); the depth[0] is pushed back by 10.
 */
typedef struct FxFnbandDrawN1Work {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0xC];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x94];
    /* 0x0E8 */ s16 su;
    /* 0x0EA */ s16 sv;
    /* 0x0EC */ s16 tw;
    /* 0x0EE */ s16 th;
    /* 0x0F0 */ s16 du;
    /* 0x0F2 */ s16 dv;
    /* 0x0F4 */ u8 top_color[4];
    /* 0x0F8 */ u8 bottom_color[4];
} FxFnbandDrawN1Work;

typedef struct FxFnbandDrawN1Scratch {
    /* 0x000 */ u8 pad0[0xF6C];
    /* 0xF6C */ Vec grid[9][9];
} FxFnbandDrawN1Scratch;

static void fx_fnband_draw_n1(void* unused, FxFnbandDrawN1Work* w, FxFnbandDrawN1Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 scroll_u;
    s16 scroll_v;
    s16 cell_u;
    s16 cell_v;
    s16 u_pos;
    s16 v_pos;
    s16 v_pos2;

    ot = gfx_get_ot();
    scroll_u = w->su * w->frame;
    scroll_v = w->sv * w->frame;
    cell_u = w->du;
    cell_v = w->dv;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    q.q.v[0].color.r = w->top_color[0];
    q.q.v[0].color.g = w->top_color[1];
    q.q.v[0].color.b = w->top_color[2];
    q.q.v[0].color.a = w->top_color[3];
    q.q.v[1].color.r = w->top_color[0];
    q.q.v[1].color.g = w->top_color[1];
    q.q.v[1].color.b = w->top_color[2];
    q.q.v[1].color.a = w->top_color[3];
    q.q.v[2].color.r = w->bottom_color[0];
    q.q.v[2].color.g = w->bottom_color[1];
    q.q.v[2].color.b = w->bottom_color[2];
    q.q.v[2].color.a = w->bottom_color[3];
    q.q.v[3].color.r = w->bottom_color[0];
    q.q.v[3].color.g = w->bottom_color[1];
    q.q.v[3].color.b = w->bottom_color[2];
    q.q.v[3].color.a = w->bottom_color[3];
    for (j = 0; j < 8; j++) {
        v_pos = j * w->dv - scroll_v;
        v_pos2 = (j + 1) * w->dv - scroll_v;
        for (k = 0; k < 8; k++) {
            u_pos = scroll_u + k * w->du;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[1].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[2].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(v_pos + cell_v) / (f32)w->th;
            pts[0] = s->grid[j][k];
            pts[1] = s->grid[j][k + 1];
            pts[2] = s->grid[j + 1][k + 1];
            pts[3] = s->grid[j + 1][k];
            math_prim_to_view(pts, w->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            u_pos = k * w->du - scroll_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[1].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[2].uv.u = (f32)(u_pos + cell_u) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(v_pos2 + cell_v) / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(v_pos2 + cell_v) / (f32)w->th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
