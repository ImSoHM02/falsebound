/*
 * Draws the 64 orbs of ring 1 of the double orb ring (placed by fx_orbs64_place_a) as rotated squares with the
 * whole texture, and a second, dimmer square (blend mode 2, the trail position of the scratch, the trail colour in
 * proportion to the orb alpha) behind every orb whose number is not a multiple of four. An orb is drawn only
 * while its progress is strictly between 0 and 0x4000.
 */
static void fx_orbs64_draw_a(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s)
{
    FxQuad1C quad;
    FxQuad1C trail_quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec world_pt;
    Vec cen_view;
    Vec trail_view;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 spin_angle;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tr;
    u8 tg;
    u8 tb;
    f32 sprite_r;
    f32 su;
    f32 sv;

    ot = gfx_get_ot();
    base = w->spin1 * w->frame;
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
    trail_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    trail_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    trail_quad.hdr.count_m1 = 3;
    trail_quad.hdr.tex_layers = 0;
    trail_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    trail_quad.hdr.next = NULL;
    prim_set_mtx(&trail_quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[1], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_tex_keep_mode(&trail_quad.hdr, w->tex[1], 0);
    trail_quad.v[0].uv.u = 0.0f;
    trail_quad.v[0].uv.v = 0.0f;
    trail_quad.v[1].uv.u = 1.0f;
    trail_quad.v[1].uv.v = 0.0f;
    trail_quad.v[2].uv.u = 1.0f;
    trail_quad.v[2].uv.v = 1.0f;
    trail_quad.v[3].uv.u = 0.0f;
    trail_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&trail_quad.hdr, 2);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&trail_quad.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog1[i] > 0 && w->prog1[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col1[0];
            cg = w->col1[1];
            cb = w->col1[2];
            ca = s->alpha1[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            PSVECAdd(&s->org, &s->pos1[i], &world_pt);
            math_world_to_view(&world_pt, ctl->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = s->scale1[i];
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
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->scale1[i])));
            if (i % 4 != 0) {
                tr = FX_DIV(w->tint1[0] * s->alpha1[i], w->col1[3]);
                tg = FX_DIV(w->tint1[1] * s->alpha1[i], w->col1[3]);
                tb = FX_DIV(w->tint1[2] * s->alpha1[i], w->col1[3]);
                trail_quad.color.a = s->alpha1[i];
                trail_quad.color.r = tr;
                trail_quad.color.g = tg;
                trail_quad.color.b = tb;
                PSVECAdd(&s->org, &s->trail1[i], &world_pt);
                math_world_to_view(&world_pt, ctl->view, &proj.pos, &depth);
                trail_view = proj.pos;
                sprite_r = s->scale1[i];
                su = sprite_r * math_sin(spin_angle - 0x2000);
                sv = sprite_r * math_sin(spin_angle + 0x2000);
                trail_quad.v[0].pos = trail_view;
                trail_quad.v[1].pos = trail_view;
                trail_quad.v[2].pos = trail_view;
                trail_quad.v[3].pos = trail_view;
                trail_quad.v[0].pos.x = trail_quad.v[0].pos.x + su;
                trail_quad.v[0].pos.y = trail_quad.v[0].pos.y + sv;
                trail_quad.v[1].pos.x = trail_quad.v[1].pos.x - sv;
                trail_quad.v[1].pos.y = trail_quad.v[1].pos.y + su;
                trail_quad.v[2].pos.x = trail_quad.v[2].pos.x - su;
                trail_quad.v[2].pos.y = trail_quad.v[2].pos.y - sv;
                trail_quad.v[3].pos.x = trail_quad.v[3].pos.x + sv;
                trail_quad.v[3].pos.y = trail_quad.v[3].pos.y - su;
                gfx_submit(&trail_quad.hdr, ot, (u32)(4.0f * (depth - s->scale1[i])));
            }
        }
    }
}
