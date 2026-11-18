/*
 * Draws z094's spark pairs: fx_kuri_pairs_draw for the 128 pairs of FxVkWork, moved to view
 * space with the current target's matrix (w->mtx[w->cur]).
 */
static void fx_vk_pairs_draw(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* s)
{
    s32 slot;
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead;
    GfxOT* ot;
    f32 seg_depth[2];
    Vec seg_view[2];
    f32 v_bot;
    f32 u_right;
    f32 v_top;
    f32 u_left;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    slot = w->cur;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    v_bot = (f32)(w->cy2 + w->ch2) / w->th2;
    u_left = (f32)w->cx2 / w->tw2;
    u_right = (f32)(w->cx2 + w->cw2) / w->tw2;
    v_top = (f32)w->cy2 / w->th2;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[4], 0);
    q.q.v[0].uv.u = u_left;
    q.q.v[0].uv.v = v_top;
    q.q.v[1].uv.u = u_right;
    q.q.v[1].uv.v = v_top;
    q.q.v[2].uv.u = u_right;
    q.q.v[2].uv.v = v_bot;
    q.q.v[3].uv.u = u_left;
    q.q.v[3].uv.v = v_bot;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog2[i] > 0 && w->prog2[i] < 0x4000) {
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = s->pair_alpha[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = ca;
            cr = w->col2[0];
            cg = w->col2[1];
            cb = w->col2[2];
            ca = 0;
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = ca;
            math_world_to_view(&s->pair[i][0], w->mtx[slot], &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            math_world_to_view(&s->pair[i][1], w->mtx[slot], &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, s->pair_size[i], 0.7f * s->pair_size[i]);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}
