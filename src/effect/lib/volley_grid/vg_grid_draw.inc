/*
 * Draws the 24 x 16 grid of the vgrid family (template; the wrapper defines VG_GD, VG_WORK, VG_SCRATCH): fx_grid24_draw
 * with two quads of tex[3], one per part. The ring points of the running rows use the first quad (additive blend set
 * with prim_set_flag_bits), the grid points whose second progress counter is inside (0, 0x4000) the second one (default
 * blend). Every point is transformed with the controller's view matrix and drawn at its scale, turned by an angle that
 * depends on its row, sorted by depth.
 */
static void VG_GD(FxWaveCtl* ctl, VG_WORK* w, VG_SCRATCH* s)
{
    s32 acc;
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view2;
    f32 depth;
    s32 i;
    s32 j;
    s32 turn;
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
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[3], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[3], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            acc = i * 0x6580;
            turn = acc + (i % 5) * 0x6983;
            cr = w->row_col[0];
            cg = w->row_col[1];
            cb = w->row_col[2];
            ca = s->row_alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->row_pos[i], ctl->view, &vpx.pos, &depth);
            pt_view2 = vpx.pos;
            pt_size = s->row_y[i];
            off_a = pt_size * math_sin(turn - 0x2000);
            off_b = pt_size * math_sin(turn + 0x2000);
            q.v[0].pos = pt_view2;
            q.v[1].pos = pt_view2;
            q.v[2].pos = pt_view2;
            q.v[3].pos = pt_view2;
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
                turn = i * 0x6580 + (i % 5) * 0x6983;
                cr = w->g_col[0];
                cg = w->g_col[1];
                cb = w->g_col[2];
                ca = s->galpha[i][j];
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->gpos[i][j], ctl->view, &vpx.pos, &depth);
                pt_view2 = vpx.pos;
                pt_size = s->gy[i][j];
                off_a = pt_size * math_sin(turn - 0x2000);
                off_b = pt_size * math_sin(turn + 0x2000);
                q2.v[0].pos = pt_view2;
                q2.v[1].pos = pt_view2;
                q2.v[2].pos = pt_view2;
                q2.v[3].pos = pt_view2;
                q2.v[0].pos.x = q2.v[0].pos.x + off_a;
                q2.v[0].pos.y = q2.v[0].pos.y + off_b;
                q2.v[1].pos.x = q2.v[1].pos.x - off_b;
                q2.v[1].pos.y = q2.v[1].pos.y + off_a;
                q2.v[2].pos.x = q2.v[2].pos.x - off_a;
                q2.v[2].pos.y = q2.v[2].pos.y - off_b;
                q2.v[3].pos.x = q2.v[3].pos.x + off_b;
                q2.v[3].pos.y = q2.v[3].pos.y - off_a;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
