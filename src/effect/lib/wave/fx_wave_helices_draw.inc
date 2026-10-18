/*
 * Draws the 16 helices of the wave field (fx_wave_helices built their 32 points each) whose progress n16 is
 * in (0, 0x4000): the helix position is moved to view space, and every one of its points becomes a textured
 * strip from the helix position to the point (fx_strip_quad, widths wa16/wb16 of the helix), the colour
 * running from the helix colour A (with the helix alpha) at the position to colour B (alpha 0) at the point.
 */
static void fx_wave_helices_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s)
{
    f32 zr[2];
    Vec vp;
    Vec pc;
    FxProjSlot tmpx;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    FxQuadT q;
    GfxPrim dead;
    s32 e;
    s32 k;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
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
    for (e = 0; e < 16; e++) {
        if (w->n16[e] > 0 && w->n16[e] < 0x4000) {
            math_world_to_view(&w->pos5d0[e], host->view, &tmpx.pos, &zr[0]);
            vp = tmpx.pos;
            pc = vp;
            for (k = 0; k < 32; k++) {
                cr = w->hela_r[e];
                cg = w->hela_g[e];
                cb = w->hela_b[e];
                ca = s->helix_alpha[e];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                cr = w->hela_r[e];
                cg = w->hela_g[e];
                cb = w->hela_b[e];
                ca = s->helix_alpha[e];
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                cr = w->helb_r[e];
                cg = w->helb_g[e];
                cb = w->helb_b[e];
                ca = 0;
                q.q.v[2].color.r = cr;
                q.q.v[2].color.g = cg;
                q.q.v[2].color.b = cb;
                q.q.v[2].color.a = ca;
                cr = w->helb_r[e];
                cg = w->helb_g[e];
                cb = w->helb_b[e];
                ca = 0;
                q.q.v[3].color.r = cr;
                q.q.v[3].color.g = cg;
                q.q.v[3].color.b = cb;
                q.q.v[3].color.a = ca;
                math_world_to_view(&s->helix[e][k], host->view, &tmpx.pos, &zr[1]);
                cur = tmpx.pos;
                b = tmpx.pos;
                a = vp;
                fx_strip_quad(out, a, b, zr, w->wa16[e], w->wb16[e]);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
            }
        }
    }
}
