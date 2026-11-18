/*
 * Draws the sprites of rings B and C of a path stream (placed by fx_path_place_bc) as rotated squares with the
 * whole texture: ring B in its own colour, ring C in another; a sprite is drawn only while its progress is strictly
 * between 0 and 0x4000.
 */
static void fx_path_draw_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view;
    f32 depth;
    s32 i;
    GfxOT* ot;
    s32 j;
    s32 k;
    s32 blend;
    s32 spin_angle;
    f32 size;
    f32 off_a;
    f32 off_b;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    blend = w->blend_b;
    prim_set_tex_keep_mode(&q.hdr, w->tex1, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.hdr, blend);
    }
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 24; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                spin_angle = j * 0x6580 + (j % 5) * 0x6983;
                cr = w->col_b[0];
                cg = w->col_b[1];
                cb = w->col_b[2];
                ca = sc->alpha_b[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&sc->pos_b[i][j], ctl->view, &vpx.pos, &depth);
                pt_view = vpx.pos;
                size = sc->size_b[i][j];
                off_a = size * math_sin(spin_angle - 0x2000);
                off_b = size * math_sin(spin_angle + 0x2000);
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
    for (k = 0; k < ctl->nb; k++) {
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 10; j++) {
                if (w->prog_c[k][i][j] > 0 && w->prog_c[k][i][j] < 0x4000) {
                    spin_angle = i * 0x6580 + (i % 5) * 0x6983;
                    cr = w->col_c[0];
                    cg = w->col_c[1];
                    cb = w->col_c[2];
                    ca = sc->alpha_c[k][i][j];
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                    math_world_to_view(&sc->pos_c[k][i][j], ctl->view, &vpx.pos, &depth);
                    pt_view = vpx.pos;
                    size = sc->size_c[k][i][j];
                    off_a = size * math_sin(spin_angle - 0x2000);
                    off_b = size * math_sin(spin_angle + 0x2000);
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
}
