/*
 * Draws b023's 96 rising sparks (fn_73_3BD0; fx_orbs256_draw_n4 at this work area's offsets, the dead prim set up
 * first): one texture cell for all, rotated squares turned by 0x1850 per spark plus 0x850 per spark modulo 3 plus
 * spin_a * tick, while the progress is inside (0, 0x4000).
 */
static void fx_scr23_sparks_draw(FxOrbView* view3d, FxScr23Top* w, FxScr23Scratch* sc)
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
    f32 su;
    f32 sv;
    f32 sz;
    f32 v1, u1, v0, u0;

    ot = fn_800A1998();
    base = w->spin_a * w->tick;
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
    v1 = (f32)(w->cell[1] + w->cell[3]) / w->tex_h;
    u0 = (f32)w->cell[0] / w->tex_w;
    u1 = (f32)(w->cell[0] + w->cell[2]) / w->tex_w;
    v0 = (f32)w->cell[1] / w->tex_h;
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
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
    for (i = 0; i < 96; i++) {
        if (w->pa[i] > 0 && w->pa[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = sc->alpha_a[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts_a[i], view3d->view, &dead.pos, &depth);
            vp2 = dead.pos;
            sz = sc->size_a[i];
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
