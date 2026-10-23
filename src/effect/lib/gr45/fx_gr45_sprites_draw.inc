/*
 * Draws the 384 sparks of b045's spark grid (fn_92_1244; fx_dpath_draw_a with three colour sets and a depth limit) as
 * rotated squares with the whole texture tex[0]: a spark is drawn while its progress is strictly between 0 and 0x4000
 * and it is farther than near_s. A second quad prim for tex[2] is set up like the first but never drawn.
 */
static void fx_gr45_sprites_draw(FxWaveCtl* ctl, FxGr45Work* w, FxGr45Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    s32 i;
    GfxOT* ot;
    s32 a;
    f32 su;
    f32 sz;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    p2.flags = 0;
    p2.tag = 0x28;
    p2.count_m1 = 0;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.tag = 0x70;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 384; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = i * 0x6580 + (i % 5) * 0x6983;
            cr = w->cr[i % 3];
            cg = w->cg[i % 3];
            cb = w->cb[i % 3];
            ca = sc->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts[i], ctl->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = sc->size[i];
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
            if (w->near_s < depth) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
