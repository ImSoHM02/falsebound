/*
 * Draws the 128 glow sprites of the spire effects (placed by fx_motes128c_place) while their alpha is not zero: the
 * point is moved to view space through the effect's first matrix and the sprite is a rectangle prim of the stored
 * half sizes (size1 wide, size2 high) in the first colour.
 */
static void fx_spire_sprites_draw(void* unused, FxSpire* w, FxSpireScratch* s)
{
    FxRect1C q;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec c;
    f32 depth;
    GfxOT* ot;
    s32 i;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x807;
    q.hdr.tag = 0x48;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (s->alpha128[i] != 0) {
            r = w->col_a[0];
            g = w->col_a[1];
            b = w->col_a[2];
            a = s->alpha128[i];
            q.color.r = r;
            q.color.g = g;
            q.color.b = b;
            q.color.a = a;
            math_world_to_view(&s->pts128[i], w->mtx1, &tmpx.pos, &depth);
            c = tmpx.pos;
            sy = s->size2[i];
            sx = s->size1[i];
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[0].pos.x -= sx;
            q.v[0].pos.y += sy;
            q.v[1].pos.x += sx;
            q.v[1].pos.y -= sy;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
