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
    Vec pt_view;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin;
    s32 cell_x;
    s32 cell_y;
    s32 cell_w;
    s32 cell_h;
    f32 off_a;
    f32 off_b;
    f32 pt_size;
    f32 v_bot, u_right, v_top, u_left;

    ot = gfx_get_ot();
    base = w->mturn * w->frame;
    cell_x = w->tx;
    cell_y = w->ty;
    cell_w = w->txw;
    cell_h = w->txh;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    v_bot = (f32)(cell_y + cell_h) / (f32)w->tex_h;
    u_left = (f32)cell_x / (f32)w->tex_w;
    u_right = (f32)(cell_x + cell_w) / (f32)w->tex_w;
    v_top = (f32)cell_y / (f32)w->tex_h;
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = u_left;
    q.v[0].uv.v = v_top;
    q.v[1].uv.u = u_right;
    q.v[1].uv.v = v_top;
    q.v[2].uv.u = u_right;
    q.v[2].uv.v = v_bot;
    q.v[3].uv.u = u_left;
    q.v[3].uv.v = v_bot;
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
            spin = i * 0x4850 + (i % 3) * 0x850 + base;
            pt_view = dead.pos;
            pt_size = s->msz[i];
            off_a = pt_size * math_sin(spin - 0x2000);
            off_b = pt_size * math_sin(spin + 0x2000);
            q.v[0].pos = pt_view;
            q.v[1].pos = pt_view;
            q.v[2].pos = pt_view;
            q.v[3].pos = pt_view;
            q.v[0].pos.x += off_a;
            q.v[0].pos.y += off_b;
            q.v[1].pos.x -= off_b;
            q.v[1].pos.y += off_a;
            q.v[2].pos.x -= off_a;
            q.v[2].pos.y -= off_b;
            q.v[3].pos.x += off_b;
            q.v[3].pos.y -= off_a;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
