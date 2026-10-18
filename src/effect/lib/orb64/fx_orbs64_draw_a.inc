/*
 * Draws the 64 orbs of ring 1 of the double orb ring (placed by fx_orbs64_place_a) as rotated squares with the
 * whole texture, and a second, dimmer square (blend mode 2, the trail position of the scratch, the trail colour in
 * proportion to the orb alpha) behind every orb whose number is not a multiple of four. An orb is drawn only
 * while its progress is strictly between 0 and 0x4000.
 */
static void fx_orbs64_draw_a(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s)
{
    FxQuad1C q;
    FxQuad1C tq;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec p;
    Vec vp2;
    Vec vp3;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 a;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tr;
    u8 tg;
    u8 tb;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
    base = w->spin1 * w->frame;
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
    tq.hdr.flags = 0x806;
    tq.hdr.tag = 0x70;
    tq.hdr.count_m1 = 3;
    tq.hdr.tex_layers = 0;
    tq.hdr.vtx_prog = 0x9D9D9D9DBull;
    tq.hdr.next = NULL;
    prim_set_mtx(&tq.hdr, 1);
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
    prim_set_tex_keep_mode(&tq.hdr, w->tex[1], 0);
    tq.v[0].uv.u = 0.0f;
    tq.v[0].uv.v = 0.0f;
    tq.v[1].uv.u = 1.0f;
    tq.v[1].uv.v = 0.0f;
    tq.v[2].uv.u = 1.0f;
    tq.v[2].uv.v = 1.0f;
    tq.v[3].uv.u = 0.0f;
    tq.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&tq.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&tq.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog1[i] > 0 && w->prog1[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col1[0];
            cg = w->col1[1];
            cb = w->col1[2];
            ca = s->alpha1[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            PSVECAdd(&s->org, &s->pos1[i], &p);
            math_world_to_view(&p, ctl->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = s->scale1[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->scale1[i])));
            if (i % 4 != 0) {
                tr = FX_DIV(w->tint1[0] * s->alpha1[i], w->col1[3]);
                tg = FX_DIV(w->tint1[1] * s->alpha1[i], w->col1[3]);
                tb = FX_DIV(w->tint1[2] * s->alpha1[i], w->col1[3]);
                tq.color.a = s->alpha1[i];
                tq.color.r = tr;
                tq.color.g = tg;
                tq.color.b = tb;
                PSVECAdd(&s->org, &s->trail1[i], &p);
                math_world_to_view(&p, ctl->view, &vpx.pos, &depth);
                vp3 = vpx.pos;
                sz = s->scale1[i];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                tq.v[0].pos = vp3;
                tq.v[1].pos = vp3;
                tq.v[2].pos = vp3;
                tq.v[3].pos = vp3;
                tq.v[0].pos.x = tq.v[0].pos.x + su;
                tq.v[0].pos.y = tq.v[0].pos.y + sv;
                tq.v[1].pos.x = tq.v[1].pos.x - sv;
                tq.v[1].pos.y = tq.v[1].pos.y + su;
                tq.v[2].pos.x = tq.v[2].pos.x - su;
                tq.v[2].pos.y = tq.v[2].pos.y - sv;
                tq.v[3].pos.x = tq.v[3].pos.x + sv;
                tq.v[3].pos.y = tq.v[3].pos.y - su;
                gfx_submit(&tq.hdr, ot, (u32)(4.0f * (depth - s->scale1[i])));
            }
        }
    }
}
