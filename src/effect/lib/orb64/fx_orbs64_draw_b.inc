/*
 * Draws the 64 orbs of ring 2 of the double orb ring (placed by fx_orbs64_place_b) as rotated squares: like
 * fx_orbs64_draw_a without the trail, but the texture window of orb i is the cell i % ncell2 of the ring's table.
 */
static void fx_orbs64_draw_b(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec p;
    Vec vp2;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 a;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 su;
    f32 sz;
    f32 sv;

    ot = fn_800A1998();
    base = w->spin2 * w->frame;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[3], 0);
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
    for (i = 0; i < 64; i++) {
        if (w->prog2[i] > 0 && w->prog2[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + base;
            q.v[0].uv.u = (f32)w->cells2.u[FX_MOD(i, w->ncell2)] / w->tw2;
            q.v[0].uv.v = (f32)w->cells2.v[FX_MOD(i, w->ncell2)] / w->th2;
            q.v[1].uv.u = (f32)(w->cells2.u[FX_MOD(i, w->ncell2)] + w->cells2.du[FX_MOD(i, w->ncell2)]) / w->tw2;
            q.v[1].uv.v = (f32)w->cells2.v[FX_MOD(i, w->ncell2)] / w->th2;
            q.v[2].uv.u = (f32)(w->cells2.u[FX_MOD(i, w->ncell2)] + w->cells2.du[FX_MOD(i, w->ncell2)]) / w->tw2;
            q.v[2].uv.v = (f32)(w->cells2.v[FX_MOD(i, w->ncell2)] + w->cells2.dv[FX_MOD(i, w->ncell2)]) / w->th2;
            q.v[3].uv.u = (f32)w->cells2.u[FX_MOD(i, w->ncell2)] / w->tw2;
            q.v[3].uv.v = (f32)(w->cells2.v[FX_MOD(i, w->ncell2)] + w->cells2.dv[FX_MOD(i, w->ncell2)]) / w->th2;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->alpha2[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            PSVECAdd(&s->org, &s->pos2[i], &p);
            math_world_to_view(&p, ctl->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = s->scale2[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->scale2[i])));
        }
    }
}
