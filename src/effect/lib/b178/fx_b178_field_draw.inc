/*
 * Draws b178's field: every sprite of the 30 x 30 grid as a turned square of tex[5] round target + its position, in
 * the field colour with the field alpha, at the last priority (-1). The sprite angle is
 * (i % 5) x 0x6983 + (i + j) x 0x4580 + (j % 7) x 0x2569.
 */
static void fx_b178_field_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec pt;
    Vec vp;
    f32 depth;
    u8 cr;
    u8 cb;
    u8 cg;
    u8 ca;
    int i;
    int j;
    s32 a;
    GfxOT* ot;
    f32 su;
    f32 sz;
    f32 sv;

    ot = fn_800A1998();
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[5], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    cr = w->fcol[0];
    cg = w->fcol[1];
    cb = w->fcol[2];
    ca = s->falpha;
    q.color.r = cr;
    q.color.g = cg;
    q.color.b = cb;
    q.color.a = ca;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 30; j++) {
            PSVECAdd(&ctl->dst, &w->field[i][j], &pt);
            a = (i % 5) * 0x6983 + (i + j) * 0x4580 + (j % 7) * 0x2569;
            math_world_to_view(&pt, ctl->view, &p2.pos, &depth);
            vp = p2.pos;
            sz = w->fsize[i][j];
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
            gfx_submit(&q.hdr, ot, -1);
        }
    }
}
