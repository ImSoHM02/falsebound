/*
 * Draws the shell of b125's second part (fn_127_4CB0; fx_scrgrid_draw_r3 on the FxCh125Work layout): the 16 x 32
 * mesh of screen-copy quads round the projected shell origin, with the tables of fx_ch125_mb_place (walked with
 * fx_scrgrid_draw's indices from ta[0][0] - 67 floats: the fan reads row 0, row i the rows i - 1 and i), texture
 * tex[1] in mode 2, the colour shell_col * shell_lv / 16384 (taken once) and the alpha ramp.
 */
static void fx_ch125_shell_draw(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s)
{
    s32 i;
    s32 j;
    FxQuadT q;
    GfxOT* ot;
    Vec p[4];
    FxPrim1 dead; /* the projected centre goes into its vertex */
    f32 depth;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->mb_org, ctl->view, &dead.pos, &depth);
    cr = (w->shell_col[0] * w->shell_lv) / 16384;
    cg = (w->shell_col[1] * w->shell_lv) / 16384;
    cb = (w->shell_col[2] * w->shell_lv) / 16384;
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[i + 1];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[i + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[i + 1];
            for (j = 0; j < 32; j += 2) {
                p[0] = dead.pos;
                p[1] = dead.pos;
                p[2] = dead.pos;
                p[3] = dead.pos;
                p[1].x += w->tc[i][j];
                p[1].y += w->td[i][j];
                p[2].x += w->tc[i][j + 1];
                p[2].y += w->td[i][j + 1];
                p[3].x += w->tc[i][j + 2];
                p[3].y += w->td[i][j + 2];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = dead.pos;
                q.q.v[1].pos = dead.pos;
                q.q.v[2].pos = dead.pos;
                q.q.v[3].pos = dead.pos;
                q.q.v[1].pos.x += w->ta[i][j];
                q.q.v[1].pos.y += w->tb[i][j];
                q.q.v[2].pos.x += w->ta[i][j + 1];
                q.q.v[2].pos.y += w->tb[i][j + 1];
                q.q.v[3].pos.x += w->ta[i][j + 2];
                q.q.v[3].pos.y += w->tb[i][j + 2];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
            }
        } else {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[i];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[i + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[i + 1];
            for (j = 0; j < 32; j++) {
                p[0] = dead.pos;
                p[1] = dead.pos;
                p[2] = dead.pos;
                p[3] = dead.pos;
                p[0].x += w->tc[i - 1][j];
                p[0].y += w->td[i - 1][j];
                p[1].x += w->tc[i - 1][j + 1];
                p[1].y += w->td[i - 1][j + 1];
                p[2].x += w->tc[i][j + 1];
                p[2].y += w->td[i][j + 1];
                p[3].x += w->tc[i][j];
                p[3].y += w->td[i][j];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = dead.pos;
                q.q.v[1].pos = dead.pos;
                q.q.v[2].pos = dead.pos;
                q.q.v[3].pos = dead.pos;
                q.q.v[0].pos.x += w->ta[i - 1][j];
                q.q.v[0].pos.y += w->tb[i - 1][j];
                q.q.v[1].pos.x += w->ta[i - 1][j + 1];
                q.q.v[1].pos.y += w->tb[i - 1][j + 1];
                q.q.v[2].pos.x += w->ta[i][j + 1];
                q.q.v[2].pos.y += w->tb[i][j + 1];
                q.q.v[3].pos.x += w->ta[i][j];
                q.q.v[3].pos.y += w->tb[i][j];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
            }
        }
    }
}
