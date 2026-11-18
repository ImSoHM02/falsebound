/* Same code as fx_scr80_orbit_draw, with other field offsets and constants. */
/*
 * The stream drawing of fx_orbit64b_draw for the scr80 family (fx_orbit64b_place_r2): 80 streams of 8 segments,
 * width at +0x24D8 (odd frames 0.3 times that), colour at +0x24DC, alpha at +0x4260 of the scratch. Every strip is
 * sorted with key 0.
 * Body in the fx_orbit64b_draw / fx_orbit64c_draw form.
 */
typedef struct FxScr80OrbitDrawZ020Work {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ GameTexBuf* tex;
    /* 0x050 */ u8 pad50[0xF4];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x273C];
    /* 0x2884 */ f32 width;
    /* 0x2888 */ u8 col[3];
} FxScr80OrbitDrawZ020Work;

typedef struct FxOrbit64bPlaceR2Scr80Scratch {
    /* 0x000 */ u8 pad0[0x2D30];
    /* 0x2D30 */ Vec pts[32][9];
    /* 0x3AB0 */ u8 pad3AB0[0x480];
    /* 0x3F30 */ u8 alpha[32];
} FxOrbit64bPlaceR2Scr80Scratch;

static void fx_scr80_orbit_draw_z020(FxWaveHost230* host, FxScr80OrbitDrawZ020Work* w, FxOrbit64bPlaceR2Scr80Scratch* s)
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
    for (i = 0; i < 32; i++) {
        cr = w->col[0];
        cg = w->col[1];
        cb = w->col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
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
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
