/*
 * Draws the 64 squares of the second part of effect b118: a camera-facing textured square (turned by an angle
 * that advances per square) for every square whose progress is in (0, 0x4000), cut out of the texture strip
 * (cell i % 3 of a row of tw / tex_w wide cells) and tinted with the state's colour and the placed alpha.
 */
static void fx_swirl2_draw(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s)
{
    FxQuad1C q;
    FxProjSlot vp;
    GfxPrim dead;
    Vec tmp;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    f32 kv;
    f32 vv;
    f32 ku;
    f32 v0;
    f32 u1;
    f32 u0;
    s32 a;
    s32 b;
    s32 i;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 ca;
    u8 cb;

    ku = (f32)w->tw / w->tex_w;
    kv = (f32)w->th / w->tex_h;
    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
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
    v0 = 0.0f;
    vv = v0 + kv;
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            u0 = ku + (f32)(i % 3) * ku;
            u1 = u0 + ku;
            q.v[0].uv.u = u0;
            q.v[3].uv.u = u0;
            q.v[1].uv.u = u1;
            q.v[2].uv.u = u1;
            q.v[0].uv.v = v0;
            q.v[1].uv.v = v0;
            q.v[2].uv.v = vv;
            q.v[3].uv.v = vv;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            a = i * 0x9580;
            b = a + (i % 5) * 0x1383;
            math_world_to_view(&s->pos[i], ctl->view, &vp.pos, &depth);
            tmp = vp.pos;
            sz = s->scale[i];
            dx = sz * fn_800A99F4(b - 0x2000);
            dy = sz * fn_800A99F4(b + 0x2000);
            q.v[0].pos = tmp;
            q.v[1].pos = tmp;
            q.v[2].pos = tmp;
            q.v[3].pos = tmp;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
