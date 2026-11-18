/*
 * z151's copy of fx_surge_bursts_draw (fn_33_2A1C) for its 16 bursts. The second square of a ring sprite is drawn on
 * odd sprites (b123's on sprites whose number is not a multiple of 3).
 */
static void fx_surge16_bursts_draw(FxWaveHost230* host, FxSurge16Work* w, FxSurge16Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q3;
    FxQuadT qs;
    Vec out[4];
    FxPrim1 dead;
    Vec seg_view[2];
    Vec pt_view;
    Vec glow_view;
    f32 seg_depth[2];
    s32 i;
    s32 j;
    s32 spin_angle;
    s32 base;
    u8 glow_a;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    base = w->rspin * w->frame;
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
    q3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q3.hdr.count_m1 = 3;
    q3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    qs.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    qs.q.hdr.count_m1 = 3;
    qs.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    qs.q.hdr.tex_layers = 0;
    qs.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    qs.q.hdr.next = NULL;
    prim_set_mtx(&qs.q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&qs.q.hdr, w->tex[2], 0);
    qs.q.v[0].uv.u = 0.1328125f;
    qs.q.v[0].uv.v = 0.015625f;
    qs.q.v[1].uv.u = 0.2421875f;
    qs.q.v[1].uv.v = 0.015625f;
    qs.q.v[2].uv.u = 0.2421875f;
    qs.q.v[2].uv.v = 0.234375f;
    qs.q.v[3].uv.u = 0.1328125f;
    qs.q.v[3].uv.v = 0.234375f;
    prim_set_blend_mode(&qs.q.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[1], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&qs.q.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (w->rprog[i][j] > 0 && w->rprog[i][j] < 0x4000) {
                spin_angle = (j * 0x1850 + (j % 3) * 0x850) + base;
                cr = w->rcol[0];
                cg = w->rcol[1];
                cb = w->rcol[2];
                ca = s->ralpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->rpts[i][j], host->view, &dead.pos, &seg_depth[0]);
                pt_view = dead.pos;
                pt_size = s->rsize[i][j];
                off_a = pt_size * math_sin(spin_angle - 0x2000);
                off_b = pt_size * math_sin(spin_angle + 0x2000);
                q.v[0].pos = pt_view;
                q.v[1].pos = pt_view;
                q.v[2].pos = pt_view;
                q.v[3].pos = pt_view;
                q.v[0].pos.x += off_a;
                q.v[0].pos.y += off_b;
                q.v[1].pos.x -= off_b;
                q.v[1].pos.y += off_a;
                q.v[2].pos.x -= off_a;
                q.v[2].pos.y -= off_b;
                q.v[3].pos.x += off_b;
                q.v[3].pos.y -= off_a;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (seg_depth[0] - s->rsize[i][j])));
                if (s->ralpha2[i][j] != 0 && j % 2 != 0) {
                    glow_a = s->ralpha2[i][j];
                    cr = FX_DIV(w->rcol2[0] * glow_a, w->ramax2);
                    cg = FX_DIV(w->rcol2[1] * glow_a, w->ramax2);
                    cb = FX_DIV(w->rcol2[2] * glow_a, w->ramax2);
                    q3.color.r = cr;
                    q3.color.g = cg;
                    q3.color.b = cb;
                    q3.color.a = glow_a;
                    glow_view = dead.pos;
                    pt_size = s->rsize[i][j];
                    off_a = pt_size * math_sin(spin_angle - 0x2000);
                    off_b = pt_size * math_sin(spin_angle + 0x2000);
                    q3.v[0].pos = glow_view;
                    q3.v[1].pos = glow_view;
                    q3.v[2].pos = glow_view;
                    q3.v[3].pos = glow_view;
                    q3.v[0].pos.x += off_a;
                    q3.v[0].pos.y += off_b;
                    q3.v[1].pos.x -= off_b;
                    q3.v[1].pos.y += off_a;
                    q3.v[2].pos.x -= off_a;
                    q3.v[2].pos.y -= off_b;
                    q3.v[3].pos.x += off_b;
                    q3.v[3].pos.y -= off_a;
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * (seg_depth[0] - s->rsize[i][j])));
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (w->gprog[i][j] > 0 && w->gprog[i][j] < 0x4000) {
                cr = w->gcol[0];
                cg = w->gcol[1];
                cb = w->gcol[2];
                ca = s->galpha[i][j];
                qs.q.v[0].color.r = cr;
                qs.q.v[0].color.g = cg;
                qs.q.v[0].color.b = cb;
                qs.q.v[0].color.a = ca;
                qs.q.v[1].color.r = cr;
                qs.q.v[1].color.g = cg;
                qs.q.v[1].color.b = cb;
                qs.q.v[1].color.a = ca;
                qs.q.v[2].color.r = cr;
                qs.q.v[2].color.g = cg;
                qs.q.v[2].color.b = cb;
                qs.q.v[2].color.a = 0;
                qs.q.v[3].color.r = cr;
                qs.q.v[3].color.g = cg;
                qs.q.v[3].color.b = cb;
                qs.q.v[3].color.a = 0;
                math_world_to_view(&s->gpts[i][j][0], host->view, &dead.pos, &seg_depth[0]);
                seg_view[0] = dead.pos;
                math_world_to_view(&s->gpts[i][j][1], host->view, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, s->gsize[i][j], 0.7f * s->gsize[i][j]);
                qs.q.v[0].pos = out[0];
                qs.q.v[1].pos = out[1];
                qs.q.v[2].pos = out[2];
                qs.q.v[3].pos = out[3];
                gfx_submit(&qs.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}
