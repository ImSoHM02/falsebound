/*
 * Draws the 32 streams I of a stream burst (placed by fx_streams32_place) as ribbons through their 11 points, in
 * the frame of the beam end the stream belongs to (seg_i): ten textured strips (fx_strip_quad between neighbouring
 * points, the texture v runs down the stream by 32/128 per segment). The ribbon tapers to a point at both ends; the
 * quad of a middle segment starts on the far edge of the previous one so that the strips join. The colour is the
 * set's, the alpha the stream's, the sort depth 4 times the depth of the strip's first point.
 */
static void fx_streams32_draw(void* unused, FxStreamsWork* w, FxStreamsScratch* s)
{
    FxQuad1C quad;
    Vec out[4];
    Vec prev[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec pe[2]; /* view-space ends of the segment */
    f32 depth[2];
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    s16 u_px;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 seg; /* the stream's matrix */

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[2], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 32; i++) {
        seg = s->seg_i[i];
        cr = w->col_i[0];
        cg = w->col_i[1];
        cb = w->col_i[2];
        ca = s->alpha_i[i];
        quad.color.r = cr;
        quad.color.g = cg;
        quad.color.b = cb;
        quad.color.a = ca;
        for (k = 0; k < 10; k++) {
            vp = &dead.pos;
            zp = &depth[1];
            quad.v[0].uv.u = 0.0f;
            u_px = k * 0x20;
            u0 = (f32)u_px / 128.0f;
            u1 = (f32)(u_px + 0x20) / 128.0f;
            quad.v[0].uv.v = u0;
            quad.v[1].uv.u = 1.0f;
            quad.v[1].uv.v = u0;
            quad.v[2].uv.u = 1.0f;
            quad.v[2].uv.v = u1;
            quad.v[3].uv.u = 0.0f;
            quad.v[3].uv.v = u1;
            math_world_to_view(&s->pts_i[i][k], w->mat[seg], vp, &depth[0]);
            pe[0] = *vp;
            math_world_to_view(&s->pts_i[i][k + 1], w->mat[seg], vp, zp);
            pe[1] = *vp;
            if (k == 0) {
                fx_strip_quad(out, pe[0], pe[1], depth, 0.0f, w->width_i);
                quad.v[0].pos = out[0];
                quad.v[1].pos = out[1];
                quad.v[2].pos = out[2];
                quad.v[3].pos = out[3];
            } else if (k + 1 == 10) {
                fx_strip_quad(out, pe[0], pe[1], depth, w->width_i, 0.0f);
                quad.v[0].pos = out[0];
                quad.v[1].pos = out[1];
                quad.v[2].pos = out[2];
                quad.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, pe[0], pe[1], depth, w->width_i, w->width_i);
                quad.v[0].pos = prev[3];
                quad.v[1].pos = prev[2];
                quad.v[2].pos = out[2];
                quad.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
