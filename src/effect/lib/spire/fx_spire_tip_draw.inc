/*
 * Draws the glow at the tip of the spire (the point and size that fx_motes128c_place stored after its 128 sprites) while
 * its alpha is not zero: a larger rectangle in the second colour with the second blend mode from stage 3 on, and the
 * rectangle itself in the first colour. Both use the fourth texture.
 */
static void fx_spire_tip_draw(FxWaveHost230* host, FxSpire* w, FxSpireScratch* s)
{
    FxRect1C q;
    FxRect1C q2;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec c;
    f32 depth;
    GfxOT* ot;
    f32 sx;
    f32 sy;
    Vec* vp;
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
    q2.hdr.flags = 0x807;
    q2.hdr.tag = 0x48;
    q2.hdr.count_m1 = 1;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[3], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[3], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    vp = &tmpx.pos;
    if (s->tipa != 0) {
        if (w->stage >= 3) {
            r = w->col_b2[0];
            g = w->col_b2[1];
            b = w->col_b2[2];
            a = s->tipa;
            q2.color.r = r;
            q2.color.g = g;
            q2.color.b = b;
            q2.color.a = a;
            math_world_to_view(&s->tip, host->view, vp, &depth);
            c = *vp;
            sy = s->tiph;
            sx = s->tipw;
            q2.v[0].pos = c;
            q2.v[1].pos = c;
            q2.v[0].pos.x -= sx;
            q2.v[0].pos.y += sy;
            q2.v[1].pos.x += sx;
            q2.v[1].pos.y -= sy;
            gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));
        }
        r = w->col_b1[0];
        g = w->col_b1[1];
        b = w->col_b1[2];
        a = s->tipa;
        q.color.r = r;
        q.color.g = g;
        q.color.b = b;
        q.color.a = a;
        math_world_to_view(&s->tip, host->view, vp, &depth);
        c = *vp;
        sy = s->tiph;
        sx = s->tipw;
        q.v[0].pos = c;
        q.v[1].pos = c;
        q.v[0].pos.x -= sx;
        q.v[0].pos.y += sy;
        q.v[1].pos.x += sx;
        q.v[1].pos.y -= sy;
        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
    }
}
