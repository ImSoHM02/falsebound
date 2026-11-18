/*
 * Draws the sprites of rings B, C and D of a path stream of the second kind (placed by fx_path2_place_bc): ring B as
 * rotated squares (tex[2]), ring C as squares of a fixed turn with the texture window of an atlas that slides with the
 * frame (tex[1], like ring A), ring D (the glints) as rotated squares again (tex[2]). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. Ring B and the glints share the quad q3.
 */
static void fx_path2_draw_bc(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc)
{
    FxQuad1C quad;
    FxQuad1C quad3;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    Vec cen_view2;
    f32 depth;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 tex_w;
    s16 cell_w;
    s32 i;
    s32 j;
    s32 k;
    s32 blend;
    s32 angle;
    s16 scroll;
    s16 tex_h;
    s16 cell_v;
    GfxOT* ot;
    s16 cell_h;
    s16 cell;
    f32 sprite_r;
    f32 sin_a;
    f32 cos_a;
    f32 left_u;
    f32 right_u;
    f32 top_v;
    f32 bottom_v;

    cell_w = w->atlas_c[4];
    tex_w = w->atlas_c[0];
    tex_h = w->atlas_c[1];
    cell_h = w->atlas_c[5];
    cell_v = w->atlas_c[3];
    scroll = FX_MOD(cell_w * w->frame, w->atlas_c[0]);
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
    quad3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad3.hdr.count_m1 = 3;
    quad3.hdr.tex_layers = 0;
    quad3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad3.hdr.next = NULL;
    prim_set_mtx(&quad3.hdr, 1);
    blend = w->blend_b;
    prim_set_tex_keep_mode(&quad.hdr, w->tex[1], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&quad.hdr, blend);
    }
    prim_set_tex_keep_mode(&quad3.hdr, w->tex[2], 0);
    quad3.v[0].uv.u = 0.0f;
    quad3.v[0].uv.v = 0.0f;
    quad3.v[1].uv.u = 1.0f;
    quad3.v[1].uv.v = 0.0f;
    quad3.v[2].uv.u = 1.0f;
    quad3.v[2].uv.v = 1.0f;
    quad3.v[3].uv.u = 0.0f;
    quad3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad3.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad3.hdr, 0x40000);
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            if (w->prog_b[j][k] > 0 && w->prog_b[j][k] < 0x4000) {
                angle = k * 0x6580 + (k % 5) * 0x6983;
                cg = w->col_b[1];
                cb = w->col_b[2];
                ca = sc->alpha_b[j][k];
                quad3.color.r = w->col_b[0];
                quad3.color.g = cg;
                quad3.color.b = cb;
                quad3.color.a = ca;
                math_world_to_view(&sc->pos_b[j][k], ctl->view, &proj.pos, &depth);
                cen_view = proj.pos;
                sprite_r = sc->size_b[j][k];
                sin_a = sprite_r * math_sin(angle - 0x2000);
                cos_a = sprite_r * math_sin(angle + 0x2000);
                quad3.v[0].pos = cen_view;
                quad3.v[1].pos = cen_view;
                quad3.v[2].pos = cen_view;
                quad3.v[3].pos = cen_view;
                quad3.v[0].pos.x = quad3.v[0].pos.x + sin_a;
                quad3.v[0].pos.y = quad3.v[0].pos.y + cos_a;
                quad3.v[1].pos.x = quad3.v[1].pos.x - cos_a;
                quad3.v[1].pos.y = quad3.v[1].pos.y + sin_a;
                quad3.v[2].pos.x = quad3.v[2].pos.x - sin_a;
                quad3.v[2].pos.y = quad3.v[2].pos.y - cos_a;
                quad3.v[3].pos.x = quad3.v[3].pos.x + cos_a;
                quad3.v[3].pos.y = quad3.v[3].pos.y - sin_a;
                gfx_submit(&quad3.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    cell = w->atlas_c[2] + FX_MOD(scroll + k * cell_w, tex_w);
                    left_u = (f32)cell / (f32)tex_w;
                    top_v = (f32)cell_v / (f32)tex_h;
                    right_u = (f32)(cell + cell_w) / (f32)tex_w;
                    bottom_v = (f32)(cell_v + cell_h) / (f32)tex_h;
                    quad.v[0].uv.u = left_u;
                    quad.v[0].uv.v = top_v;
                    quad.v[1].uv.v = top_v;
                    quad.v[3].uv.u = left_u;
                    quad.v[1].uv.u = right_u;
                    quad.v[2].uv.u = right_u;
                    quad.v[2].uv.v = bottom_v;
                    quad.v[3].uv.v = bottom_v;
                    cg = w->col_c[1];
                    cb = w->col_c[2];
                    ca = sc->alpha_c[j][k][i];
                    quad.color.r = w->col_c[0];
                    quad.color.g = cg;
                    quad.color.b = cb;
                    quad.color.a = ca;
                    math_world_to_view(&sc->pos_c[j][k][i], ctl->view, &proj.pos, &depth);
                    cen_view2 = proj.pos;
                    sprite_r = sc->size_c[j][k][i];
                    sin_a = sprite_r * math_sin(-0x2000);
                    cos_a = sprite_r * math_sin(0x2000);
                    quad.v[0].pos = cen_view2;
                    quad.v[1].pos = cen_view2;
                    quad.v[2].pos = cen_view2;
                    quad.v[3].pos = cen_view2;
                    quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
                    quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
                    quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
                    quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
                    quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
                    quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
                    quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
                    quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    angle = k * 0x6580 + (k % 5) * 0x6983;
                    cg = w->col_d[1];
                    cb = w->col_d[2];
                    ca = sc->alpha_d[j][k][i];
                    quad3.color.r = w->col_d[0];
                    quad3.color.g = cg;
                    quad3.color.b = cb;
                    quad3.color.a = ca;
                    math_world_to_view(&sc->pos_d[j][k][i], ctl->view, &proj.pos, &depth);
                    cen_view = proj.pos;
                    sprite_r = sc->size_d[j][k][i];
                    sin_a = sprite_r * math_sin(angle - 0x2000);
                    cos_a = sprite_r * math_sin(angle + 0x2000);
                    quad3.v[0].pos = cen_view;
                    quad3.v[1].pos = cen_view;
                    quad3.v[2].pos = cen_view;
                    quad3.v[3].pos = cen_view;
                    quad3.v[0].pos.x = quad3.v[0].pos.x + sin_a;
                    quad3.v[0].pos.y = quad3.v[0].pos.y + cos_a;
                    quad3.v[1].pos.x = quad3.v[1].pos.x - cos_a;
                    quad3.v[1].pos.y = quad3.v[1].pos.y + sin_a;
                    quad3.v[2].pos.x = quad3.v[2].pos.x - sin_a;
                    quad3.v[2].pos.y = quad3.v[2].pos.y - cos_a;
                    quad3.v[3].pos.x = quad3.v[3].pos.x + cos_a;
                    quad3.v[3].pos.y = quad3.v[3].pos.y - sin_a;
                    gfx_submit(&quad3.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}
