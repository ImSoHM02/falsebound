/* Same code as fx_orbs100_draw, with other field offsets and constants. */
/*
 * Draws the 10 x 10 orbs of the b164 family as rotated textured squares: row i is drawn while its progress
 * counter is inside (0, 0x4000), with the row's alpha and the work colour. Every orb is moved to view space and
 * drawn at its stored size, turned by an angle of 0x1850 per orb number (continuing from row to row, 3 per row
 * offset 0x850 per number modulo 3), sorted by depth. The original adds an angle base that nothing sets (a
 * leftover register value of the caller); this C uses 0. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs100DrawR2Work {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x1FC];
    /* 0x210 */ s32 prog[10];
    /* 0x238 */ u8 pad238[0x20];
    /* 0x258 */ u8 col[3];
} FxOrbs100DrawR2Work;

typedef struct FxOrbs100DrawR2Scratch {
    /* 0x000 */ u8 pad0[0x35C0];
    /* 0x35C0 */ Vec pos[10][8];
    /* 0x3980 */ f32 size[10][8];
    /* 0x3AC0 */ u8 alpha[10];
} FxOrbs100DrawR2Scratch;

static void fx_orbs100_draw_r2(FxOrbView* view3d, FxOrbs100DrawR2Work* w, FxOrbs100DrawR2Scratch* s)
{
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    GfxOT* ot;
    FxQuad1C quad;
    FxPrim1 proj;
    Vec cen_view;
    f32 depth;
    s32 i;
    s32 j;
    s32 spin_angle;
    s32 base;
    f32 sprite_r;
    f32 su;
    f32 sv;

#ifdef TARGET_PC
    base = 0;
#endif
    ot = gfx_get_ot();
    proj.hdr.flags = GFX_PRIM_POINTS;
    proj.hdr.count_m1 = 0;
    proj.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    proj.hdr.tex_layers = 0;
    proj.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    proj.hdr.next = NULL;
    prim_set_mtx(&proj.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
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
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 10; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            for (j = 0; j < 8; j++) {
                spin_angle = (j % 3) * 0x850 + (i * 3 + j) * 0x1850 + base;
                math_world_to_view(&s->pos[i][j], view3d->view, &proj.pos, &depth);
                cen_view = proj.pos;
                sprite_r = s->size[i][j];
                su = sprite_r * math_sin(spin_angle - 0x2000);
                sv = sprite_r * math_sin(spin_angle + 0x2000);
                quad.v[0].pos = cen_view;
                quad.v[1].pos = cen_view;
                quad.v[2].pos = cen_view;
                quad.v[3].pos = cen_view;
                quad.v[0].pos.x = quad.v[0].pos.x + su;
                quad.v[0].pos.y = quad.v[0].pos.y + sv;
                quad.v[1].pos.x = quad.v[1].pos.x - sv;
                quad.v[1].pos.y = quad.v[1].pos.y + su;
                quad.v[2].pos.x = quad.v[2].pos.x - su;
                quad.v[2].pos.y = quad.v[2].pos.y - sv;
                quad.v[3].pos.x = quad.v[3].pos.x + sv;
                quad.v[3].pos.y = quad.v[3].pos.y - su;
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}
