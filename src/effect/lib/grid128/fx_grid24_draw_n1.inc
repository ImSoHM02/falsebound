/*
 * Draws the 24 x 16 grid effect (placed by fx_grid24_place) as rotated
 * textured squares (b136: the colours scaled by the alpha over its maximum): first the 24 ring points of the rows that
 * are running, then the grid points whose second progress counter is inside (0, 0x4000). Every point is transformed
 * into view space and drawn at its scale, turned by an angle that depends on its row, sorted by depth. `view3d`
 * supplies the view matrix (+0x230) of the effect's work area.
 */
static void fx_grid24_draw_n1(struct FxOrbView* view3d, FxGrid128Work* w, FxGrid128Scratch* s)
{
    s32 acc;
    GfxOT* ot;
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view;
    f32 depth;
    s32 i;
    s32 j;
    s32 spin_angle;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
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
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            acc = i * 0x6580;
            spin_angle = acc + (i % 5) * 0x6983;
            cr = FX_DIV(w->row_color[0] * s->row_alpha[i], w->row_amax);
            cg = FX_DIV(w->row_color[1] * s->row_alpha[i], w->row_amax);
            cb = FX_DIV(w->row_color[2] * s->row_alpha[i], w->row_amax);
            ca = s->row_alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->row_pos[i], view3d->view, &vpx.pos, &depth);
            pt_view = vpx.pos;
            pt_size = s->row_y[i];
            off_a = pt_size * math_sin(spin_angle - 0x2000);
            off_b = pt_size * math_sin(spin_angle + 0x2000);
            q.v[0].pos = pt_view;
            q.v[1].pos = pt_view;
            q.v[2].pos = pt_view;
            q.v[3].pos = pt_view;
            q.v[0].pos.x = q.v[0].pos.x + off_a;
            q.v[0].pos.y = q.v[0].pos.y + off_b;
            q.v[1].pos.x = q.v[1].pos.x - off_b;
            q.v[1].pos.y = q.v[1].pos.y + off_a;
            q.v[2].pos.x = q.v[2].pos.x - off_a;
            q.v[2].pos.y = q.v[2].pos.y - off_b;
            q.v[3].pos.x = q.v[3].pos.x + off_b;
            q.v[3].pos.y = q.v[3].pos.y - off_a;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                spin_angle = i * 0x6580 + (i % 5) * 0x6983;
                cr = FX_DIV(w->g_color[0] * s->alpha[i][j], w->g_amax);
                cg = FX_DIV(w->g_color[1] * s->alpha[i][j], w->g_amax);
                cb = FX_DIV(w->g_color[2] * s->alpha[i][j], w->g_amax);
                ca = s->alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pos[i][j], view3d->view, &vpx.pos, &depth);
                pt_view = vpx.pos;
                pt_size = s->y[i][j];
                off_a = pt_size * math_sin(spin_angle - 0x2000);
                off_b = pt_size * math_sin(spin_angle + 0x2000);
                q.v[0].pos = pt_view;
                q.v[1].pos = pt_view;
                q.v[2].pos = pt_view;
                q.v[3].pos = pt_view;
                q.v[0].pos.x = q.v[0].pos.x + off_a;
                q.v[0].pos.y = q.v[0].pos.y + off_b;
                q.v[1].pos.x = q.v[1].pos.x - off_b;
                q.v[1].pos.y = q.v[1].pos.y + off_a;
                q.v[2].pos.x = q.v[2].pos.x - off_a;
                q.v[2].pos.y = q.v[2].pos.y - off_b;
                q.v[3].pos.x = q.v[3].pos.x + off_b;
                q.v[3].pos.y = q.v[3].pos.y - off_a;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
