/*
 * Draws Kuriboh's two-layer motes (z034, fn_12_337C): fx_orbs3_draw for the 80 motes of FxKuriWork with the current
 * target's matrix (w->mtx[w->cur]); the second layer (odd motes) is drawn at its own point (mote2, projected again)
 * at 1.2 times the size, and every square of both layers is sorted by the depth of the last projected point.
 */
static void fx_kuri_orbs_draw(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxPrim1 p2;
    Vec va;
    Vec vb;
    Vec vc;
    f32 depth;
    s32 i;
    s32 a;
    s32 cur;
    s32 base;
    f32 sz;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = fn_800A1998();
    base = w->spin3 * w->tick;
    cur = w->cur;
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
    q3.hdr.flags = 0x806;
    q3.hdr.tag = 0x70;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 80; i++) {
        if (w->prog3[i] > 0 && w->prog3[i] < 0x4000) {
            a = i * 0x1850 + (i % 3) * 0x850 + base;
            math_world_to_view(&s->mote[i], w->mtx[cur], &p2.pos, &depth);
            if (s->mote_a1[i] != 0) {
                cr = w->col3[0];
                cg = w->col3[1];
                cb = w->col3[2];
                if (i % 2 != 0) {
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = s->mote_a1[i];
                    va = p2.pos;
                    sz = s->mote_size[i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
                    q.v[0].pos = va;
                    q.v[1].pos = va;
                    q.v[2].pos = va;
                    q.v[3].pos = va;
                    q.v[0].pos.x = q.v[0].pos.x + su;
                    q.v[0].pos.y = q.v[0].pos.y + sv;
                    q.v[1].pos.x = q.v[1].pos.x - sv;
                    q.v[1].pos.y = q.v[1].pos.y + su;
                    q.v[2].pos.x = q.v[2].pos.x - su;
                    q.v[2].pos.y = q.v[2].pos.y - sv;
                    q.v[3].pos.x = q.v[3].pos.x + sv;
                    q.v[3].pos.y = q.v[3].pos.y - su;
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                } else {
                    q2.color.r = cr;
                    q2.color.g = cg;
                    q2.color.b = cb;
                    q2.color.a = s->mote_a1[i];
                    vb = p2.pos;
                    sz = s->mote_size[i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
                    q2.v[0].pos = vb;
                    q2.v[1].pos = vb;
                    q2.v[2].pos = vb;
                    q2.v[3].pos = vb;
                    q2.v[0].pos.x = q2.v[0].pos.x + su;
                    q2.v[0].pos.y = q2.v[0].pos.y + sv;
                    q2.v[1].pos.x = q2.v[1].pos.x - sv;
                    q2.v[1].pos.y = q2.v[1].pos.y + su;
                    q2.v[2].pos.x = q2.v[2].pos.x - su;
                    q2.v[2].pos.y = q2.v[2].pos.y - sv;
                    q2.v[3].pos.x = q2.v[3].pos.x + sv;
                    q2.v[3].pos.y = q2.v[3].pos.y - su;
                    gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
            if (s->mote_a2[i] != 0) {
                if (i % 2 != 0) {
                    math_world_to_view(&s->mote2[i], w->mtx[cur], &p2.pos, &depth);
                    cr = FX_DIV(w->col3[4] * s->mote_a2[i], w->col3[7]);
                    cg = FX_DIV(w->col3[5] * s->mote_a2[i], w->col3[7]);
                    cb = FX_DIV(w->col3[6] * s->mote_a2[i], w->col3[7]);
                    q3.color.a = s->mote_a2[i];
                    q3.color.r = cr;
                    q3.color.g = cg;
                    q3.color.b = cb;
                    vc = p2.pos;
                    sz = 1.2f * s->mote_size[i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
                    q3.v[0].pos = vc;
                    q3.v[1].pos = vc;
                    q3.v[2].pos = vc;
                    q3.v[3].pos = vc;
                    q3.v[0].pos.x = q3.v[0].pos.x + su;
                    q3.v[0].pos.y = q3.v[0].pos.y + sv;
                    q3.v[1].pos.x = q3.v[1].pos.x - sv;
                    q3.v[1].pos.y = q3.v[1].pos.y + su;
                    q3.v[2].pos.x = q3.v[2].pos.x - su;
                    q3.v[2].pos.y = q3.v[2].pos.y - sv;
                    q3.v[3].pos.x = q3.v[3].pos.x + sv;
                    q3.v[3].pos.y = q3.v[3].pos.y - su;
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
        }
    }
}
