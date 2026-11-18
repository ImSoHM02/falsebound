/*
 * Draws z151's 128 sparks (fn_33_1CD8; fx_sparks128_draw_r1 at this work area's offsets): spark i while its progress
 * is inside (0, 0x4000), a glow square (texture 1, blend mode 1) in colour 1 turned by 0x1850 per spark plus 0x850 per
 * spark modulo 3 plus spin * frame, sorted by its depth minus its size.
 */
static void fx_surge16_sparks_draw(FxWaveHost230* host, FxSurge16Work* w, FxSurge16Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec pt_view;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin_angle;
    f32 off_a;
    f32 off_b;
    f32 pt_size;

    ot = gfx_get_ot();
    base = w->spin * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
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
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col1[0];
            cg = w->col1[1];
            cb = w->col1[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &depth);
            pt_size = s->size[i];
            pt_view = dead.pos;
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
        }
    }
}
