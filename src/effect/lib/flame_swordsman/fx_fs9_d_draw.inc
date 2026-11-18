/*
 * Draws z009's target sparks D (fx_fs9_d_place): every spark whose progress is inside (0, 0x4000) as a square of
 * its size turned by n * 0x1850 + (n % 3) * 0x850 + d_spin * frame, the whole of tex[2], blend mode 1, colour d_col,
 * sorted by depth.
 */
static void fx_fs9_d_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    FxQuad1C quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 j;
    s32 phase;
    s32 angle;
    s32 i;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 sprite_r;
    f32 cos_a;
    f32 sin_a;

    ot = gfx_get_ot();
    phase = w->d_spin * w->frame;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[2], 0);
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 80; j++) {
            if (w->d_prog[i][j] > 0 && w->d_prog[i][j] < 0x4000) {
                angle = j * 0x1850 + (j % 3) * 0x850 + phase;
                cg = w->d_col[1];
                cb = w->d_col[2];
                ca = s->d_alpha[i][j];
                quad.color.r = w->d_col[0];
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->d_pos[i][j], ctl->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = s->d_size[i][j];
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
