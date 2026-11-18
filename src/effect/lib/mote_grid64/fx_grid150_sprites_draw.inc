/*
 * Draws the 64 glow sprites of fx_grid150_motes_place while their progress is inside (0, 0x4000): the point is moved to
 * view space and the quad is a square of the stored glow size turned by an angle that depends on the mote number and
 * the mote's running seed (0x6580 per mote, 0x6983 per number modulo 5). A second quad with the second texture and
 * colour is drawn at the same place when the effect's `second_glow` is set.
 */
static void fx_grid150_sprites_draw(FxWaveHost230* host, FxGB150Work* w, FxGB150Scratch* s)
{
    FxQuad1C q;
    f32 off_a;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    s32 i;
    Vec pt_view;
    f32 depth;
    f32 pt_size;
    f32 off_b;
    s32 spin_angle;
    GfxOT* ot;
    s32 seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 off_a2;
    f32 off_b2;

    ot = gfx_get_ot();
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
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex2, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            seed = i * 0x6580;
            spin_angle = seed + (i % 5) * 0x6983;
            cg = w->col_g;
            cb = w->col_b;
            ca = s->alpha1[i];
            cr = w->col_r;
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &depth);
            pt_view = dead.pos;
            pt_size = s->size[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            if (w->second_glow != 0) {
                cg = w->col2_g;
                cb = w->col2_b;
                ca = s->alpha2[i];
                cr = w->col2_r;
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                pt_view = dead.pos;
                pt_size = s->size[i];
                off_a2 = pt_size * math_sin(spin_angle - 0x2000);
                off_b2 = pt_size * math_sin(spin_angle + 0x2000);
                q2.v[0].pos = pt_view;
                q2.v[1].pos = pt_view;
                q2.v[2].pos = pt_view;
                q2.v[3].pos = pt_view;
                q2.v[0].pos.x += off_a2;
                q2.v[0].pos.y += off_b2;
                q2.v[1].pos.x -= off_b2;
                q2.v[1].pos.y += off_a2;
                q2.v[2].pos.x -= off_a2;
                q2.v[2].pos.y -= off_b2;
                q2.v[3].pos.x += off_b2;
                q2.v[3].pos.y -= off_a2;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
