/*
 * Draws the 24 x 16 grid effect (placed by fx_grid24_place) as rotated
 * textured squares (b136: the colours scaled by the alpha over its maximum): first the 24 ring points of the rows that are running, then
 * the grid points whose second progress counter is inside (0, 0x4000). Every
 * point is transformed into view space and drawn at its scale, turned by an
 * angle that depends on its row, sorted by depth. `view3d` supplies the view
 * matrix (+0x230) of the effect's work area.
 */
static void fx_grid24_draw_n1(struct FxOrbView* view3d, FxGrid128Work* w, FxGrid128Scratch* s)
{
    s32 acc;
    GfxOT* ot;
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 j;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    p2.flags = 0;
    p2.count_m1 = 0;
    p2.tag = 0x28;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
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
            a = acc + (i % 5) * 0x6983;
            cr = FX_DIV(w->row_color[0] * s->row_alpha[i], w->row_amax);
            cg = FX_DIV(w->row_color[1] * s->row_alpha[i], w->row_amax);
            cb = FX_DIV(w->row_color[2] * s->row_alpha[i], w->row_amax);
            ca = s->row_alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->row_pos[i], view3d->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = s->row_y[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp2;
            q.v[1].pos = vp2;
            q.v[2].pos = vp2;
            q.v[3].pos = vp2;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                a = i * 0x6580 + (i % 5) * 0x6983;
                cr = FX_DIV(w->g_color[0] * s->alpha[i][j], w->g_amax);
                cg = FX_DIV(w->g_color[1] * s->alpha[i][j], w->g_amax);
                cb = FX_DIV(w->g_color[2] * s->alpha[i][j], w->g_amax);
                ca = s->alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pos[i][j], view3d->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = s->y[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp2;
                q.v[1].pos = vp2;
                q.v[2].pos = vp2;
                q.v[3].pos = vp2;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
