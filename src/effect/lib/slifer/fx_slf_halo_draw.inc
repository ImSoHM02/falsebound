/*
 * Draws the four screen halo rings (z163, z181): takes the first monster of the target mask, uses its model texture
 * (the screen copy of the model, texture mode 4) and draws each ring as two quads between the grown rectangle and the
 * projected source point. The texture coordinates come from the screen-sized rectangle (fx_quad_screen_uvc), the
 * corner at the source point takes the source's own screen coordinates. Colour: the halo colour with the ring alpha.
 */
static void fx_slf_halo_draw(FxWaveHost230* host, FxSlfHalo* w, FxSlfHaloScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    FxPrim1 dead; /* the projected source goes into its vertex */
    Vec src_view;
    f32 src_u;
    f32 src_v;
    f32 depth;
    f32 corner_u;
    f32 corner_v;
    s32 i;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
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
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    battle_side_is_cpu(w->side);
    battle_mask_pop(&w->mask, &w->side, &w->mon);
    w->model = battle_mon_model_slot(w->side, w->mon);
    w->tex = (GameTexBuf*)model_capture_simple(w->model, 0);
    model_capture_end();
    fx_quad_texture(&q.q, w->tex, 4, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    for (i = 0; i < 4; i++) {
        q.q.v[0].color.r = w->color.r;
        q.q.v[0].color.g = w->color.g;
        q.q.v[0].color.b = w->color.b;
        q.q.v[0].color.a = s->alpha[i];
        q.q.v[1].color.r = w->color.r;
        q.q.v[1].color.g = w->color.g;
        q.q.v[1].color.b = w->color.b;
        q.q.v[1].color.a = s->alpha[i];
        q.q.v[2].color.r = w->color.r;
        q.q.v[2].color.g = w->color.g;
        q.q.v[2].color.b = w->color.b;
        q.q.v[2].color.a = s->alpha[i];
        q.q.v[3].color.r = w->color.r;
        q.q.v[3].color.g = w->color.g;
        q.q.v[3].color.b = w->color.b;
        q.q.v[3].color.a = s->alpha[i];
        pts[0] = s->screen[i][0];
        pts[1] = s->screen[i][1];
        pts[2] = s->screen[i][2];
        pts[3] = s->screen[i][3];
        math_world_to_view(&s->src, host->view, &dead.pos, &depth);
        src_view = dead.pos;
        fx_quad_screen_uvc(&q.q, pts, &src_view, &src_u, &src_v, 1.0f);
        corner_u = q.q.v[2].uv.u;
        corner_v = q.q.v[2].uv.v;
        q.q.v[2].uv.u = src_u;
        q.q.v[2].uv.v = src_v;
        q.q.v[0].pos = s->grown[i][0];
        q.q.v[1].pos = s->grown[i][1];
        q.q.v[2].pos = src_view;
        q.q.v[3].pos = s->grown[i][3];
        gfx_submit(&q.q.hdr, ot, -1);
        q.q.v[2].uv.u = corner_u;
        q.q.v[2].uv.v = corner_v;
        q.q.v[0].uv.u = src_u;
        q.q.v[0].uv.v = src_v;
        q.q.v[0].pos = src_view;
        q.q.v[1].pos = s->grown[i][1];
        q.q.v[2].pos = s->grown[i][2];
        q.q.v[3].pos = s->grown[i][3];
        gfx_submit(&q.q.hdr, ot, -1);
    }
}
