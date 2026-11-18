/*
 * Draws the 160 spark pairs of fx_pairs160_place: spark i is drawn while its progress is inside (0, 0x4000), its
 * first point as a rotated textured square of its glow size (texture +0x8, colour 1, blend mode from +0x6C), and
 * on odd sparks the second point as a square 1.5 times as big (texture +0x10, colour 2, blend mode 1). The angle is
 * 0x48F0 per spark plus 0x850 per spark modulo 3. The original adds an angle base that nothing sets (an
 * uninitialised register); this C uses 0.
 */
typedef struct FxPairs160DrawWork {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* spark_tex;
    /* 0x00C */ u8 padc[0x10 - 0xC];
    /* 0x010 */ GameTexBuf* halo_tex;
    /* 0x014 */ u8 pad14[0x6C - 0x14];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x284 - 0x70];
    /* 0x284 */ s32 prog[160];
    /* 0x504 */ u8 pad504[0x524 - 0x504];
    /* 0x524 */ u8 spark_color[4];
    /* 0x528 */ u8 halo_color[4];
} FxPairs160DrawWork;

static void fx_pairs160_draw(FxOrbView* view3d, FxPairs160DrawWork* w, FxPairs160Scratch* s)
{
    s32 spin;
    GfxOT* ot;
    FxQuad1C quad;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C halo_quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    Vec halo_view;
    f32 depth;
    s32 i;
    f32 sprite_r;
    f32 su;
    f32 sv;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    halo_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    halo_quad.hdr.count_m1 = 3;
    halo_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    halo_quad.hdr.tex_layers = 0;
    halo_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    halo_quad.hdr.next = NULL;
    prim_set_mtx(&halo_quad.hdr, 1);
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&quad.hdr, w->spark_tex, 0);
        quad.v[0].uv.u = 0.0f;
        quad.v[0].uv.v = 0.0f;
        quad.v[1].uv.u = 1.0f;
        quad.v[1].uv.v = 0.0f;
        quad.v[2].uv.u = 1.0f;
        quad.v[2].uv.v = 1.0f;
        quad.v[3].uv.u = 0.0f;
        quad.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&quad.hdr, 0);
    } else {
        prim_set_tex_keep_mode(&quad.hdr, w->spark_tex, 0);
        quad.v[0].uv.u = 0.0f;
        quad.v[0].uv.v = 0.0f;
        quad.v[1].uv.u = 1.0f;
        quad.v[1].uv.v = 0.0f;
        quad.v[2].uv.u = 1.0f;
        quad.v[2].uv.v = 1.0f;
        quad.v[3].uv.u = 0.0f;
        quad.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&quad.hdr, 1);
    }
    prim_set_tex_keep_mode(&halo_quad.hdr, w->halo_tex, 0);
    halo_quad.v[0].uv.u = 0.0f;
    halo_quad.v[0].uv.v = 0.0f;
    halo_quad.v[1].uv.u = 1.0f;
    halo_quad.v[1].uv.v = 0.0f;
    halo_quad.v[2].uv.u = 1.0f;
    halo_quad.v[2].uv.v = 1.0f;
    halo_quad.v[3].uv.u = 0.0f;
    halo_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&halo_quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&halo_quad.hdr, 0x40000);
    for (i = 0; i < 160; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            s32 base; /* never set (see above) */
#ifdef TARGET_PC
            base = 0;
#endif
            cr = w->spark_color[0];
            cg = w->spark_color[1];
            cb = w->spark_color[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            spin = (i % 3) * 0x850 + i * 0x48F0 + base;
            math_world_to_view(&s->pts1[i], view3d->view, &dead.pos, &depth);
            cen_view = dead.pos;
            sprite_r = s->size[i];
            su = sprite_r * math_sin(spin - 0x2000);
            sv = sprite_r * math_sin(spin + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x += su;
            quad.v[0].pos.y += sv;
            quad.v[1].pos.x -= sv;
            quad.v[1].pos.y += su;
            quad.v[2].pos.x -= su;
            quad.v[2].pos.y -= sv;
            quad.v[3].pos.x += sv;
            quad.v[3].pos.y -= su;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            if (i % 2 != 0) {
                cr = w->halo_color[0];
                cg = w->halo_color[1];
                cb = w->halo_color[2];
                ca = s->alpha[i];
                halo_quad.color.r = cr;
                halo_quad.color.g = cg;
                halo_quad.color.b = cb;
                halo_quad.color.a = ca;
                math_world_to_view(&s->pts2[i], view3d->view, &dead.pos, &depth);
                halo_view = dead.pos;
                sprite_r = 1.5f * s->size[i];
                su = sprite_r * math_sin(spin - 0x2000);
                sv = sprite_r * math_sin(spin + 0x2000);
                halo_quad.v[0].pos = halo_view;
                halo_quad.v[1].pos = halo_view;
                halo_quad.v[2].pos = halo_view;
                halo_quad.v[3].pos = halo_view;
                halo_quad.v[0].pos.x += su;
                halo_quad.v[0].pos.y += sv;
                halo_quad.v[1].pos.x -= sv;
                halo_quad.v[1].pos.y += su;
                halo_quad.v[2].pos.x -= su;
                halo_quad.v[2].pos.y -= sv;
                halo_quad.v[3].pos.x += sv;
                halo_quad.v[3].pos.y -= su;
                gfx_submit(&halo_quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
