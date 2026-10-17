/*
 * Draws the dome of the support aura (z261, fn_41_20F4): 8 x 10 textured quads between the rows of fx_sup_dome_place,
 * each drawn twice (two bands of the texture with the dome's two colours, the second band shifted by 4 texels and
 * scrolling the other way, as in fx_sphere13_draw). The quads of the top row fade to nothing at their lower edge.
 */
static void fx_sup_dome_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s16 v0;
    s16 du;
    s16 dv;
    s32 fm;
    s32 fw;
    s32 blend;
    s32 i;
    s32 c;
    s32 j;
    s16 vv;
    s16 a;
    s16 b;
    s16 uu;
    s32 e;
    s32 g;
    u8 al;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = fn_800A1998();
    q.q.hdr.tex_layers = 0;
    v0 = w->v0;
    du = w->du;
    dv = w->dv;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    fm = FX_MOD(w->frame, w->th);
    vv = v0 - fm;
    fw = FX_MOD(w->frame, w->tw);
    prim_set_mtx(&q.q.hdr, 1);
    blend = w->blend;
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
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        for (c = 0; c < 10; c++) {
            pts[0] = s->dome[i][c];
            pts[1] = s->dome[i][c + 1];
            pts[2] = s->dome[i + 1][c + 1];
            pts[3] = s->dome[i + 1][c];
            math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                al = s->doa[j];
                cr = FX_DIV(w->cr[j] * al, w->ca[j]);
                cg = FX_DIV(w->cg[j] * al, w->ca[j]);
                cb = FX_DIV(w->cb[j] * al, w->ca[j]);
                if (i + 1 == 8) {
                    q.q.v[0].color.r = cr;
                    q.q.v[0].color.g = cg;
                    q.q.v[0].color.b = cb;
                    q.q.v[0].color.a = 0;
                    q.q.v[1].color.r = cr;
                    q.q.v[1].color.g = cg;
                    q.q.v[1].color.b = cb;
                    q.q.v[1].color.a = 0;
                    q.q.v[2].color.r = cr;
                    q.q.v[2].color.g = cg;
                    q.q.v[2].color.b = cb;
                    q.q.v[2].color.a = al;
                    q.q.v[3].color.r = cr;
                    q.q.v[3].color.g = cg;
                    q.q.v[3].color.b = cb;
                    q.q.v[3].color.a = al;
                } else {
                    q.q.v[0].color.r = cr;
                    q.q.v[0].color.g = cg;
                    q.q.v[0].color.b = cb;
                    q.q.v[0].color.a = al;
                    q.q.v[1].color.r = cr;
                    q.q.v[1].color.g = cg;
                    q.q.v[1].color.b = cb;
                    q.q.v[1].color.a = al;
                    q.q.v[2].color.r = cr;
                    q.q.v[2].color.g = cg;
                    q.q.v[2].color.b = cb;
                    q.q.v[2].color.a = al;
                    q.q.v[3].color.r = cr;
                    q.q.v[3].color.g = cg;
                    q.q.v[3].color.b = cb;
                    q.q.v[3].color.a = al;
                }
                if (j == 0) {
                    b = vv;
                    uu = w->u0 + fw;
                } else {
                    b = vv + 4;
                    uu = w->u0 - fw;
                }
                a = (s16)((c * 0x40) / 10) + uu;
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
