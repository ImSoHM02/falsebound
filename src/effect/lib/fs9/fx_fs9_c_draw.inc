/*
 * Draws z009's set C (fx_fs9_c_place): every flame whose progress is inside (0, 0x4000) as a square of its size
 * (turned by 1/8 of a turn) with a cell of the animated texture atlas (atlas[]: the cell column runs with the frame
 * and one cell width per row; tex[1], blend mode +0x2460 unless it is -1, colour c_col), then the second layer as
 * squares of tex[2] (blend mode 1, colour c2_col) turned by row * 0x6580 + (row % 5) * 0x6983. Both sorted by the
 * depth less the square's size.
 */
static void fx_fs9_c_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C quad;
    FxQuad1C quad2;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    s32 i;
    s32 j;
    s32 angle;
    s32 blend;
    s16 cell_w;
    s16 tex_w;
    s16 tex_h;
    s16 cell_v;
    s16 cell_h;
    s16 scroll;
    s16 cell;
    GfxOT* ot;
    f32 sprite_r;
    f32 sin_a;
    f32 cos_a;
    f32 left_u;
    f32 right_u;
    f32 top_v;
    f32 bottom_v;

    cell_w = w->atlas[4];
    tex_w = w->atlas[0];
    tex_h = w->atlas[1];
    cell_v = w->atlas[3];
    cell_h = w->atlas[5];
    scroll = FX_MOD(cell_w * w->frame, w->atlas[0]);
    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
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
    blend = w->blend;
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
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad2.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (w->c_prog[i][j] > 0 && w->c_prog[i][j] < 0x4000) {
                cell = w->atlas[2] + FX_MOD(scroll + i * cell_w, tex_w);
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
                cg = w->c_col[1];
                cb = w->c_col[2];
                ca = s->c_alpha[i][j];
                quad.color.r = w->c_col[0];
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->c_pos[i][j], ctl->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = s->c_size[i][j];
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
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->c_size[i][j])));
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (w->c_prog[i][j] > 0 && w->c_prog[i][j] < 0x4000) {
                angle = i * 0x6580 + (i % 5) * 0x6983;
                cg = w->c2_col[1];
                cb = w->c2_col[2];
                ca = s->c2_alpha[i][j];
                quad2.color.r = w->c2_col[0];
                quad2.color.g = cg;
                quad2.color.b = cb;
                quad2.color.a = ca;
                math_world_to_view(&s->c2_pos[i][j], ctl->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = s->c2_size[i][j];
                sin_a = sprite_r * math_sin(angle - 0x2000);
                cos_a = sprite_r * math_sin(angle + 0x2000);
                quad2.v[0].pos = cen_view;
                quad2.v[1].pos = cen_view;
                quad2.v[2].pos = cen_view;
                quad2.v[3].pos = cen_view;
                quad2.v[0].pos.x = quad2.v[0].pos.x + sin_a;
                quad2.v[0].pos.y = quad2.v[0].pos.y + cos_a;
                quad2.v[1].pos.x = quad2.v[1].pos.x - cos_a;
                quad2.v[1].pos.y = quad2.v[1].pos.y + sin_a;
                quad2.v[2].pos.x = quad2.v[2].pos.x - sin_a;
                quad2.v[2].pos.y = quad2.v[2].pos.y - cos_a;
                quad2.v[3].pos.x = quad2.v[3].pos.x + cos_a;
                quad2.v[3].pos.y = quad2.v[3].pos.y - sin_a;
                gfx_submit(&quad2.hdr, ot, (u32)(4.0f * (depth - s->c2_size[i][j])));
            }
        }
    }
}
