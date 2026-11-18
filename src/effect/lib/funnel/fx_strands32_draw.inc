/*
 * Draws the 32 strands of the b008 family's closing effect: every strand is 9 points (eight textured strips), the
 * strip widths taper to zero at both ends (width `width` in between), the strand colour is the work colour with the
 * strand's own alpha, the texture runs 32 texels down each strip. The middle strips start at the previous strip's
 * far corners (prev[3], prev[2]) so the strand has no seams. The last strip does not (the original reads its own
 * out[0], out[1] there).
 */
typedef struct FxStrands32DrawWork {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x644 - 0xC];
    /* 0x644 */ Mtx view;
    /* 0x674 */ u8 pad674[0x79C - 0x674];
    /* 0x79C */ f32 width;
    /* 0x7A0 */ u8 col[3];
} FxStrands32DrawWork;

static void fx_strands32_draw(void* unused, FxStrands32DrawWork* w, FxStrands32Scratch* s)
{
    FxQuad1C q;
    Vec out[4];
    Vec prev[4];
    FxPrim1 dead;
    Vec seg_view[2];
    f32 seg_depth[2];
    GfxOT* ot;
    f32 v_top;
    f32 v_bot;
    s16 v_row;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 i;
    s32 k;

    ot = gfx_get_ot();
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
            math_world_to_view(&s->pts[i][k], w->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            math_world_to_view(&s->pts[i][k + 1], w->view, &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            if (k == 0) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, 0.0f, w->width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else if (k + 1 == 8) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, w->width, 0.0f);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, w->width, w->width);
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}
