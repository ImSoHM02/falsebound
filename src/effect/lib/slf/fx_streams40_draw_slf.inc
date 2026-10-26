/*
 * fx_streams32_draw for the 40 strands of the Slifer effects (z163, z181): 15 strips through 16 points, each strand in
 * the frame of beam (laps % 2) towards target (i % target count).
 */
static void fx_streams40_draw_slf(FxOrb64Ctl* ctl, FxSlfStrandsWork* w, FxSlfStrandsScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    Vec prev[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec pe[2]; /* view-space ends of the segment */
    f32 zr[2];
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    s16 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 lap; /* the beam */

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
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
    for (i = 0; i < 40; i++) {
        lap = w->laps_i[i] % 2;
        cr = w->col_i[0];
        cg = w->col_i[1];
        cb = w->col_i[2];
        ca = s->alpha_i[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 15; k++) {
            vp = &dead.pos;
            zp = &zr[1];
            q.v[0].uv.u = 0.0f;
            v = k * 0x20;
            u0 = (f32)v / 128.0f;
            u1 = (f32)(v + 0x20) / 128.0f;
            q.v[0].uv.v = u0;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = u0;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = u1;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts_i[i][k], w->mtx[lap][FX_MOD(i, ctl->nb)], vp, &zr[0]);
            pe[0] = *vp;
            math_world_to_view(&s->pts_i[i][k + 1], w->mtx[lap][FX_MOD(i, ctl->nb)], vp, zp);
            pe[1] = *vp;
            if (k == 0) {
                fx_strip_quad(out, pe[0], pe[1], zr, 0.0f, w->width_i);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else if (k + 1 == 15) {
                fx_strip_quad(out, pe[0], pe[1], zr, w->width_i, 0.0f);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, pe[0], pe[1], zr, w->width_i, w->width_i);
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
