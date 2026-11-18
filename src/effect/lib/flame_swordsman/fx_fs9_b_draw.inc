/*
 * Draws z009's target sparks B (fx_fs9_b_place): every spark whose progress is inside (0, 0x4000) as a square of
 * its size turned by n * 0x1850 + (n % 3) * 0x850 + b_spin * frame, textured with a cell of the animated atlas (as
 * fx_fs9_c_draw, one cell width per spark; the prim starts with the b_atlas cell), tex[0], blend mode 1, colour
 * b_col, sorted by depth.
 */
static void fx_fs9_b_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    s16 tex_w;
    f32 sin_a;
    GfxOT* ot;
    s32 frame;
    s32 phase;
    s32 i;
    s32 j;
    s16 cell_w;
    s32 angle;
    s16 scroll;
    s16 tex_h;
    s16 cell_v;
    s16 cell_h;
    s16 cell;
    f32 sprite_r;
    f32 cos_a;
    f32 bottom_v;
    f32 left_u2;
    f32 top_v2;
    f32 right_u2;
    f32 bottom_v2;
    f32 right_u;
    f32 top_v;
    f32 left_u;

    ot = gfx_get_ot();
    frame = w->frame;
    cell_w = w->atlas[4];
    tex_w = w->atlas[0];
    tex_h = w->atlas[1];
    cell_v = w->atlas[3];
    cell_h = w->atlas[5];
    phase = w->b_spin * frame;
    scroll = FX_MOD(cell_w * frame, w->atlas[0]);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    bottom_v = (f32)(w->b_atlas[1] + w->b_atlas[3]) / w->b_th;
    left_u = (f32)w->b_atlas[0] / w->b_tw;
    right_u = (f32)(w->b_atlas[0] + w->b_atlas[2]) / w->b_tw;
    top_v = (f32)w->b_atlas[1] / w->b_th;
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
    quad.v[0].uv.u = left_u;
    quad.v[0].uv.v = top_v;
    quad.v[1].uv.u = right_u;
    quad.v[1].uv.v = top_v;
    quad.v[2].uv.u = right_u;
    quad.v[2].uv.v = bottom_v;
    quad.v[3].uv.u = left_u;
    quad.v[3].uv.v = bottom_v;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 80; j++) {
            if (w->b_prog[i][j] > 0 && w->b_prog[i][j] < 0x4000) {
                angle = j * 0x1850 + (j % 3) * 0x850 + phase;
                cell = w->atlas[2] + FX_MOD(scroll + j * cell_w, tex_w);
                left_u2 = (f32)cell / (f32)tex_w;
                top_v2 = (f32)cell_v / (f32)tex_h;
                quad.v[0].uv.u = left_u2;
                quad.v[3].uv.u = left_u2;
                quad.v[0].uv.v = top_v2;
                quad.v[1].uv.v = top_v2;
                right_u2 = (f32)(cell + cell_w) / (f32)tex_w;
                bottom_v2 = (f32)(cell_v + cell_h) / (f32)tex_h;
                quad.v[1].uv.u = right_u2;
                quad.v[2].uv.u = right_u2;
                quad.v[2].uv.v = bottom_v2;
                quad.v[3].uv.v = bottom_v2;
                cg = w->b_col[1];
                cb = w->b_col[2];
                ca = s->b_alpha[i][j];
                quad.color.r = w->b_col[0];
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->b_pos[i][j], ctl->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = s->b_size[i][j];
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
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
