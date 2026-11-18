/*
 * fx_orbit64_draw of the Ra effects (z164, z182): fixed strip widths (RA_OD_W0, RA_OD_W1 on odd frames; z164's 2 and
 * 0.6 by default) and colour FF C0 80.
 */
#ifndef RA_OD_W0
#define RA_OD_W0 2.0f
#define RA_OD_W1 0.6f
#endif

static void fx_orbit64_draw_ra(FxWaveHost230* host, FxOrbit64DrawWork_ra* w, FxOrbit64Scratch_ra* s)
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
    width = RA_OD_W0;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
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
        width = RA_OD_W1;
    }
    for (i = 0; i < 64; i++) {
        cr = 0xFF;
        cg = 0xC0;
        cb = 0x80;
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
            math_world_to_view(&s->pts[i][k], host->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            math_world_to_view(&s->pts[i][k + 1], host->view, &dead.pos, &seg_depth[1]);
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
