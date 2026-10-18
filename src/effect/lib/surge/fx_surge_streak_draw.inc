/*
 * Draws the streak of the surge effects (placed by fx_streak1_place): a glow square of width k98 at the start point,
 * turned by spinA0 per frame, and a strip from the start to the end point of width k90 (both times k9C on odd frames),
 * in the colour colA4, texture 0.
 */
static void fx_surge_streak_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead;
    Vec p[2];
    f32 z[2];
    f32 wd;
    f32 sn;
    f32 sz;
    f32 cs;
    s32 a;

    ot = fn_800A1998();
    sz = w->k90;
    wd = w->k98;
    a = w->spinA0 * w->frame;
    if (w->frame % 2 != 0) {
        sz = w->k90 * w->k9C;
        wd = w->k98 * w->k9C;
    }
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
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
    prim_set_flag_bits(&q.hdr, 0x40000);
    math_world_to_view(&s->sp, host->view, &dead.pos, &z[0]);
    p[0] = dead.pos;
    math_world_to_view(&s->sv, host->view, &dead.pos, &z[1]);
    p[1] = dead.pos;
    q.color.r = w->colA4[0];
    q.color.g = w->colA4[1];
    q.color.b = w->colA4[2];
    q.color.a = w->colA4[3];
    sn = wd * fn_800A99F4(a - 0x2000);
    cs = wd * fn_800A99F4(a + 0x2000);
    q.v[0].pos = p[0];
    q.v[1].pos = p[0];
    q.v[2].pos = p[0];
    q.v[3].pos = p[0];
    q.v[0].pos.x += sn;
    q.v[0].pos.y += cs;
    q.v[1].pos.x -= cs;
    q.v[1].pos.y += sn;
    q.v[2].pos.x -= sn;
    q.v[2].pos.y -= cs;
    q.v[3].pos.x += cs;
    q.v[3].pos.y -= sn;
    gfx_submit(&q.hdr, ot, (u32)(4.0f * (z[0] - wd)));
    fx_strip_quad(out, p[0], p[1], z, sz, sz);
    q.v[0].pos = out[0];
    q.v[1].pos = p[1];
    q.v[2].pos = out[1];
    q.v[3].pos = p[0];
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    gfx_submit(&q.hdr, ot, (u32)(4.0f * z[0]));
}
