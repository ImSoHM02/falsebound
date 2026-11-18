/* Same code as fx_orbit64_draw, with other field offsets and constants. */
/*
 * Draws the 64 orbiting streams of a funnel (fx_orbit64_place): every stream is six textured strips between
 * its seven points (fx_strip_quad, one width width, 0.3 times that on odd frames), the texture scrolling along
 * the stream by a quarter per segment, in the stream colour with the stream's alpha.
 */
typedef struct FxOrbit64DrawR2R5Work {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x28];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x5C];
    /* 0x09C */ Mtx view;
    /* 0x0CC */ u8 padCC[0xA7C];
    /* 0xB48 */ f32 width;
    /* 0xB4C */ u8 col[3];
} FxOrbit64DrawR2R5Work;

typedef struct FxOrbit64DrawR2R5Scratch {
    /* 0x000 */ u8 pad0[0x42C];
    /* 0x42C */ Vec pts[40][7];
    /* 0x114C */ u8 pad114C[0x460];
    /* 0x15AC */ u8 alpha[40];
} FxOrbit64DrawR2R5Scratch;

static void fx_orbit64_draw_r5(FxWaveHost230* host, FxOrbit64DrawR2R5Work* w, FxOrbit64DrawR2R5Scratch* s)
{
    FxQuad1C q;
    GfxOT* ot;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 width;
    f32 v_top;
    f32 v_bot;
    s32 i;
    s32 k;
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
    for (i = 0; i < 40; i++) {
        cr = w->col[0];
        cg = w->col[1];
        cb = w->col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 6; k++) {
            q.v[0].uv.u = 0.0f;
            v_top = (f32)(s16)(k * 0x20) / 128.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            v_bot = (f32)((s16)(k * 0x20) + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.v = v_top;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->pts[i][k], w->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            math_world_to_view(&s->pts[i][k + 1], w->view, &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width, width);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}
