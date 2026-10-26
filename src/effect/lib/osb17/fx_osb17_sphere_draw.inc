/*
 * Draws the sphere of fx_osb17_sphere_place (z269, fn_43_2CB4): 16 x 16 textured quads, each drawn twice with the two
 * colour sets. Each quad shows one cell of an nu x nv grid over the texture window; the first pass scrolls the cell
 * by 4 texels a frame forward in u and v, the second backward (wrapping at the window size).
 */
static void fx_osb17_sphere_draw(FxWaveHost230* host, FxOsb17Work* w, FxOsb17Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s32 frame;
    s32 tw;
    s32 th;
    s16 u0;
    s16 v0;
    s16 du;
    s16 dv;
    s32 fu;
    s32 fv;
    s32 blend;
    s32 i;
    s32 c;
    s32 j;
    s16 vr;
    s16 ur;
    s16 a;
    s16 b;

    ot = gfx_get_ot();
    frame = w->frame;
    tw = w->sph_tw;
    th = w->sph_th;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    fu = FX_MOD(frame * 4, tw);
    du = FX_DIV(tw, w->sph_nu);
    u0 = w->sph_u0;
    fv = FX_MOD(frame * 4, th);
    v0 = w->sph_v0;
    dv = FX_DIV(th, w->sph_nv);
    prim_set_mtx(&q.q.hdr, 1);
    blend = w->sph_blend;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.q.hdr, blend);
    }
    for (i = 0; i < 16; i++) {
        vr = v0 + FX_DIV(w->sph_th * i, w->sph_nv);
        for (c = 0; c < 16; c++) {
            ur = u0 + FX_DIV(w->sph_tw * c, w->sph_nu);
            pts[0] = s->sph[i][c];
            pts[1] = s->sph[i][c + 1];
            pts[2] = s->sph[i + 1][c + 1];
            pts[3] = s->sph[i + 1][c];
            math_prim_to_view(pts, host->view, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                a = ur;
                b = vr;
                if (j == 0) {
                    a += fu;
                    b += fv;
                } else {
                    a -= fu;
                    b -= fv;
                }
                q.q.v[0].uv.u = (f32)a / (f32)w->sph_tw;
                q.q.v[0].uv.v = (f32)b / (f32)w->sph_th;
                q.q.v[1].uv.u = (f32)(a + du) / (f32)w->sph_tw;
                q.q.v[1].uv.v = (f32)b / (f32)w->sph_th;
                q.q.v[2].uv.u = (f32)(a + du) / (f32)w->sph_tw;
                q.q.v[2].uv.v = (f32)(b + dv) / (f32)w->sph_th;
                q.q.v[3].uv.u = (f32)a / (f32)w->sph_tw;
                q.q.v[3].uv.v = (f32)(b + dv) / (f32)w->sph_th;
                q.q.v[0].color.r = w->sph_cr[j];
                q.q.v[0].color.g = w->sph_cg[j];
                q.q.v[0].color.b = w->sph_cb[j];
                q.q.v[0].color.a = s->sph_alpha[j];
                q.q.v[1].color.r = w->sph_cr[j];
                q.q.v[1].color.g = w->sph_cg[j];
                q.q.v[1].color.b = w->sph_cb[j];
                q.q.v[1].color.a = s->sph_alpha[j];
                q.q.v[2].color.r = w->sph_cr[j];
                q.q.v[2].color.g = w->sph_cg[j];
                q.q.v[2].color.b = w->sph_cb[j];
                q.q.v[2].color.a = s->sph_alpha[j];
                q.q.v[3].color.r = w->sph_cr[j];
                q.q.v[3].color.g = w->sph_cg[j];
                q.q.v[3].color.b = w->sph_cb[j];
                q.q.v[3].color.a = s->sph_alpha[j];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
