/*
 * Draws the 128 glow sprites of the spire effects (placed by fx_motes128c_place) while their alpha is not zero: the
 * point is moved to view space through the effect's first matrix and the sprite is a rectangle prim of the stored
 * half sizes (size1 wide, size2 high) in the first colour.
 */
static void fx_spire_sprites_draw(void* unused, FxSpire* w, FxSpireScratch* s)
{
    FxRect1C rect;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 i;
    f32 sx;
    f32 sy;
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
    prim_set_tex_keep_mode(&rect.hdr, w->tex[0], 0);
    rect.v[0].uv.u = 0.0f;
    rect.v[0].uv.v = 0.0f;
    rect.v[1].uv.u = 1.0f;
    rect.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&rect.hdr, 0);
    prim_set_flag_bits(&rect.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (s->alpha128[i] != 0) {
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = s->alpha128[i];
            rect.color.r = cr;
            rect.color.g = cg;
            rect.color.b = cb;
            rect.color.a = ca;
            math_world_to_view(&s->pts128[i], w->mtx1, &tmpx.pos, &depth);
            cen_view = tmpx.pos;
            sy = s->size2[i];
            sx = s->size1[i];
            rect.v[0].pos = cen_view;
            rect.v[1].pos = cen_view;
            rect.v[0].pos.x -= sx;
            rect.v[0].pos.y += sy;
            rect.v[1].pos.x += sx;
            rect.v[1].pos.y -= sy;
            gfx_submit(&rect.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
