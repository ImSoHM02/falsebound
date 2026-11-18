/*
 * Draws the 4 x 96 motes placed by fx_grid4x96_place while their progress is inside (0, 0x4000): every mote is
 * moved to view space and drawn as a square of its stored size in the work colour and alpha, turned by an
 * angle that depends on the group and the frame (0x1850 per group, 0x850 per group number modulo 3), sorted
 * by depth minus the size. The texture rectangle (a cell of the work area's table, chosen by the group number)
 * is looked up for every mote. `view3d` supplies the view matrix (+0x230).
 */
static void fx_grid4x96_draw(FxOrbView* view3d, FxGrid4Work* w, FxGrid4Scratch* s)
{
    GfxOT* ot;
    FxQuad1C quad;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 proj;
    Vec cen_view;
    f32 depth;
    s32 group;
    s32 j;
    s32 spin_base;
    s32 spin_angle;
    f32 su;
    f32 sv;
    f32 sprite_r;

    ot = gfx_get_ot();
    spin_base = w->spin * w->step;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    proj.hdr.flags = GFX_PRIM_POINTS;
    proj.hdr.count_m1 = 0;
    proj.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    proj.hdr.tex_layers = 0;
    proj.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    proj.hdr.next = NULL;
    prim_set_mtx(&proj.hdr, 1);
    for (group = 0; group < 4; group++) {
        for (j = 0; j < 96; j++) {
            if (w->prog[group][j] > 0 && w->prog[group][j] < 0x4000) {
                quad.v[0].uv.u = (f32)w->tx[FX_MOD(group, w->cells)] / w->tex_w;
                quad.v[0].uv.v = (f32)w->ty[FX_MOD(group, w->cells)] / w->tex_h;
                quad.v[1].uv.u = (f32)(w->tx[FX_MOD(group, w->cells)] + w->tw[FX_MOD(group, w->cells)]) / w->tex_w;
                quad.v[1].uv.v = (f32)w->ty[FX_MOD(group, w->cells)] / w->tex_h;
                quad.v[2].uv.u = (f32)(w->tx[FX_MOD(group, w->cells)] + w->tw[FX_MOD(group, w->cells)]) / w->tex_w;
                quad.v[2].uv.v = (f32)(w->ty[FX_MOD(group, w->cells)] + w->th[FX_MOD(group, w->cells)]) / w->tex_h;
                quad.v[3].uv.u = (f32)w->tx[FX_MOD(group, w->cells)] / w->tex_w;
                quad.v[3].uv.v = (f32)(w->ty[FX_MOD(group, w->cells)] + w->th[FX_MOD(group, w->cells)]) / w->tex_h;
                cr = w->col[0];
                cg = w->col[1];
                cb = w->col[2];
                ca = s->alpha[group][j];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->pts[group][j], view3d->view, &proj.pos, &depth);
                cen_view = proj.pos;
                sprite_r = s->size[group][j];
                spin_angle = (group * 0x1850 + (group % 3) * 0x850) + spin_base;
                su = sprite_r * math_sin(spin_angle - 0x2000);
                sv = sprite_r * math_sin(spin_angle + 0x2000);
                quad.v[0].pos = cen_view;
                quad.v[1].pos = cen_view;
                quad.v[2].pos = cen_view;
                quad.v[3].pos = cen_view;
                quad.v[0].pos.x = quad.v[0].pos.x + su;
                quad.v[0].pos.y = quad.v[0].pos.y + sv;
                quad.v[1].pos.x = quad.v[1].pos.x - sv;
                quad.v[1].pos.y = quad.v[1].pos.y + su;
                quad.v[2].pos.x = quad.v[2].pos.x - su;
                quad.v[2].pos.y = quad.v[2].pos.y - sv;
                quad.v[3].pos.x = quad.v[3].pos.x + sv;
                quad.v[3].pos.y = quad.v[3].pos.y - su;
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->size[group][j])));
            }
        }
    }
}
