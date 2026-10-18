/*
 * Draws z298's fade: while the fade progress is non-zero, one grey (0x80) quad over the whole screen (640 x 480 at
 * z = -633) with alpha famax x fade / 0x4000. The world origin is projected into a one-vertex prim that is never drawn.
 */
static void fx_z298_fade_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadCP q;
    Vec c[4];
    FxPrim1 p2;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    f32 depth[2];
    GfxOT* ot;
    f32 hw;
    f32 hh;
    s32 a;

    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9B;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_blend_mode(&q.hdr, 1);
    math_world_to_view(&zero, ctl->view, &p2.pos, depth);
    if (w->fade != 0) {
        hw = 320.0f;
        hh = 240.0f;
        a = (w->famax * w->fade) / 16384;
        c[0].x = -hw;
        c[0].y = hh;
        c[0].z = -633.0f;
        c[1].x = hw;
        c[1].y = hh;
        c[1].z = -633.0f;
        c[2].x = hw;
        c[2].y = -hh;
        c[2].z = -633.0f;
        c[3].x = -hw;
        c[3].y = -hh;
        c[3].z = -633.0f;
        q.v[0].color.r = 0x80;
        q.v[0].color.g = 0x80;
        q.v[0].color.b = 0x80;
        q.v[0].color.a = a;
        q.v[1].color.r = 0x80;
        q.v[1].color.g = 0x80;
        q.v[1].color.b = 0x80;
        q.v[1].color.a = a;
        q.v[2].color.r = 0x80;
        q.v[2].color.g = 0x80;
        q.v[2].color.b = 0x80;
        q.v[2].color.a = a;
        q.v[3].color.r = 0x80;
        q.v[3].color.g = 0x80;
        q.v[3].color.b = 0x80;
        q.v[3].color.a = a;
        q.v[0].pos = c[0];
        q.v[1].pos = c[1];
        q.v[2].pos = c[2];
        q.v[3].pos = c[3];
        gfx_submit(&q.hdr, ot, 0);
    }
}
