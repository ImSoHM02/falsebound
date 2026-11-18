/*
 * Draws the glow at the tip of the spire (the point and size that fx_motes128c_place stored after its 128 sprites)
 * while its alpha is not zero: a larger rectangle in the second colour with the second blend mode from stage 3 on, and
 * the rectangle itself in the first colour. Both use the fourth texture.
 */
static void fx_spire_tip_draw(FxWaveHost230* host, FxSpire* w, FxSpireScratch* s)
{
    FxRect1C rect;
    FxRect1C rect2;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    f32 sx;
    f32 sy;
    Vec* vp;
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
    rect.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    rect.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    rect.hdr.count_m1 = 1;
    rect.hdr.tex_layers = 0;
    rect.hdr.vtx_prog = 0x9D9DBull;
    rect.hdr.next = NULL;
    prim_set_mtx(&rect.hdr, 1);
    rect2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    rect2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    rect2.hdr.count_m1 = 1;
    rect2.hdr.tex_layers = 0;
    rect2.hdr.vtx_prog = 0x9D9DBull;
    rect2.hdr.next = NULL;
    prim_set_mtx(&rect2.hdr, 1);
    prim_set_tex_keep_mode(&rect.hdr, w->tex[3], 0);
    rect.v[0].uv.u = 0.0f;
    rect.v[0].uv.v = 0.0f;
    rect.v[1].uv.u = 1.0f;
    rect.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&rect.hdr, 0);
    prim_set_tex_keep_mode(&rect2.hdr, w->tex[3], 0);
    rect2.v[0].uv.u = 0.0f;
    rect2.v[0].uv.v = 0.0f;
    rect2.v[1].uv.u = 1.0f;
    rect2.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&rect2.hdr, 1);
    prim_set_flag_bits(&rect.hdr, 0x40000);
    prim_set_flag_bits(&rect2.hdr, 0x40000);
    vp = &tmpx.pos;
    if (s->tipa != 0) {
        if (w->stage >= 3) {
            cr = w->col_b2[0];
            cg = w->col_b2[1];
            cb = w->col_b2[2];
            ca = s->tipa;
            rect2.color.r = cr;
            rect2.color.g = cg;
            rect2.color.b = cb;
            rect2.color.a = ca;
            math_world_to_view(&s->tip, host->view, vp, &depth);
            cen_view = *vp;
            sy = s->tiph;
            sx = s->tipw;
            rect2.v[0].pos = cen_view;
            rect2.v[1].pos = cen_view;
            rect2.v[0].pos.x -= sx;
            rect2.v[0].pos.y += sy;
            rect2.v[1].pos.x += sx;
            rect2.v[1].pos.y -= sy;
            gfx_submit(&rect2.hdr, ot, (u32)(4.0f * depth));
        }
        cr = w->col_b1[0];
        cg = w->col_b1[1];
        cb = w->col_b1[2];
        ca = s->tipa;
        rect.color.r = cr;
        rect.color.g = cg;
        rect.color.b = cb;
        rect.color.a = ca;
        math_world_to_view(&s->tip, host->view, vp, &depth);
        cen_view = *vp;
        sy = s->tiph;
        sx = s->tipw;
        rect.v[0].pos = cen_view;
        rect.v[1].pos = cen_view;
        rect.v[0].pos.x -= sx;
        rect.v[0].pos.y += sy;
        rect.v[1].pos.x += sx;
        rect.v[1].pos.y -= sy;
        gfx_submit(&rect.hdr, ot, (u32)(4.0f * depth));
    }
}
