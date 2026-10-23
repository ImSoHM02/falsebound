/*
 * Draws the wall of the healing aura (z273, fn_46_1A4C): 2 rows of 16 textured quads standing on the ring of
 * fx_heal_wall_place (the row heights from the scratch), each drawn twice with the wall's two colours (two bands of the
 * texture, the second shifted by 4 texels and scrolling the other way, as in fx_sup_dome_draw). The upper row fades to
 * nothing at its top edge.
 */
static void fx_heal_wall_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    s16 v0;
    s16 du;
    GfxOT* ot;
    s32 j;
    s16 dv;
    s32 fm;
    s32 fw;
    s32 i;
    s16 vv;
    s32 c;
    s32 a;
    s16 b;
    s16 uu;
    s32 e;
    s32 g;

    ot = fn_800A1998();
    v0 = w->v0;
    du = w->du;
    dv = w->dv;
    fw = FX_MOD(w->frame, w->tw);
    fm = FX_MOD(w->frame, w->th);
    vv = v0 - fm;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.tag = 0x78;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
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
    for (i = 0; i < 2; i++) {
        for (c = 0; c < 16; c++) {
            pts[0] = s->ring[c];
            pts[1] = s->ring[c + 1];
            pts[2] = s->ring[c + 1];
            pts[3] = s->ring[c];
            pts[0].y += s->h[i];
            pts[1].y += s->h[i];
            pts[2].y += s->h[i + 1];
            pts[3].y += s->h[i + 1];
            math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                if (i + 1 == 2) {
                    q.q.v[0].color.r = w->cr[j];
                    q.q.v[0].color.g = w->cg[j];
                    q.q.v[0].color.b = w->cb[j];
                    q.q.v[0].color.a = s->wa[j];
                    q.q.v[1].color.r = w->cr[j];
                    q.q.v[1].color.g = w->cg[j];
                    q.q.v[1].color.b = w->cb[j];
                    q.q.v[1].color.a = s->wa[j];
                    q.q.v[2].color.r = w->cr[j];
                    q.q.v[2].color.g = w->cg[j];
                    q.q.v[2].color.b = w->cb[j];
                    q.q.v[2].color.a = 0;
                    q.q.v[3].color.r = w->cr[j];
                    q.q.v[3].color.g = w->cg[j];
                    q.q.v[3].color.b = w->cb[j];
                    q.q.v[3].color.a = 0;
                } else {
                    q.q.v[0].color.r = w->cr[j];
                    q.q.v[0].color.g = w->cg[j];
                    q.q.v[0].color.b = w->cb[j];
                    q.q.v[0].color.a = s->wa[j];
                    q.q.v[1].color.r = w->cr[j];
                    q.q.v[1].color.g = w->cg[j];
                    q.q.v[1].color.b = w->cb[j];
                    q.q.v[1].color.a = s->wa[j];
                    q.q.v[2].color.r = w->cr[j];
                    q.q.v[2].color.g = w->cg[j];
                    q.q.v[2].color.b = w->cb[j];
                    q.q.v[2].color.a = s->wa[j];
                    q.q.v[3].color.r = w->cr[j];
                    q.q.v[3].color.g = w->cg[j];
                    q.q.v[3].color.b = w->cb[j];
                    q.q.v[3].color.a = s->wa[j];
                }
                if (j == 0) {
                    b = vv;
                    uu = w->u0 + fw;
                } else {
                    b = vv + 4;
                    uu = w->u0 - fw;
                }
                a = (s16)((c * 0x40) / 16) + uu;
                e = du + a;
                g = b + dv;
                q.q.v[0].uv.u = (f32)a / (f32)w->tw;
                q.q.v[0].uv.v = (f32)b / (f32)w->th;
                q.q.v[1].uv.u = (f32)e / (f32)w->tw;
                q.q.v[1].uv.v = (f32)b / (f32)w->th;
                q.q.v[2].uv.u = (f32)e / (f32)w->tw;
                q.q.v[2].uv.v = (f32)g / (f32)w->th;
                q.q.v[3].uv.u = (f32)a / (f32)w->tw;
                q.q.v[3].uv.v = (f32)g / (f32)w->th;
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        vv += w->dv;
    }
}
