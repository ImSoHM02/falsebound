/*
 * Draws Kuriboh's spark pairs (z034, fn_12_2D98): fx_pairs128_draw for the 80 pairs of FxKuriWork, moved to view
 * space with the current target's matrix (w->mtx[w->cur]).
 */
static void fx_kuri_pairs_draw(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead;
    GfxOT* ot;
    f32 zr[2];
    Vec pp[2];
    f32 v1;
    f32 u1;
    f32 v0;
    f32 u0;
    s32 i;
    s32 tc;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    tc = w->cur;
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    v1 = (f32)(w->cy2 + w->ch2) / w->th2;
    u0 = (f32)w->cx2 / w->tw2;
    u1 = (f32)(w->cx2 + w->cw2) / w->tw2;
    v0 = (f32)w->cy2 / w->th2;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[4], 0);
    q.q.v[0].uv.u = u0;
    q.q.v[0].uv.v = v0;
    q.q.v[1].uv.u = u1;
    q.q.v[1].uv.v = v0;
    q.q.v[2].uv.u = u1;
    q.q.v[2].uv.v = v1;
    q.q.v[3].uv.u = u0;
    q.q.v[3].uv.v = v1;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 80; i++) {
        if (w->prog2[i] > 0 && w->prog2[i] < 0x4000) {
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = ca;
            math_world_to_view(&s->pair[i][0], w->mtx[tc], &dead.pos, &zr[0]);
            pp[0] = dead.pos;
            math_world_to_view(&s->pair[i][1], w->mtx[tc], &dead.pos, &zr[1]);
            pp[1] = dead.pos;
            fx_strip_quad(out, pp[0], pp[1], zr, s->pair_size[i], 0.7f * s->pair_size[i]);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
