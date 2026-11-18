/*
 * Draws the 128 sprites of ring A of a path stream of the second kind (placed by fx_path2_place_a) as squares of a
 * fixed turn: the texture window of sprite i is a cell of the atlas that slides with the frame (cell width times the
 * frame, wrapped at the atlas width, plus the sprite number times the cell width). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. A second quad prim for tex[2] is set up like the first but never drawn.
 */
static void fx_path2_draw_a(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc)
{
    FxQuad1C quad;
    FxQuad1C quad2;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 tex_w;
    s32 cell_w;
    s32 i;
    s32 blend;
    s16 scroll;
    s16 tex_h;
    s16 cell_v;
    GfxOT* ot;
    s16 cell_h;
    s16 cell;
    f32 sin_a;
    f32 sprite_r;
    f32 cos_a;
    f32 left_u;
    f32 right_u;
    f32 top_v;
    f32 bottom_v;

    cell_w = w->atlas_a[4];
    tex_w = w->atlas_a[0];
    tex_h = w->atlas_a[1];
    cell_v = w->atlas_a[3];
    cell_h = w->atlas_a[5];
    scroll = FX_MOD(cell_w * w->frame, tex_w);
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
    blend = w->blend_a;
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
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
    blend = w->blend_a;
    prim_set_tex_keep_mode(&quad2.hdr, w->tex[2], 0);
    quad2.v[0].uv.u = 0.0f;
    quad2.v[0].uv.v = 0.0f;
    quad2.v[1].uv.u = 1.0f;
    quad2.v[1].uv.v = 0.0f;
    quad2.v[2].uv.u = 1.0f;
    quad2.v[2].uv.v = 1.0f;
    quad2.v[3].uv.u = 0.0f;
    quad2.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&quad2.hdr, blend);
    }
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad2.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog_a[i] > 0 && w->prog_a[i] < 0x4000) {
            cell = w->atlas_a[2] + FX_MOD(scroll + i * cell_w, tex_w);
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
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = sc->alpha_a[i];
            quad.color.r = w->col_a[0];
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&sc->pts_a[i], ctl->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = sc->size_a[i];
            sin_a = sprite_r * math_sin(-0x2000);
            cos_a = sprite_r * math_sin(0x2000);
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
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
