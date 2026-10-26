/*
 * Draws b178's sparks as turned squares of tex[2] (the fx_volley_trail_draw shape): a spark is drawn while its
 * progress is strictly between 0 and 0x4000, its colour scaled by its alpha over the colour's own alpha, its angle
 * i x 0x1850 + (i % 3) x 0x850 + frame x sspin; all at priority 0.
 */
static void fx_b178_sparks_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec vp;
    f32 depth;
    GfxOT* ot;
    int i;
    s32 spin;
    s32 a;
    u8 cr;
    u8 cg;
    u8 cb;
    f32 su;
    f32 sz;
    f32 sv;

    ot = fn_800A1998();
    spin = w->sspin * w->frame;
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 192; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            a = i * 0x1850 + (i % 3) * 0x850 + spin;
            cg = FX_DIV(w->scol[1] * s->salpha[i], w->scol[3]);
            cb = FX_DIV(w->scol[2] * s->salpha[i], w->scol[3]);
            cr = FX_DIV(w->scol[0] * s->salpha[i], w->scol[3]);
            q.color.a = s->salpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            math_world_to_view(&s->spos[i], ctl->view, &p2.pos, &depth);
            vp = p2.pos;
            sz = s->ssize[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp;
            q.v[1].pos = vp;
            q.v[2].pos = vp;
            q.v[3].pos = vp;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
