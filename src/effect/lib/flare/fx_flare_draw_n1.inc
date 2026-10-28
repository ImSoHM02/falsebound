/*
 * Draws the flares of the z257 family (FxFlareWorkC: the count and the blend mode are work fields, eight more bytes before the
 * phase rate) as fx_flare_draw does the ten of FxFlareWork: textured screen-space quads round the projected position of `s->pos` (the
 * screen copy of the first target's model is the texture). Quad i is the rectangle of half size
 * (grow_x, grow_y) * progress / 0x4000 round the point, shifted against the point's offset from the screen
 * centre and wobbled by two sines of the phase (which advances by 0x3583 and 0x5583 per quad), then clamped to the
 * screen. Two more prims are set up and never drawn.
 */
static void fx_flare_draw_n1(FxWaveHost230* host, FxFlareWorkC* w, FxFlareScratch* s)
{
    GfxPrim dead;
    Vec c;
    Vec e;
    f32 depth;
    f32 ex;
    Vec pts[4];
    f32 hx;
    f32 ey;
    s32 i;
    FxQuadT q;
    s32 a;
    f32 su;
    f32 hy;
    FxQuadCP p3;
    s32 p;
    f32 wx;
    FxProjSlot24 vp;
    Vec cv[4];
    Vec off;
    f32 wy;
    GfxOT* ot;
    Vec wob;
    f32 t;

    a = w->phase;
    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    p3.hdr.flags = 0x86;
    p3.hdr.tag = 0x58;
    p3.hdr.count_m1 = 3;
    p3.hdr.tex_layers = 0;
    p3.hdr.vtx_prog = 0x9B9B9B9Bull;
    p3.hdr.next = NULL;
    prim_set_mtx(&p3.hdr, 1);
    prim_set_blend_mode(&p3.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    prim_set_flag_bits(&p3.hdr, 0x40000);
    battle_side_is_cpu(w->side);
    battle_mask_pop(&w->mask, &w->side, &w->mon);
    w->slot = battle_mon_model_slot(w->side, w->mon);
    w->tex = (GameTexBuf*)model_capture_simple(w->slot, 0);
    model_capture_end();
    fx_quad_texture(&q.q, w->tex, 4, 0, w->blend, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    p3.v[0].color.r = w->col[0];
    p3.v[0].color.g = w->col[1];
    p3.v[0].color.b = w->col[2];
    p3.v[0].color.a = 0x20;
    p3.v[1].color.r = w->col[0];
    p3.v[1].color.g = w->col[1];
    p3.v[1].color.b = w->col[2];
    p3.v[1].color.a = 0x20;
    p3.v[2].color.r = w->col[0];
    p3.v[2].color.g = w->col[1];
    p3.v[2].color.b = w->col[2];
    p3.v[2].color.a = 0x20;
    p3.v[3].color.r = w->col[0];
    p3.v[3].color.g = w->col[1];
    p3.v[3].color.b = w->col[2];
    p3.v[3].color.a = 0x20;
    math_world_to_view(&s->pos, host->view, &vp.pos, &depth);
    c = vp.pos;
    su = 633.0f / -c.z;
    wx = w->wob_x * su;
    wy = w->wob_y * su;
    hx = w->half_w * su;
    hy = w->half_h * su;
    ex = c.x * su;
    ey = c.y * su;
    e.x = ex;
    e.y = ey;
    e.z = -633.0f;
    pts[0] = e;
    pts[1] = e;
    pts[2] = e;
    pts[3] = e;
    pts[0].x -= hx;
    pts[0].y += hy;
    pts[1].x += hx;
    pts[1].y += hy;
    pts[2].x += hx;
    pts[2].y -= hy;
    pts[3].x -= hx;
    pts[3].y -= hy;
    for (i = 0; i < w->count; i++) {
        q.q.v[0].color.r = w->col[0];
        q.q.v[0].color.g = w->col[1];
        q.q.v[0].color.b = w->col[2];
        q.q.v[0].color.a = s->alpha[i];
        q.q.v[1].color.r = w->col[0];
        q.q.v[1].color.g = w->col[1];
        q.q.v[1].color.b = w->col[2];
        q.q.v[1].color.a = s->alpha[i];
        q.q.v[2].color.r = w->col[0];
        q.q.v[2].color.g = w->col[1];
        q.q.v[2].color.b = w->col[2];
        q.q.v[2].color.a = s->alpha[i];
        q.q.v[3].color.r = w->col[0];
        q.q.v[3].color.g = w->col[1];
        q.q.v[3].color.b = w->col[2];
        q.q.v[3].color.a = s->alpha[i];
        p = w->prog[i];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        off.x = ((f32)p * (w->grow_x * su)) / 16384.0f;
        off.y = ((f32)p * (w->grow_y * su)) / 16384.0f;
        off.z = 0.0f;
        cv[0].x = -off.x;
        cv[0].y = off.y;
        cv[0].z = 0.0f;
        cv[1].x = off.x;
        cv[1].y = off.y;
        cv[1].z = 0.0f;
        cv[2].x = off.x;
        cv[2].y = -off.y;
        cv[2].z = 0.0f;
        cv[3].x = -off.x;
        cv[3].y = -off.y;
        cv[3].z = 0.0f;
        p = w->prog[i];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        t = -(w->grow_x * (f32)p / 16384.0f);
        off.x = (t * ex) / 320.0f;
        t = -(w->grow_y * (f32)p / 16384.0f);
        off.y = (t * ey) / 240.0f;
        off.z = 0.0f;
        PSVECAdd(&off, &cv[0], &cv[0]);
        PSVECAdd(&off, &cv[1], &cv[1]);
        PSVECAdd(&off, &cv[2], &cv[2]);
        PSVECAdd(&off, &cv[3], &cv[3]);
        wob.x = wx * math_sin(a + i * 0x3583);
        wob.y = wy * math_sin(a + i * 0x5583);
        wob.z = 0.0f;
        PSVECAdd(&wob, &cv[0], &cv[0]);
        PSVECAdd(&wob, &cv[1], &cv[1]);
        PSVECAdd(&wob, &cv[2], &cv[2]);
        PSVECAdd(&wob, &cv[3], &cv[3]);
        fx_quad_screen_uv(&q.q, pts, 1.0f);
        if (q.q.v[0].pos.x < -320.0f) { q.q.v[0].pos.x = -320.0f; }
        if (q.q.v[1].pos.x < -320.0f) { q.q.v[1].pos.x = -320.0f; }
        if (q.q.v[2].pos.x < -320.0f) { q.q.v[2].pos.x = -320.0f; }
        if (q.q.v[3].pos.x < -320.0f) { q.q.v[3].pos.x = -320.0f; }
        if (320.0f < q.q.v[0].pos.x) { q.q.v[0].pos.x = 320.0f; }
        if (320.0f < q.q.v[1].pos.x) { q.q.v[1].pos.x = 320.0f; }
        if (320.0f < q.q.v[2].pos.x) { q.q.v[2].pos.x = 320.0f; }
        if (320.0f < q.q.v[3].pos.x) { q.q.v[3].pos.x = 320.0f; }
        if (q.q.v[0].pos.y < -240.0f) { q.q.v[0].pos.y = -240.0f; }
        if (q.q.v[1].pos.y < -240.0f) { q.q.v[1].pos.y = -240.0f; }
        if (q.q.v[2].pos.y < -240.0f) { q.q.v[2].pos.y = -240.0f; }
        if (q.q.v[3].pos.y < -240.0f) { q.q.v[3].pos.y = -240.0f; }
        if (240.0f < q.q.v[0].pos.y) { q.q.v[0].pos.y = 240.0f; }
        if (240.0f < q.q.v[1].pos.y) { q.q.v[1].pos.y = 240.0f; }
        if (240.0f < q.q.v[2].pos.y) { q.q.v[2].pos.y = 240.0f; }
        if (240.0f < q.q.v[3].pos.y) { q.q.v[3].pos.y = 240.0f; }
        q.q.v[0].pos.x += cv[0].x;
        q.q.v[0].pos.y += cv[0].y;
        q.q.v[1].pos.x += cv[1].x;
        q.q.v[1].pos.y += cv[1].y;
        q.q.v[2].pos.x += cv[2].x;
        q.q.v[2].pos.y += cv[2].y;
        q.q.v[3].pos.x += cv[3].x;
        q.q.v[3].pos.y += cv[3].y;
        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (depth + w->bias[i])));
    }
}
