/*
 * Draws z298's fade: while the fade progress is non-zero, one grey (0x80) quad over the whole screen (640 x 480 at
 * z = -633) with alpha famax x fade / 0x4000. The world origin is projected into a one-vertex prim that is never drawn.
 */
static void fx_z298_fade_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    FxQuadCP quad;
    Vec corners[4];
    FxPrim1 dead;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    f32 depth[2];
    f32 half_w;
    f32 half_h;
    s32 alpha;

    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = 0x9B9B9B9B;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_blend_mode(&quad.hdr, 1);
    math_world_to_view(&zero, ctl->view, &dead.pos, depth);
    if (w->fade != 0) {
        half_w = 320.0f;
        half_h = 240.0f;
        alpha = (w->famax * w->fade) / 16384;
        corners[0].x = -half_w;
        corners[0].y = half_h;
        corners[0].z = -633.0f;
        corners[1].x = half_w;
        corners[1].y = half_h;
        corners[1].z = -633.0f;
        corners[2].x = half_w;
        corners[2].y = -half_h;
        corners[2].z = -633.0f;
        corners[3].x = -half_w;
        corners[3].y = -half_h;
        corners[3].z = -633.0f;
        quad.v[0].color.r = 0x80;
        quad.v[0].color.g = 0x80;
        quad.v[0].color.b = 0x80;
        quad.v[0].color.a = alpha;
        quad.v[1].color.r = 0x80;
        quad.v[1].color.g = 0x80;
        quad.v[1].color.b = 0x80;
        quad.v[1].color.a = alpha;
        quad.v[2].color.r = 0x80;
        quad.v[2].color.g = 0x80;
        quad.v[2].color.b = 0x80;
        quad.v[2].color.a = alpha;
        quad.v[3].color.r = 0x80;
        quad.v[3].color.g = 0x80;
        quad.v[3].color.b = 0x80;
        quad.v[3].color.a = alpha;
        quad.v[0].pos = corners[0];
        quad.v[1].pos = corners[1];
        quad.v[2].pos = corners[2];
        quad.v[3].pos = corners[3];
        gfx_submit(&quad.hdr, ot, 0);
    }
}
