/*
 * Draws the helix of fx_helix64_place while its progress (prog) is above 0: the helix origin is moved to view
 * space and every one of the 64 points becomes a textured strip from the origin to the point (fx_strip_quad,
 * widths ka / kb of the scratch), the colour running from colour A (with the helix alpha) at the origin to
 * colour B (alpha 0) at the point. (The scr80 family's copy: every quad is
 * sorted with key 0; otherwise the body of fx_helix64_draw, with its FxPrim1 projection slot and the
 * vp/zp pointer locals.)
 */
typedef struct FxScr80HelixDrawWork {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ u8 pad18[0x90 - 0x18];
    /* 0x90 */ s32 prog;
    /* 0x94 */ u8 pad94[0xC0 - 0x94];
    /* 0xC0 */ u8 ca[3];
    /* 0xC3 */ u8 cb[3];
} FxScr80HelixDrawWork;

static void fx_scr80_helix_draw(FxWaveHost230* host, FxScr80HelixDrawWork* w, FxHelix64Scratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space ends: origin, point */
    Vec end_a;
    Vec end_b;
    f32 width_a;
    f32 width_b;
    Vec* view_out; /* out-parameter of the origin's projection */
    f32* depth_out; /* depth out of the points' projections */
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tail_r;
    u8 tail_g;
    u8 tail_b;
    u8 tail_a;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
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
    view_out = &dead.pos;
    depth_out = &seg_depth[1];
    if (w->prog > 0) {
        width_a = s->width_a;
        width_b = s->width_b;
        math_world_to_view(&s->org[0], host->view, view_out, &seg_depth[0]);
        seg_view[0] = dead.pos;
        for (k = 0; k < 64; k++) {
            cr = w->ca[0];
            cg = w->ca[1];
            cb = w->ca[2];
            ca = s->alpha;
            tail_r = w->cb[0];
            tail_g = w->cb[1];
            tail_b = w->cb[2];
            tail_a = 0;
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            q.q.v[2].color.r = tail_r;
            q.q.v[2].color.g = tail_g;
            q.q.v[2].color.b = tail_b;
            q.q.v[2].color.a = tail_a;
            q.q.v[3].color.r = tail_r;
            q.q.v[3].color.g = tail_g;
            q.q.v[3].color.b = tail_b;
            q.q.v[3].color.a = tail_a;
            math_world_to_view(&s->pts[0][k], host->view, &dead.pos, depth_out);
            seg_view[1] = dead.pos;
            end_b = seg_view[1];
            end_a = seg_view[0];
            fx_strip_quad(out, end_a, end_b, seg_depth, width_a, width_b);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, 0);
        }
    }
}
