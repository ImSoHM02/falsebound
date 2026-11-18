/*
 * Draws Kuriboh's two-layer motes (z034, fn_12_337C): fx_orbs3_draw for the 80 motes of FxKuriWork with the current
 * target's matrix (w->mtx[w->cur]). The second layer (odd motes) is drawn at its own point (mote2, projected again)
 * at 1.2 times the size, and every square of both layers is sorted by the depth of the last projected point.
 */
static void fx_kuri_orbs_draw(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    GfxOT* ot;
    FxQuad1C quad;
    FxQuad1C quad2;
    FxQuad1C glow_quad;
    FxPrim1 dead;
    Vec cen_a;
    Vec cen_b;
    Vec cen_c;
    f32 depth;
    s32 i;
    s32 angle;
    s32 cur;
    s32 phase;
    f32 sprite_r;
    f32 sin_a;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = gfx_get_ot();
    phase = w->spin3 * w->tick;
    cur = w->cur;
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
    glow_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    glow_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    glow_quad.hdr.count_m1 = 3;
    glow_quad.hdr.tex_layers = 0;
    glow_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    glow_quad.hdr.next = NULL;
    prim_set_mtx(&glow_quad.hdr, 1);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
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
    prim_set_tex_keep_mode(&quad2.hdr, w->tex[2], 0);
    quad2.v[0].uv.u = 0.0f;
    quad2.v[0].uv.v = 0.0f;
    quad2.v[1].uv.u = 1.0f;
    quad2.v[1].uv.v = 0.0f;
    quad2.v[2].uv.u = 1.0f;
    quad2.v[2].uv.v = 1.0f;
    quad2.v[3].uv.u = 0.0f;
    quad2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad2.hdr, 1);
    prim_set_tex_keep_mode(&glow_quad.hdr, w->tex[2], 0);
    glow_quad.v[0].uv.u = 0.0f;
    glow_quad.v[0].uv.v = 0.0f;
    glow_quad.v[1].uv.u = 1.0f;
    glow_quad.v[1].uv.v = 0.0f;
    glow_quad.v[2].uv.u = 1.0f;
    glow_quad.v[2].uv.v = 1.0f;
    glow_quad.v[3].uv.u = 0.0f;
    glow_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&glow_quad.hdr, 2);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad2.hdr, 0x40000);
    prim_set_flag_bits(&glow_quad.hdr, 0x40000);
    for (i = 0; i < 80; i++) {
        if (w->prog3[i] > 0 && w->prog3[i] < 0x4000) {
            angle = i * 0x1850 + (i % 3) * 0x850 + phase;
            math_world_to_view(&s->mote[i], w->mtx[cur], &dead.pos, &depth);
            if (s->mote_a1[i] != 0) {
                cr = w->col3[0];
                cg = w->col3[1];
                cb = w->col3[2];
                if (i % 2 != 0) {
                    quad.color.r = cr;
                    quad.color.g = cg;
                    quad.color.b = cb;
                    quad.color.a = s->mote_a1[i];
                    cen_a = dead.pos;
                    sprite_r = s->mote_size[i];
                    sin_a = sprite_r * math_sin(angle - 0x2000);
                    cos_a = sprite_r * math_sin(angle + 0x2000);
                    quad.v[0].pos = cen_a;
                    quad.v[1].pos = cen_a;
                    quad.v[2].pos = cen_a;
                    quad.v[3].pos = cen_a;
                    quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
                    quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
                    quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
                    quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
                    quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
                    quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
                    quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
                    quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                } else {
                    quad2.color.r = cr;
                    quad2.color.g = cg;
                    quad2.color.b = cb;
                    quad2.color.a = s->mote_a1[i];
                    cen_b = dead.pos;
                    sprite_r = s->mote_size[i];
                    sin_a = sprite_r * math_sin(angle - 0x2000);
                    cos_a = sprite_r * math_sin(angle + 0x2000);
                    quad2.v[0].pos = cen_b;
                    quad2.v[1].pos = cen_b;
                    quad2.v[2].pos = cen_b;
                    quad2.v[3].pos = cen_b;
                    quad2.v[0].pos.x = quad2.v[0].pos.x + sin_a;
                    quad2.v[0].pos.y = quad2.v[0].pos.y + cos_a;
                    quad2.v[1].pos.x = quad2.v[1].pos.x - cos_a;
                    quad2.v[1].pos.y = quad2.v[1].pos.y + sin_a;
                    quad2.v[2].pos.x = quad2.v[2].pos.x - sin_a;
                    quad2.v[2].pos.y = quad2.v[2].pos.y - cos_a;
                    quad2.v[3].pos.x = quad2.v[3].pos.x + cos_a;
                    quad2.v[3].pos.y = quad2.v[3].pos.y - sin_a;
                    gfx_submit(&quad2.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
            if (s->mote_a2[i] != 0) {
                if (i % 2 != 0) {
                    math_world_to_view(&s->mote2[i], w->mtx[cur], &dead.pos, &depth);
                    cr = FX_DIV(w->col3[4] * s->mote_a2[i], w->col3[7]);
                    cg = FX_DIV(w->col3[5] * s->mote_a2[i], w->col3[7]);
                    cb = FX_DIV(w->col3[6] * s->mote_a2[i], w->col3[7]);
                    glow_quad.color.a = s->mote_a2[i];
                    glow_quad.color.r = cr;
                    glow_quad.color.g = cg;
                    glow_quad.color.b = cb;
                    cen_c = dead.pos;
                    sprite_r = 1.2f * s->mote_size[i];
                    sin_a = sprite_r * math_sin(angle - 0x2000);
                    cos_a = sprite_r * math_sin(angle + 0x2000);
                    glow_quad.v[0].pos = cen_c;
                    glow_quad.v[1].pos = cen_c;
                    glow_quad.v[2].pos = cen_c;
                    glow_quad.v[3].pos = cen_c;
                    glow_quad.v[0].pos.x = glow_quad.v[0].pos.x + sin_a;
                    glow_quad.v[0].pos.y = glow_quad.v[0].pos.y + cos_a;
                    glow_quad.v[1].pos.x = glow_quad.v[1].pos.x - cos_a;
                    glow_quad.v[1].pos.y = glow_quad.v[1].pos.y + sin_a;
                    glow_quad.v[2].pos.x = glow_quad.v[2].pos.x - sin_a;
                    glow_quad.v[2].pos.y = glow_quad.v[2].pos.y - cos_a;
                    glow_quad.v[3].pos.x = glow_quad.v[3].pos.x + cos_a;
                    glow_quad.v[3].pos.y = glow_quad.v[3].pos.y - sin_a;
                    gfx_submit(&glow_quad.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
        }
    }
}
