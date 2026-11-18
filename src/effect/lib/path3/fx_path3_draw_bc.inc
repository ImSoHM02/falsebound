/*
 * Draws the sprites of rings B, C and D of a path stream of the second kind (placed by fx_path3_place_bc): ring B as
 * rotated squares (tex[2]), ring C as squares of a fixed turn with the texture window of an atlas that slides with the
 * frame (tex[1], like ring A), ring D (the glints) as rotated squares again (tex[2]). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. Ring B and the glints share the quad q3.
 */
static void fx_path3_draw_bc(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q3;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view;
    Vec pt_view_c;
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
    s32 spin_angle;
    s16 rem;
    s16 tex_h;
    s16 cell_v;
    GfxOT* ot;
    s16 cell_h;
    s16 cell;
    f32 size;
    f32 off_a;
    f32 off_b;
    f32 u_left;
    f32 u_right;
    f32 v_top;
    f32 v_bot;

    cell_w = w->atlas_c[4];
    tex_w = w->atlas_c[0];
    tex_h = w->atlas_c[1];
    cell_h = w->atlas_c[5];
    cell_v = w->atlas_c[3];
    rem = FX_MOD(cell_w * w->frame, w->atlas_c[0]);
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
    q3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    blend = w->blend_b;
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            if (w->prog_b[j][k] > 0 && w->prog_b[j][k] < 0x4000) {
                spin_angle = k * 0x6580 + (k % 5) * 0x6983;
                cg = w->col_b[1];
                cb = w->col_b[2];
                ca = sc->alpha_b[j][k];
                q3.color.r = w->col_b[0];
                q3.color.g = cg;
                q3.color.b = cb;
                q3.color.a = ca;
                math_world_to_view(&sc->pos_b[j][k], ctl->view, &vpx.pos, &depth);
                pt_view = vpx.pos;
                size = sc->size_b[j][k];
                off_a = size * math_sin(spin_angle - 0x2000);
                off_b = size * math_sin(spin_angle + 0x2000);
                q3.v[0].pos = pt_view;
                q3.v[1].pos = pt_view;
                q3.v[2].pos = pt_view;
                q3.v[3].pos = pt_view;
                q3.v[0].pos.x = q3.v[0].pos.x + off_a;
                q3.v[0].pos.y = q3.v[0].pos.y + off_b;
                q3.v[1].pos.x = q3.v[1].pos.x - off_b;
                q3.v[1].pos.y = q3.v[1].pos.y + off_a;
                q3.v[2].pos.x = q3.v[2].pos.x - off_a;
                q3.v[2].pos.y = q3.v[2].pos.y - off_b;
                q3.v[3].pos.x = q3.v[3].pos.x + off_b;
                q3.v[3].pos.y = q3.v[3].pos.y - off_a;
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    cell = w->atlas_c[2] + FX_MOD(rem + k * cell_w, tex_w);
                    u_left = (f32)cell / (f32)tex_w;
                    v_top = (f32)cell_v / (f32)tex_h;
                    u_right = (f32)(cell + cell_w) / (f32)tex_w;
                    v_bot = (f32)(cell_v + cell_h) / (f32)tex_h;
                    q.v[0].uv.u = u_left;
                    q.v[0].uv.v = v_top;
                    q.v[1].uv.v = v_top;
                    q.v[3].uv.u = u_left;
                    q.v[1].uv.u = u_right;
                    q.v[2].uv.u = u_right;
                    q.v[2].uv.v = v_bot;
                    q.v[3].uv.v = v_bot;
                    cg = w->col_c[1];
                    cb = w->col_c[2];
                    ca = sc->alpha_c[j][k][i];
                    q.color.r = w->col_c[0];
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                    math_world_to_view(&sc->pos_c[j][k][i], ctl->view, &vpx.pos, &depth);
                    pt_view_c = vpx.pos;
                    size = sc->size_c[j][k][i];
                    off_a = size * math_sin(-0x2000);
                    off_b = size * math_sin(0x2000);
                    q.v[0].pos = pt_view_c;
                    q.v[1].pos = pt_view_c;
                    q.v[2].pos = pt_view_c;
                    q.v[3].pos = pt_view_c;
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
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    spin_angle = k * 0x6580 + (k % 5) * 0x6983;
                    cg = w->col_d[1];
                    cb = w->col_d[2];
                    ca = sc->alpha_d[j][k][i];
                    q3.color.r = w->col_d[0];
                    q3.color.g = cg;
                    q3.color.b = cb;
                    q3.color.a = ca;
                    math_world_to_view(&sc->pos_d[j][k][i], ctl->view, &vpx.pos, &depth);
                    pt_view = vpx.pos;
                    size = sc->size_d[j][k][i];
                    off_a = size * math_sin(spin_angle - 0x2000);
                    off_b = size * math_sin(spin_angle + 0x2000);
                    q3.v[0].pos = pt_view;
                    q3.v[1].pos = pt_view;
                    q3.v[2].pos = pt_view;
                    q3.v[3].pos = pt_view;
                    q3.v[0].pos.x = q3.v[0].pos.x + off_a;
                    q3.v[0].pos.y = q3.v[0].pos.y + off_b;
                    q3.v[1].pos.x = q3.v[1].pos.x - off_b;
                    q3.v[1].pos.y = q3.v[1].pos.y + off_a;
                    q3.v[2].pos.x = q3.v[2].pos.x - off_a;
                    q3.v[2].pos.y = q3.v[2].pos.y - off_b;
                    q3.v[3].pos.x = q3.v[3].pos.x + off_b;
                    q3.v[3].pos.y = q3.v[3].pos.y - off_a;
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}
