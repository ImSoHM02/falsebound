/*
 * fx_swarm128f_draw of the Ra effects (z164, z182; orbs at +0xBBC, scratch with a second origin): every spark uses
 * the same atlas cell (u 0.75..1, v 0..0.5), the colour is 80 80 80 and the spin 0x100 per tick.
 */
static void fx_swarm128f_draw_ra(FxWaveHost230* host, FxSwarm128fWork_ra* w, FxSwarm128fScratch_ra* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec c1;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    s32 i;
    s32 a;
    s32 tk;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    tk = w->frame * 0x100;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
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
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + tk;
            q.v[0].uv.u = 0.75f;
            q.v[0].uv.v = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = 0.0f;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = 0.5f;
            q.v[3].uv.u = 0.75f;
            q.v[3].uv.v = 0.5f;
            cr = 0x80;
            cg = 0x80;
            cb = 0x80;
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &depth);
            c1 = dead.pos;
            sz = s->size[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = c1;
            q.v[1].pos = c1;
            q.v[2].pos = c1;
            q.v[3].pos = c1;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
        }
    }
}
