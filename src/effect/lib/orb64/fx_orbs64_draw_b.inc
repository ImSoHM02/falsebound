/*
 * Draws the 64 orbs of ring 2 of the double orb ring (placed by fx_orbs64_place_b) as rotated squares: like
 * fx_orbs64_draw_a without the trail, but the texture window of orb i is the cell i % ncell2 of the ring's table.
 */
static void fx_orbs64_draw_b(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s)
{
    FxQuad1C quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec world_pt;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 spin_angle;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 su;
    f32 sprite_r;
    f32 sv;

    ot = gfx_get_ot();
    base = w->spin2 * w->frame;
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[3], 0);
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
    for (i = 0; i < 64; i++) {
        if (w->prog2[i] > 0 && w->prog2[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            quad.v[0].uv.u = (f32)w->cells2.u[FX_MOD(i, w->ncell2)] / w->tw2;
            quad.v[0].uv.v = (f32)w->cells2.v[FX_MOD(i, w->ncell2)] / w->th2;
            quad.v[1].uv.u = (f32)(w->cells2.u[FX_MOD(i, w->ncell2)] + w->cells2.du[FX_MOD(i, w->ncell2)]) / w->tw2;
            quad.v[1].uv.v = (f32)w->cells2.v[FX_MOD(i, w->ncell2)] / w->th2;
            quad.v[2].uv.u = (f32)(w->cells2.u[FX_MOD(i, w->ncell2)] + w->cells2.du[FX_MOD(i, w->ncell2)]) / w->tw2;
            quad.v[2].uv.v = (f32)(w->cells2.v[FX_MOD(i, w->ncell2)] + w->cells2.dv[FX_MOD(i, w->ncell2)]) / w->th2;
            quad.v[3].uv.u = (f32)w->cells2.u[FX_MOD(i, w->ncell2)] / w->tw2;
            quad.v[3].uv.v = (f32)(w->cells2.v[FX_MOD(i, w->ncell2)] + w->cells2.dv[FX_MOD(i, w->ncell2)]) / w->th2;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->alpha2[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            PSVECAdd(&s->org, &s->pos2[i], &world_pt);
            math_world_to_view(&world_pt, ctl->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = s->scale2[i];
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
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->scale2[i])));
        }
    }
}
