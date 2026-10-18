/*
 * Draws the 60 sparkles of the support aura (z261, fn_41_28A4) while their progress is inside (0, 0x4000): rotated
 * textured squares (one cell of the atlas, picked by the start argument), size and alpha from the scratch, the colour
 * scaled by the alpha, the angle from the sparkle number and `mturn * frame`, sorted by depth.
 */
static void fx_sup_motes_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp2;
    f32 depth;
    s32 i;
    s32 base;
    s32 a;
    s32 tx;
    s32 ty;
    s32 tw;
    s32 th;
    f32 su;
    f32 sv;
    f32 sz;
    f32 v1, u1, v0, u0;

    ot = fn_800A1998();
    base = w->mturn * w->frame;
    tx = w->tx;
    ty = w->ty;
    tw = w->txw;
    th = w->txh;
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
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
    v1 = (f32)(ty + th) / (f32)w->tex_h;
    u0 = (f32)tx / (f32)w->tex_w;
    u1 = (f32)(tx + tw) / (f32)w->tex_w;
    v0 = (f32)ty / (f32)w->tex_h;
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = u0;
    q.v[0].uv.v = v0;
    q.v[1].uv.u = u1;
    q.v[1].uv.v = v0;
    q.v[2].uv.u = u1;
    q.v[2].uv.v = v1;
    q.v[3].uv.u = u0;
    q.v[3].uv.v = v1;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 60; i++) {
        if (w->mprog[i] > 0 && w->mprog[i] < 0x4000) {
            ca = s->ma[i];
            cr = FX_DIV(w->mc[0] * ca, w->mc[3]);
            cg = FX_DIV(w->mc[1] * ca, w->mc[3]);
            cb = FX_DIV(w->mc[2] * ca, w->mc[3]);
            q.color.r = cr;
            q.color.g = cg;
            q.color.a = ca;
            q.color.b = cb;
            math_world_to_view(&s->mpos[i], ctl->full, &dead.pos, &depth);
            vp2 = dead.pos;
            sz = s->msz[i];
            a = ((i % 3) * 0x850 + base) + i * 0x4850;
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp2;
            q.v[1].pos = vp2;
            q.v[2].pos = vp2;
            q.v[3].pos = vp2;
            q.v[0].pos.x += su;
            q.v[0].pos.y += sv;
            q.v[1].pos.x -= sv;
            q.v[1].pos.y += su;
            q.v[2].pos.x -= su;
            q.v[2].pos.y -= sv;
            q.v[3].pos.x += sv;
            q.v[3].pos.y -= su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
