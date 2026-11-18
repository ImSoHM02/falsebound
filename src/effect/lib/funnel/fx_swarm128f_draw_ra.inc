/*
 * fx_swarm128f_draw of the Ra effects (z164, z182; orbs at +0xBBC, scratch with a second origin): every spark uses
 * the same atlas cell (u 0.75..1, v 0..0.5), the colour is 80 80 80 and the spin 0x100 per tick.
 */
static void fx_swarm128f_draw_ra(FxWaveHost230* host, FxSwarm128fWork_ra* w, FxSwarm128fScratch_ra* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec center;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 glow_size;
    s32 i;
    s32 spin_ang;
    s32 spin_step;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin_step = w->frame * 0x100;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
            spin_ang = (i * 0x1850 + (i % 3) * 0x850) + spin_step;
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
            center = dead.pos;
            glow_size = s->size[i];
            dx = glow_size * math_sin(spin_ang - 0x2000);
            dy = glow_size * math_sin(spin_ang + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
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
