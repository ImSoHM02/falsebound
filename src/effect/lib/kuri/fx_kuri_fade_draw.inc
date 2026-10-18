/*
 * Draws Kuriboh's screen fade (z034, fn_12_4388): one ring of fx_slf_halo_draw with the fade's own texture (mode 2):
 * two quads between the grown rectangle and the projected source point, texture coordinates from the screen
 * rectangle (fx_quad_screen_uvc), colour the fade colour with the placed alpha, sort key 0.
 */
static void fx_kuri_fade_draw(FxWaveHost230* host, FxFadeWork* w, FxKuriFadeScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    FxPrim1 dead; /* the projected source goes into its vertex */
    Vec c;
    f32 ku;
    f32 kv;
    f32 depth;
    f32 cu;
    f32 cv;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    fx_quad_texture(&q.q, w->tex, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    cr = w->col[0];
    cg = w->col[1];
    cb = w->col[2];
    ca = s->alpha;
    q.q.v[0].color.r = cr;
    q.q.v[0].color.g = cg;
    q.q.v[0].color.b = cb;
    q.q.v[0].color.a = ca;
    q.q.v[1].color.r = cr;
    q.q.v[1].color.g = cg;
    q.q.v[1].color.b = cb;
    q.q.v[1].color.a = ca;
    q.q.v[2].color.r = cr;
    q.q.v[2].color.g = cg;
    q.q.v[2].color.b = cb;
    q.q.v[2].color.a = ca;
    q.q.v[3].color.r = cr;
    q.q.v[3].color.g = cg;
    q.q.v[3].color.b = cb;
    q.q.v[3].color.a = ca;
    pts[0] = s->screen[0];
    pts[1] = s->screen[1];
    pts[2] = s->screen[2];
    pts[3] = s->screen[3];
    math_world_to_view(&s->src, host->view, &dead.pos, &depth);
    c = dead.pos;
    fx_quad_screen_uvc(&q.q, pts, &c, &cu, &cv, 1.0f);
    ku = q.q.v[2].uv.u;
    kv = q.q.v[2].uv.v;
    q.q.v[2].uv.u = cu;
    q.q.v[2].uv.v = cv;
    q.q.v[0].pos = s->grown[0];
    q.q.v[1].pos = s->grown[1];
    q.q.v[2].pos = c;
    q.q.v[3].pos = s->grown[3];
    gfx_submit(&q.q.hdr, ot, 0);
    q.q.v[2].uv.u = ku;
    q.q.v[2].uv.v = kv;
    q.q.v[0].uv.u = cu;
    q.q.v[0].uv.v = cv;
    q.q.v[0].pos = c;
    q.q.v[1].pos = s->grown[1];
    q.q.v[2].pos = s->grown[2];
    q.q.v[3].pos = s->grown[3];
    gfx_submit(&q.q.hdr, ot, 0);
}
