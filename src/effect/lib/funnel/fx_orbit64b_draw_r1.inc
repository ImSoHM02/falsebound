/* Same code as fx_orbit64b_draw, with other field offsets and constants. */
/*
 * The stream drawing of fx_orbit64_draw at the offsets of the b032 family (width width, odd frames 0.3 times
 * that, colour at +0x245C, alpha at +0x3160). The depth of every strip is the work area's depth.
 * Written like fx_orbit64c_draw: FxPrim1 projection slot, `/ 128.0f`, `view_out`/`depth_out` set at the top of the
 * segment loop.
 */
typedef struct FxOrbit64bDrawR1Work {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ f32 depth;
    /* 0x018 */ u8 pad18[0x28];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x25C4];
    /* 0x2608 */ f32 width;
    /* 0x260C */ u8 col[3];
} FxOrbit64bDrawR1Work;

typedef struct FxOrbit64bDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x1084];
    /* 0x1084 */ Vec pts[48][7];
    /* 0x2044 */ u8 pad2044[0x540];
    /* 0x2584 */ u8 alpha[48];
} FxOrbit64bDrawR1Scratch;

static void fx_orbit64b_draw_r1(FxWaveHost230* host, FxOrbit64bDrawR1Work* w, FxOrbit64bDrawR1Scratch* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space ends of the segment */
    Vec end_a;
    Vec end_b;
    f32 width;
    f32 v_top;
    f32 v_bot;
    Vec* view_out; /* out-parameter of the projections */
    f32* depth_out; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v_row;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    width = w->width;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    if (w->frame % 2 != 0) {
        width = 0.3f * w->width;
    }
    for (i = 0; i < 48; i++) {
        cr = w->col[0];
        cg = w->col[1];
        cb = w->col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 6; k++) {
            view_out = &dead.pos;
            depth_out = &seg_depth[1];
            q.v[0].uv.u = 0.0f;
            v_row = k * 0x20;
            v_top = (f32)v_row / 128.0f;
            v_bot = (f32)(v_row + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v_top;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->pts[i][k], host->view, view_out, &seg_depth[0]);
            seg_view[0] = *view_out;
            math_world_to_view(&s->pts[i][k + 1], host->view, view_out, depth_out);
            seg_view[1] = *view_out;
            end_b = seg_view[1];
            end_a = seg_view[0];
            fx_strip_quad(out, end_a, end_b, seg_depth, width, width);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * w->depth));
        }
    }
}
