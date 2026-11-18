/*
 * Draws the 128 orbs of the small orb ring (FxOrbWorkB / FxOrbScratchB, placed
 * by fx_orbs_place_b) as rotated textured squares. The texture rectangle
 * (tx, ty, tw, th in texels of a tex_w x tex_h image) is the same for all;
 * every live orb is transformed into view space and drawn at its scale,
 * turned by an angle that depends on its index and the frame, sorted by depth.
 * `view3d` supplies the view matrix (+0x230) of the effect's work area.
 */
static void fx_orbs_draw(FxOrbView* view3d, FxOrbWorkB* w, FxOrbScratchB* sc)
{
    FxQuad1C quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 base;
    s32 spin_angle;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 su;
    f32 sprite_r;
    f32 sv;
    f32 v1;
    f32 u1;
    f32 v0;
    f32 u0;

    ot = gfx_get_ot();
    base = w->spin * w->frame;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    v1 = (f32)(w->ty + w->th) / w->tex_h;
    u0 = (f32)w->tx / w->tex_w;
    u1 = (f32)(w->tx + w->tw) / w->tex_w;
    v0 = (f32)w->ty / w->tex_h;
    prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
    quad.v[0].uv.u = u0;
    quad.v[0].uv.v = v0;
    quad.v[1].uv.u = u1;
    quad.v[1].uv.v = v0;
    quad.v[2].uv.u = u1;
    quad.v[2].uv.v = v1;
    quad.v[3].uv.u = u0;
    quad.v[3].uv.v = v1;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 128; i++) {
        if (sc->live[i] != 0) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&sc->pos[i], view3d->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = sc->scale[i];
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
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
