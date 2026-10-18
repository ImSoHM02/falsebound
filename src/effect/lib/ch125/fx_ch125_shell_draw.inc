/*
 * Draws the shell of b125's second part (fn_127_4CB0; fx_scrgrid_draw_r3 on the FxCh125Work layout): the 16 x 32
 * mesh of screen-copy quads round the projected shell origin, with the tables of fx_ch125_mb_place (walked with
 * fx_scrgrid_draw's indices from ta[0][0] - 67 floats: the fan reads row 0, row i the rows i - 1 and i), texture
 * tex[1] in mode 2, the colour shell_col * shell_lv / 16384 (taken once) and the alpha ramp.
 */
static void fx_ch125_shell_draw(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s)
{
    FxQuadT q;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot vpx;
    Vec p[4];
    f32 depth;
    f32* gb;
    f32* rp;
    f32* cp;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 i;
    s32 j;

    gb = &w->ta[0][0] - 67;
    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->mb_org, ctl->view, &vpx.pos, &depth);
    cr = (w->shell_col[0] * w->shell_lv) / 16384;
    cg = (w->shell_col[1] * w->shell_lv) / 16384;
    cb = (w->shell_col[2] * w->shell_lv) / 16384;
    rp = gb;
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
            cp = rp;
            for (j = 0; j < 32; j += 2) {
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[0] = vpx.pos;
                p[1].x += cp[1123];
                p[1].y += cp[1651];
                p[2].x += cp[1124];
                p[2].y += cp[1652];
                p[3].x += cp[1125];
                p[3].y += cp[1653];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos.x += cp[67];
                q.q.v[1].pos.y += cp[595];
                q.q.v[2].pos.x += cp[68];
                q.q.v[2].pos.y += cp[596];
                q.q.v[3].pos.x += cp[69];
                q.q.v[3].pos.y += cp[597];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
                cp += 2;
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
            cp = rp;
            for (j = 0; j < 32; j++) {
                p[0] = vpx.pos;
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[0].x += cp[1090];
                p[0].y += cp[1618];
                p[1].x += cp[1091];
                p[1].y += cp[1619];
                p[2].x += cp[1124];
                p[2].y += cp[1652];
                p[3].x += cp[1123];
                p[3].y += cp[1651];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[0].pos.x += cp[34];
                q.q.v[0].pos.y += cp[562];
                q.q.v[1].pos.x += cp[35];
                q.q.v[1].pos.y += cp[563];
                q.q.v[2].pos.x += cp[68];
                q.q.v[2].pos.y += cp[596];
                q.q.v[3].pos.x += cp[67];
                q.q.v[3].pos.y += cp[595];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
                cp += 1;
            }
        }
        rp += 33;
    }
}
