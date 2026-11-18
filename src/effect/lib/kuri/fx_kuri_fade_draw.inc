/*
 * Draws Kuriboh's screen fade (z034, fn_12_4388): one ring of fx_slf_halo_draw with the fade's own texture (mode 2):
 * two quads between the grown rectangle and the projected source point, texture coordinates from the screen
 * rectangle (fx_quad_screen_uvc), colour the fade colour with the placed alpha, sort key 0.
 */
static void fx_kuri_fade_draw(FxWaveHost230* host, FxFadeWork* w, FxKuriFadeScratch* s)
{
    FxQuadT quad;
    Vec pts[4];
    FxPrim1 dead; /* the projected source goes into its vertex */
    Vec cen_view;
    f32 corner_u;
    f32 corner_v;
    f32 cen_u;
    f32 cen_v;
    f32 depth;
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
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    fx_quad_texture(&quad.q, w->tex, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    for (i = 0; i < 1; i++) {
        quad.q.v[0].color.r = w->col[0];
        quad.q.v[0].color.g = w->col[1];
        quad.q.v[0].color.b = w->col[2];
        quad.q.v[0].color.a = s->alpha;
        quad.q.v[1].color.r = w->col[0];
        quad.q.v[1].color.g = w->col[1];
        quad.q.v[1].color.b = w->col[2];
        quad.q.v[1].color.a = s->alpha;
        quad.q.v[2].color.r = w->col[0];
        quad.q.v[2].color.g = w->col[1];
        quad.q.v[2].color.b = w->col[2];
        quad.q.v[2].color.a = s->alpha;
        quad.q.v[3].color.r = w->col[0];
        quad.q.v[3].color.g = w->col[1];
        quad.q.v[3].color.b = w->col[2];
        quad.q.v[3].color.a = s->alpha;
        pts[0] = s->screen[0];
        pts[1] = s->screen[1];
        pts[2] = s->screen[2];
        pts[3] = s->screen[3];
        math_world_to_view(&s->src, host->view, &dead.pos, &depth);
        cen_view = dead.pos;
        fx_quad_screen_uvc(&quad.q, pts, &cen_view, &cen_u, &cen_v, 1.0f);
        corner_u = quad.q.v[2].uv.u;
        corner_v = quad.q.v[2].uv.v;
        quad.q.v[2].uv.u = cen_u;
        quad.q.v[2].uv.v = cen_v;
        quad.q.v[0].pos = s->grown[0];
        quad.q.v[1].pos = s->grown[1];
        quad.q.v[2].pos = cen_view;
        quad.q.v[3].pos = s->grown[3];
        gfx_submit(&quad.q.hdr, ot, 0);
        quad.q.v[2].uv.u = corner_u;
        quad.q.v[2].uv.v = corner_v;
        quad.q.v[0].uv.u = cen_u;
        quad.q.v[0].uv.v = cen_v;
        quad.q.v[0].pos = cen_view;
        quad.q.v[1].pos = s->grown[1];
        quad.q.v[2].pos = s->grown[2];
        quad.q.v[3].pos = s->grown[3];
        gfx_submit(&quad.q.hdr, ot, 0);
    }
}
