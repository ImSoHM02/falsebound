/*
 * Draws Kuriboh's spark pairs (z034, fn_12_2D98): fx_pairs128_draw for the 80 pairs of FxKuriWork, moved to view
 * space with the current target's matrix (w->mtx[w->cur]).
 */
static void fx_kuri_pairs_draw(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    FxQuadT quad;
    Vec out[4];
    FxPrim1 dead;
    GfxOT* ot;
    f32 depth[2];
    Vec ends[2];
    f32 v1;
    f32 u1;
    f32 v0;
    f32 u0;
    s32 i;
    s32 mtx_slot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    mtx_slot = w->cur;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    v1 = (f32)(w->cy2 + w->ch2) / w->th2;
    u0 = (f32)w->cx2 / w->tw2;
    u1 = (f32)(w->cx2 + w->cw2) / w->tw2;
    v0 = (f32)w->cy2 / w->th2;
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex[4], 0);
    quad.q.v[0].uv.u = u0;
    quad.q.v[0].uv.v = v0;
    quad.q.v[1].uv.u = u1;
    quad.q.v[1].uv.v = v0;
    quad.q.v[2].uv.u = u1;
    quad.q.v[2].uv.v = v1;
    quad.q.v[3].uv.u = u0;
    quad.q.v[3].uv.v = v1;
    prim_set_blend_mode(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (i = 0; i < 80; i++) {
        if (w->prog2[i] > 0 && w->prog2[i] < 0x4000) {
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = ca;
            math_world_to_view(&s->pair[i][0], w->mtx[mtx_slot], &dead.pos, &depth[0]);
            ends[0] = dead.pos;
            math_world_to_view(&s->pair[i][1], w->mtx[mtx_slot], &dead.pos, &depth[1]);
            ends[1] = dead.pos;
            fx_strip_quad(out, ends[0], ends[1], depth, s->pair_size[i], 0.7f * s->pair_size[i]);
            quad.q.v[0].pos = out[0];
            quad.q.v[1].pos = out[1];
            quad.q.v[2].pos = out[2];
            quad.q.v[3].pos = out[3];
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
