/*
 * Draws b045's rows and grid points (fn_92_1B18; fx_grid24_draw_r2 on the FxGr45Work layout with tex[1]): row i and
 * its points take colour set i % 3, and nothing nearer than near_g is drawn.
 */
static void fx_gr45_grid_draw(FxWaveCtl* view3d, FxGr45Work* w, FxGr45Scratch* s)
{
    s32 row_angle;
    FxQuad1C quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    s32 i;
    s32 j;
    GfxOT* ot;
    s32 angle;
    f32 sprite_r;
    f32 sin_a;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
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
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            row_angle = i * 0x6580;
            angle = row_angle + (i % 5) * 0x6983;
            cr = w->row_r[i % 3];
            cg = w->row_g[i % 3];
            cb = w->row_b[i % 3];
            ca = s->row_alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->row_pos[i], view3d->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = s->row_y[i];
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
            if (w->near_g < depth) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                angle = i * 0x6580 + (i % 5) * 0x6983;
                cr = w->g_cr[i % 3];
                cg = w->g_cg[i % 3];
                cb = w->g_cb[i % 3];
                ca = s->galpha[i][j];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->pos[i][j], view3d->view, &proj.pos, &depth);
                cen_view = proj.pos;
                sprite_r = s->y[i][j];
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
                if (w->near_g < depth) {
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}
