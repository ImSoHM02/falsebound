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
    Vec pt_view;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin_angle;
    f32 off_a;
    f32 off_b;
    f32 pt_size;
    f32 v_bot, u_right, v_top, u_left;

    ot = gfx_get_ot();
    base = w->spin_a * w->tick;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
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
    v_bot = (f32)(w->cell[1] + w->cell[3]) / w->tex_h;
    u_left = (f32)w->cell[0] / w->tex_w;
    u_right = (f32)(w->cell[0] + w->cell[2]) / w->tex_w;
    v_top = (f32)w->cell[1] / w->tex_h;
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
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
    for (i = 0; i < 96; i++) {
        if (w->pa[i] > 0 && w->pa[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = sc->alpha_a[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts_a[i], view3d->view, &dead.pos, &depth);
            pt_view = dead.pos;
            pt_size = sc->size_a[i];
            off_a = pt_size * math_sin(spin_angle - 0x2000);
            off_b = pt_size * math_sin(spin_angle + 0x2000);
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
