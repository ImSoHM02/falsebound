/*
 * Draws the 32 streaks of the healing aura (z273, fn_46_2784): each streak's two points are projected and joined by a
 * textured quad (one cell of the atlas, inset by a texel) as wide as the streak's size on the screen, in the streak
 * colour with the scratch alpha, sorted by the depth of the lower point.
 */
static void fx_heal_streaks_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    GfxOT* ot;
    FxQuadT q;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec seg_view[2];
    f32 depth;
    s32 i;
    s32 cell_x;
    s32 cell_y;
    s32 cell_w;
    s32 cell_h;
    f32 pt_size;
    f32 v_bot, u_right, v_top, u_left;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    cell_x = w->stx;
    cell_y = w->sty;
    cell_w = w->stxw;
    cell_h = w->stxh;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    v_bot = (f32)(cell_y + cell_h - 1) / (f32)w->stex_h;
    u_left = (f32)(cell_x + 1) / (f32)w->stex_w;
    u_right = (f32)(cell_x + cell_w - 1) / (f32)w->stex_w;
    v_top = (f32)(cell_y + 1) / (f32)w->stex_h;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[2], 0);
    q.q.v[0].uv.u = u_left;
    q.q.v[0].uv.v = v_top;
    q.q.v[1].uv.u = u_right;
    q.q.v[1].uv.v = v_top;
    q.q.v[2].uv.u = u_right;
    q.q.v[2].uv.v = v_bot;
    q.q.v[3].uv.u = u_left;
    q.q.v[3].uv.v = v_bot;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 32; i++) {
        cr = w->sc[0];
        cg = w->sc[1];
        cb = w->sc[2];
        ca = s->sa[i];
        q.q.v[0].color.r = cr;
        q.q.v[0].color.g = cg;
        q.q.v[0].color.b = cb;
        q.q.v[0].color.a = ca;
        q.q.v[1].color.r = cr;
        q.q.v[1].color.g = cg;
        q.q.v[1].color.b = cb;
        q.q.v[1].color.a = ca;
        q.q.v[2].color.r = cr;
        q.q.v[2].color.g = cg;
        q.q.v[2].color.b = cb;
        q.q.v[2].color.a = ca;
        q.q.v[3].color.r = cr;
        q.q.v[3].color.g = cg;
        q.q.v[3].color.b = cb;
        q.q.v[3].color.a = ca;
        math_world_to_view(&s->spos[i][0], ctl->full, &dead.pos, &depth);
        seg_view[0] = dead.pos;
        math_world_to_view(&s->spos[i][1], ctl->full, &dead.pos, &depth);
        seg_view[1] = dead.pos;
        pt_size = s->ssz[i];
        q.q.v[0].pos = seg_view[0];
        q.q.v[1].pos = seg_view[0];
        q.q.v[2].pos = seg_view[1];
        q.q.v[3].pos = seg_view[1];
        q.q.v[0].pos.x -= pt_size;
        q.q.v[1].pos.x += pt_size;
        q.q.v[2].pos.x += pt_size;
        q.q.v[3].pos.x -= pt_size;
        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
    }
}
