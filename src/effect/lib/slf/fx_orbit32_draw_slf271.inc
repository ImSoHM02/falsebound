/*
 * Draws the 32 streams of effect z271 (fx_orbit32_place_slf271) once around every target point (the stream points are
 * relative): four strips per stream and target, width and colour from the work area.
 */
static void fx_orbit32_draw_slf271(FxOrb64Ctl* host, FxSlf271OrbitWork* w, FxSlf271OrbitScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec* view_out;
    f32* depth_out;
    GfxOT* ot;
    f32 v_top;
    f32 v_bot;
    s16 off;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 i;
    s32 tgt;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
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
        for (tgt = 0; tgt < host->nb; tgt++) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (k = 0; k < 6; k++) {
                off = k * 0x20;
                PSVECAdd(&w->path[tgt], &s->pts[i][k], &seg_view[0]);
                PSVECAdd(&w->path[tgt], &s->pts[i][k + 1], &seg_view[1]);
                q.v[0].uv.u = 0.0f;
                v_top = (f32)off / 128.0f;
                v_bot = (f32)(off + 0x20) / 128.0f;
                q.v[0].uv.v = v_top;
                q.v[1].uv.u = 1.0f;
                q.v[1].uv.v = v_top;
                q.v[2].uv.u = 1.0f;
                q.v[2].uv.v = v_bot;
                q.v[3].uv.u = 0.0f;
                q.v[3].uv.v = v_bot;
                view_out = &dead.pos;
                depth_out = &seg_depth[1];
                math_world_to_view(&seg_view[0], host->view, view_out, &seg_depth[0]);
                seg_view[0] = *view_out;
                math_world_to_view(&seg_view[1], host->view, view_out, depth_out);
                seg_view[1] = *view_out;
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, w->width, w->width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}
