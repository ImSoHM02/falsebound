/*
 * Draws the live particles of the swarm (fx_part_place): each is a textured square round its position (moved
 * to view space), turned by an angle that grows with the tick, the particle number and its place in a
 * group of three, with the swarm colour scaled by the particle's alpha. Particles that are not live are skipped.
 */
static void fx_part_draw(FxWaveHost230* host, FxPartWork* w, FxPartScratch* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot vpx;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    s32 i;
    s32 a;
    s32 spin;
    s32 al;

    ot = fn_800A1998();
    spin = w->spin * w->tick;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    fn_8009F914(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    for (i = 0; i < 256; i++) {
        if (s->live[i] != 0) {
            al = w->alpha[i];
            q.color.a = al;
            q.color.b = FX_DIV(w->col[2] * al, w->amax);
            q.color.g = FX_DIV(w->col[1] * al, w->amax);
            q.color.r = FX_DIV(w->col[0] * al, w->amax);
            a = (i % 3) * 0x850 + spin + i * 0x1850;
            fn_800A2768(&s->pos[i], host->view, &vpx.pos, &depth);
            sz = s->size[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vpx.pos;
            q.v[1].pos = vpx.pos;
            q.v[2].pos = vpx.pos;
            q.v[3].pos = vpx.pos;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
