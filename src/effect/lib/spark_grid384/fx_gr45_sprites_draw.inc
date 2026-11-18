/*
 * Draws the 384 sparks of b045's spark grid (fn_92_1244; fx_dpath_draw_a with three colour sets and a depth limit) as
 * rotated squares with the whole texture tex[0]: a spark is drawn while its progress is strictly between 0 and 0x4000
 * and it is farther than near_s. A second quad prim for tex[2] is set up like the first but never drawn.
 */
static void fx_gr45_sprites_draw(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* sc)
{
    FxQuad1C quad;
    FxQuad1C quad2;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    s32 i;
    GfxOT* ot;
    s32 angle;
    f32 sin_a;
    f32 sprite_r;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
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
    quad2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad2.hdr.count_m1 = 3;
    quad2.hdr.tex_layers = 0;
    quad2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad2.hdr.next = NULL;
    prim_set_mtx(&quad2.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad2.hdr, w->tex[2], 0);
    quad2.v[0].uv.u = 0.0f;
    quad2.v[0].uv.v = 0.0f;
    quad2.v[1].uv.u = 1.0f;
    quad2.v[1].uv.v = 0.0f;
    quad2.v[2].uv.u = 1.0f;
    quad2.v[2].uv.v = 1.0f;
    quad2.v[3].uv.u = 0.0f;
    quad2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad2.hdr, 0);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad2.hdr, 0x40000);
    for (i = 0; i < 384; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            angle = i * 0x6580 + (i % 5) * 0x6983;
            cr = w->cr[i % 3];
            cg = w->cg[i % 3];
            cb = w->cb[i % 3];
            ca = sc->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&sc->pts[i], ctl->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = sc->size[i];
            sin_a = sprite_r * math_sin(angle - 0x2000);
            cos_a = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
            quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
            quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
            quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
            quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
            quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
            quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
            quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
            if (w->near_s < depth) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
