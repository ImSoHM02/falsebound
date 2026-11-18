/*
 * Draws the 16 x 16 orbs of the b078 family (fx_orbrings16_place): fx_orbs100_draw for sixteen rings of sixteen,
 * with the blend mode chosen by the work's +0x6C (0: prim_set_blend_mode mode 0, else 1). Every orb is a rotated
 * textured square at its stored size, turned by 0x1850 per orb number (3 numbers per ring) plus 0x850 per orb modulo 3.
 * The original adds an angle base that nothing sets (an uninitialised register); this C uses 0.
 */
typedef struct FxOrbRings16DWork {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x6C - 0xC];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x17C - 0x70];
    /* 0x17C */ s32 prog[16];
    /* 0x1BC */ u8 pad1bc[0x1DC - 0x1BC];
    /* 0x1DC */ u8 col[3];
} FxOrbRings16DWork;

typedef struct FxOrbRings16DScratch {
    /* 0x0000 */ u8 pad0[0x34F8];
    /* 0x34F8 */ Vec pos[16][16];
    /* 0x40F8 */ u8 pad40f8[0x4CF8 - 0x40F8];
    /* 0x4CF8 */ f32 size[16][16];
    /* 0x50F8 */ u8 pad50f8[0x54F8 - 0x50F8];
    /* 0x54F8 */ u8 alpha[16];
} FxOrbRings16DScratch;

static void fx_orbrings16_draw(FxOrbView* view3d, FxOrbRings16DWork* w, FxOrbRings16DScratch* s)
{
    FxQuad1C quad;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 spin_angle;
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
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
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
        prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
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
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            for (j = 0; j < 16; j++) {
                s32 base; /* never set (see above) */
#ifdef TARGET_PC
                base = 0;
#endif
                spin_angle = (j % 3) * 0x850 + (i * 3 + j) * 0x1850 + base;
                math_world_to_view(&s->pos[i][j], view3d->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = s->size[i][j];
                su = sprite_r * math_sin(spin_angle - 0x2000);
                sv = sprite_r * math_sin(spin_angle + 0x2000);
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
            }
        }
    }
}
