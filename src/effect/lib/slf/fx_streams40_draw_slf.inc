/*
 * fx_streams32_draw for the 40 strands of the Slifer effects (z163, z181): 15 strips through 16 points, each strand in
 * the frame of beam (laps % 2) towards target (i % target count).
 */
static void fx_streams40_draw_slf(FxOrb64Ctl* ctl, FxSlfStrandsWork* w, FxSlfStrandsScratch* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    FxProjSlot tmpx;
    Vec out[4];
    Vec prev[4];
    Vec a;
    Vec b;
    MtxPtr mt;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    s16 off;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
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
        off = 0;
        q.color.r = w->col_i[0];
        mt = w->mtx[w->laps_i[i] % 2][FX_MOD(i, ctl->nb)];
        q.color.g = w->col_i[1];
        q.color.b = w->col_i[2];
        q.color.a = s->alpha_i[i];
        for (k = 0; k < 15; k++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            u0 = (f32)off * 0.0078125f;
            u1 = (f32)(off + 0x20) * 0.0078125f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts_i[i][k], mt, &tmpx.pos, &zr[0]);
            a = tmpx.pos;
            math_world_to_view(&s->pts_i[i][k + 1], mt, &tmpx.pos, &zr[1]);
            b = tmpx.pos;
            if (k == 0) {
                fx_strip_quad(out, a, b, zr, 0.0f, w->width_i);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else if (k + 1 == 15) {
                fx_strip_quad(out, a, b, zr, w->width_i, 0.0f);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, a, b, zr, w->width_i, w->width_i);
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
            off += 0x20;
        }
    }
}
