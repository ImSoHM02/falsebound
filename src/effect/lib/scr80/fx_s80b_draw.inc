/*
 * Draws b027's rising column (fx_pb31_draw_bc without ring B, 16 x 10 sprites): every running ring C sprite is a square
 * with a cell of the scrolling atlas (blend blend_c), every glint a turned square (blend 1; angle i * 0x6580 +
 * (i % 5) * 0x6983 per ring), both sorted by depth minus their size.
 */
static void fx_s80b_draw(FxWaveCtl* ctl, FxS80BWork* w, FxS80BScratch* sc)
{
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C q;
    FxQuad1C q3;
    FxPrim1 p2;
    Vec vc;
    Vec vd;
    f32 depth;
    s32 i;
    s32 k;
    s32 blend;
    s32 a;
    s16 cw;
    s16 tw;
    s16 th;
    s16 v0;
    s16 ch;
    s16 rem;
    s16 cell;
    GfxOT* ot;
    f32 sz;
    f32 su;
    f32 sv;
    f32 fu0;
    f32 fu1;
    f32 fv0;
    f32 fv1;

    cw = w->atlas_c[4];
    tw = w->atlas_c[0];
    th = w->atlas_c[1];
    v0 = w->atlas_c[3];
    ch = w->atlas_c[5];
    rem = FX_MOD(cw * w->frame, w->atlas_c[0]);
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
    q3.hdr.flags = 0x806;
    q3.hdr.tag = 0x70;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    blend = w->blend_c;
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.hdr, blend);
    }
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        for (k = 0; k < 10; k++) {
            if (w->prog_c[i][k] > 0 && w->prog_c[i][k] < 0x4000) {
                cell = w->atlas_c[2] + FX_MOD(rem + i * cw, tw);
                fu0 = (f32)cell / (f32)tw;
                fv0 = (f32)v0 / (f32)th;
                fu1 = (f32)(cell + cw) / (f32)tw;
                fv1 = (f32)(v0 + ch) / (f32)th;
                q.v[0].uv.u = fu0;
                q.v[0].uv.v = fv0;
                q.v[1].uv.v = fv0;
                q.v[3].uv.u = fu0;
                q.v[1].uv.u = fu1;
                q.v[2].uv.u = fu1;
                q.v[2].uv.v = fv1;
                q.v[3].uv.v = fv1;
                cg = w->col_c[1];
                cb = w->col_c[2];
                ca = sc->alpha_c[i][k];
                q.color.r = w->col_c[0];
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&sc->pos_c[i][k], ctl->view, &p2.pos, &depth);
                vc = p2.pos;
                sz = sc->size_c[i][k];
                su = sz * fn_800A99F4(-0x2000);
                sv = sz * fn_800A99F4(0x2000);
                q.v[0].pos = vc;
                q.v[1].pos = vc;
                q.v[2].pos = vc;
                q.v[3].pos = vc;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sc->size_c[i][k])));
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (k = 0; k < 10; k++) {
            if (w->prog_c[i][k] > 0 && w->prog_c[i][k] < 0x4000) {
                a = i * 0x6580 + (i % 5) * 0x6983;
                cg = w->col_d[1];
                cb = w->col_d[2];
                ca = sc->alpha_d[i][k];
                q3.color.r = w->col_d[0];
                q3.color.g = cg;
                q3.color.b = cb;
                q3.color.a = ca;
                math_world_to_view(&sc->pos_d[i][k], ctl->view, &p2.pos, &depth);
                vd = p2.pos;
                sz = sc->size_d[i][k];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q3.v[0].pos = vd;
                q3.v[1].pos = vd;
                q3.v[2].pos = vd;
                q3.v[3].pos = vd;
                q3.v[0].pos.x = q3.v[0].pos.x + su;
                q3.v[0].pos.y = q3.v[0].pos.y + sv;
                q3.v[1].pos.x = q3.v[1].pos.x - sv;
                q3.v[1].pos.y = q3.v[1].pos.y + su;
                q3.v[2].pos.x = q3.v[2].pos.x - su;
                q3.v[2].pos.y = q3.v[2].pos.y - sv;
                q3.v[3].pos.x = q3.v[3].pos.x + sv;
                q3.v[3].pos.y = q3.v[3].pos.y - su;
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * (depth - sc->size_d[i][k])));
            }
        }
    }
}
