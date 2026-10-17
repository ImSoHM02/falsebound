/*
 * Draws the 100 sparks of b125's second part (fn_127_613C; fx_swarm40_draw_r1 with 100 sparks): tex[2] squares in
 * the colour scol with the spark's alpha, and on odd sparks a second square at the second point, 1.5 times larger, in
 * a fixed orange (0xFF, 0x40, 0x20) with tex[1] (blend 1) while the stage is below 500, else tex[2] (blend 2).
 */
static void fx_ch125_sparks_draw(FxWaveCtl* host, FxCh125Work* w, FxCh125Scratch* s)
{
    FxQuad1C q1;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec c1;
    Vec c2;
    f32 depth;
    f32 dy;
    f32 sz;
    f32 dx;
    s32 i;
    s32 a;
    s32 tk;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    tk = w->draw_spin * w->frame;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q1.hdr.flags = 0x806;
    q1.hdr.count_m1 = 3;
    q1.hdr.tag = 0x70;
    q1.hdr.tex_layers = 0;
    q1.hdr.vtx_prog = 0x9D9D9D9DBull;
    q1.hdr.next = NULL;
    prim_set_mtx(&q1.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q1.hdr, w->tex[2], 0);
    q1.v[0].uv.u = 0.0f;
    q1.v[0].uv.v = 0.0f;
    q1.v[1].uv.u = 1.0f;
    q1.v[1].uv.v = 0.0f;
    q1.v[2].uv.u = 1.0f;
    q1.v[2].uv.v = 1.0f;
    q1.v[3].uv.u = 0.0f;
    q1.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q1.hdr, 1);
    if (w->stage < 0x1F4) {
        prim_set_tex_keep_mode(&q2.hdr, w->tex[1], 0);
        q2.v[0].uv.u = 0.0f;
        q2.v[0].uv.v = 0.0f;
        q2.v[1].uv.u = 1.0f;
        q2.v[1].uv.v = 0.0f;
        q2.v[2].uv.u = 1.0f;
        q2.v[2].uv.v = 1.0f;
        q2.v[3].uv.u = 0.0f;
        q2.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&q2.hdr, 1);
    } else {
        prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
        q2.v[0].uv.u = 0.0f;
        q2.v[0].uv.v = 0.0f;
        q2.v[1].uv.u = 1.0f;
        q2.v[1].uv.v = 0.0f;
        q2.v[2].uv.u = 1.0f;
        q2.v[2].uv.v = 1.0f;
        q2.v[3].uv.u = 0.0f;
        q2.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&q2.hdr, 2);
    }
    prim_set_flag_bits(&q1.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 100; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + tk;
            cr = w->scol[0];
            cg = w->scol[1];
            cb = w->scol[2];
            ca = s->salpha[i];
            q1.color.r = cr;
            q1.color.g = cg;
            q1.color.b = cb;
            q1.color.a = ca;
            math_world_to_view(&s->spos[i], host->view, &dead.pos, &depth);
            c1 = dead.pos;
            sz = s->sscale[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q1.v[0].pos = c1;
            q1.v[1].pos = c1;
            q1.v[2].pos = c1;
            q1.v[3].pos = c1;
            q1.v[0].pos.x += dx;
            q1.v[0].pos.y += dy;
            q1.v[1].pos.x -= dy;
            q1.v[1].pos.y += dx;
            q1.v[2].pos.x -= dx;
            q1.v[2].pos.y -= dy;
            q1.v[3].pos.x += dy;
            q1.v[3].pos.y -= dx;
            gfx_submit(&q1.hdr, ot, (u32)(4.0f * (depth - s->sscale[i])));
            if (i % 2 != 0) {
                cr = 0xFF;
                cg = 0x40;
                cb = 0x20;
                ca = s->salpha[i];
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->spos2[i], host->view, &dead.pos, &depth);
                c2 = dead.pos;
                sz = 1.5f * s->sscale[i];
                dx = sz * fn_800A99F4(a - 0x2000);
                dy = sz * fn_800A99F4(a + 0x2000);
                q2.v[0].pos = c2;
                q2.v[1].pos = c2;
                q2.v[2].pos = c2;
                q2.v[3].pos = c2;
                q2.v[0].pos.x += dx;
                q2.v[0].pos.y += dy;
                q2.v[1].pos.x -= dy;
                q2.v[1].pos.y += dx;
                q2.v[2].pos.x -= dx;
                q2.v[2].pos.y -= dy;
                q2.v[3].pos.x += dy;
                q2.v[3].pos.y -= dx;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->sscale[i])));
            }
        }
    }
}
