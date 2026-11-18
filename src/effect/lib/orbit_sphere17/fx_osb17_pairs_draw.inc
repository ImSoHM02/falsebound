/*
 * Draws z269's 96 spark pairs of fx_pairs160_place_r1 (fn_43_3820; fx_pairs160_draw with 96 sparks): spark i is drawn
 * while its progress is inside (0, 0x4000), its first point as a rotated textured square of its glow size (texture
 * +0x8, colour 1, blend mode 0), and on sparks whose index is not a multiple of 3 the second point as a square 1.5
 * times as big (texture +0x14, colour 2, blend mode 1). The angle is 0x48F0 per spark plus 0x850 per spark modulo 3.
 * As in fx_pairs160_draw the original adds an angle base that nothing sets; this C uses 0.
 */
static void fx_osb17_pairs_draw(FxOrbView* view3d, FxOsb17Work* w, FxOsb17Scratch* s)
{
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec pt_view;
    Vec pt_view2;
    f32 depth;
    s32 m;
    u8* alpha_p;
    s32 spin_angle;
    GfxOT* ot;
    s32 i;
    f32 pt_size;
    f32 off_a;
    f32 off_b;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[5], 0);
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
    for (i = 0; i < 96; i++) {
        if (w->prog96[i] > 0 && w->prog96[i] < 0x4000) {
            s32 base; /* never set (see above) */
#ifdef TARGET_PC
            base = 0;
#endif
            cr = w->c1[0];
            cg = w->c1[1];
            cb = w->c1[2];
            alpha_p = &s->alpha[i];
            ca = *alpha_p;
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            m = i % 3;
            spin_angle = m * 0x850 + i * 0x48F0 + base;
            math_world_to_view(&s->pts1[i], view3d->view, &dead.pos, &depth);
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
            if (m != 0) {
                cr = w->c2[0];
                cg = w->c2[1];
                cb = w->c2[2];
                ca = *alpha_p;
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->pts2[i], view3d->view, &dead.pos, &depth);
                pt_view2 = dead.pos;
                pt_size = 1.5f * s->size[i];
                off_a = pt_size * math_sin(spin_angle - 0x2000);
                off_b = pt_size * math_sin(spin_angle + 0x2000);
                q2.v[0].pos = pt_view2;
                q2.v[1].pos = pt_view2;
                q2.v[2].pos = pt_view2;
                q2.v[3].pos = pt_view2;
                q2.v[0].pos.x += off_a;
                q2.v[0].pos.y += off_b;
                q2.v[1].pos.x -= off_b;
                q2.v[1].pos.y += off_a;
                q2.v[2].pos.x -= off_a;
                q2.v[2].pos.y -= off_b;
                q2.v[3].pos.x += off_b;
                q2.v[3].pos.y -= off_a;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
