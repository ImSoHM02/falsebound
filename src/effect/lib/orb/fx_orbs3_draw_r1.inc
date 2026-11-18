/* Same code as fx_orbs3_draw, with other field offsets and constants. */
/*
 * Draws the 128 orbs of the two-layer orb effect (FxOrbs3Work / FxOrbs3Scratch) while their progress is inside
 * (0, 0x4000). Every live orb is moved to view space. The first layer (alpha1) is a square of the orb's size in
 * the work colour, drawn with one of two prims (even and odd orbs), the second layer (alpha2, odd orbs only) is a
 * square of 1.5 times the size in the second colour scaled by its alpha. Each square is turned by an angle that
 * depends on the orb number and the frame, and sorted by depth minus the size. `view3d` supplies the view
 * matrix (+0x230).
 */
typedef struct FxOrbs3DrawR1Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex0;
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padC[0x10];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0x1E04];
    /* 0x1E24 */ s32 prog[128];
    /* 0x2024 */ u8 pad2024[0x10C];
    /* 0x2130 */ s32 spin;
    /* 0x2134 */ u8 pad2134[0x10];
    /* 0x2144 */ u8 col1[3];
    /* 0x2147 */ u8 pad2147;
    /* 0x2148 */ u8 col2[3];
    /* 0x214B */ u8 col2_max;
} FxOrbs3DrawR1Work;

typedef struct FxOrbs3DrawR1Scratch {
    /* 0x000 */ u8 pad0[0x2560];
    /* 0x2560 */ Vec pos[128];
    /* 0x2B60 */ f32 size[128];
    /* 0x2D60 */ u8 alpha1[128];
    /* 0x2DE0 */ u8 alpha2[128];
} FxOrbs3DrawR1Scratch;

static void fx_orbs3_draw_r1(FxOrbView* view3d, FxOrbs3DrawR1Work* w, FxOrbs3DrawR1Scratch* s)
{
    GfxOT* ot;
    FxQuad1C quad_a;
    FxQuad1C quad_b;
    FxQuad1C quad_c;
    FxPrim1 proj;
    Vec view_a;
    Vec view_b;
    Vec view_c;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin_angle;
    f32 sprite_r;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = gfx_get_ot();
    base = w->spin * w->step;
    quad_a.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad_a.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad_a.hdr.count_m1 = 3;
    quad_a.hdr.tex_layers = 0;
    quad_a.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad_a.hdr.next = NULL;
    prim_set_mtx(&quad_a.hdr, 1);
    quad_b.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad_b.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad_b.hdr.count_m1 = 3;
    quad_b.hdr.tex_layers = 0;
    quad_b.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad_b.hdr.next = NULL;
    prim_set_mtx(&quad_b.hdr, 1);
    quad_c.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad_c.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad_c.hdr.count_m1 = 3;
    quad_c.hdr.tex_layers = 0;
    quad_c.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad_c.hdr.next = NULL;
    prim_set_mtx(&quad_c.hdr, 1);
    proj.hdr.flags = GFX_PRIM_POINTS;
    proj.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    proj.hdr.count_m1 = 0;
    proj.hdr.tex_layers = 0;
    proj.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    proj.hdr.next = NULL;
    prim_set_mtx(&proj.hdr, 1);
    prim_set_tex_keep_mode(&quad_a.hdr, w->tex0, 0);
    quad_a.v[0].uv.u = 0.0f;
    quad_a.v[0].uv.v = 0.0f;
    quad_a.v[1].uv.u = 1.0f;
    quad_a.v[1].uv.v = 0.0f;
    quad_a.v[2].uv.u = 1.0f;
    quad_a.v[2].uv.v = 1.0f;
    quad_a.v[3].uv.u = 0.0f;
    quad_a.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad_a.hdr, 1);
    prim_set_tex_keep_mode(&quad_b.hdr, w->tex1, 0);
    quad_b.v[0].uv.u = 0.0f;
    quad_b.v[0].uv.v = 0.0f;
    quad_b.v[1].uv.u = 1.0f;
    quad_b.v[1].uv.v = 0.0f;
    quad_b.v[2].uv.u = 1.0f;
    quad_b.v[2].uv.v = 1.0f;
    quad_b.v[3].uv.u = 0.0f;
    quad_b.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad_b.hdr, 1);
    prim_set_tex_keep_mode(&quad_c.hdr, w->tex1, 0);
    quad_c.v[0].uv.u = 0.0f;
    quad_c.v[0].uv.v = 0.0f;
    quad_c.v[1].uv.u = 1.0f;
    quad_c.v[1].uv.v = 0.0f;
    quad_c.v[2].uv.u = 1.0f;
    quad_c.v[2].uv.v = 1.0f;
    quad_c.v[3].uv.u = 0.0f;
    quad_c.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad_c.hdr, 2);
    prim_set_flag_bits(&quad_a.hdr, 0x40000);
    prim_set_flag_bits(&quad_b.hdr, 0x40000);
    prim_set_flag_bits(&quad_c.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_angle = i * 0x1850 + (i % 3) * 0x850 + base;
            math_world_to_view(&s->pos[i], view3d->view, &proj.pos, &depth);
            if (s->alpha1[i] != 0) {
                cr = w->col1[0];
                cg = w->col1[1];
                cb = w->col1[2];
                if (i % 2 != 0) {
                    quad_a.color.r = cr;
                    quad_a.color.g = cg;
                    quad_a.color.b = cb;
                    quad_a.color.a = s->alpha1[i];
                    view_a = proj.pos;
                    sprite_r = s->size[i];
                    su = sprite_r * math_sin(spin_angle - 0x2000);
                    sv = sprite_r * math_sin(spin_angle + 0x2000);
                    quad_a.v[0].pos = view_a;
                    quad_a.v[1].pos = view_a;
                    quad_a.v[2].pos = view_a;
                    quad_a.v[3].pos = view_a;
                    quad_a.v[0].pos.x = quad_a.v[0].pos.x + su;
                    quad_a.v[0].pos.y = quad_a.v[0].pos.y + sv;
                    quad_a.v[1].pos.x = quad_a.v[1].pos.x - sv;
                    quad_a.v[1].pos.y = quad_a.v[1].pos.y + su;
                    quad_a.v[2].pos.x = quad_a.v[2].pos.x - su;
                    quad_a.v[2].pos.y = quad_a.v[2].pos.y - sv;
                    quad_a.v[3].pos.x = quad_a.v[3].pos.x + sv;
                    quad_a.v[3].pos.y = quad_a.v[3].pos.y - su;
                    gfx_submit(&quad_a.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                } else {
                    quad_b.color.r = cr;
                    quad_b.color.g = cg;
                    quad_b.color.b = cb;
                    quad_b.color.a = s->alpha1[i];
                    view_b = proj.pos;
                    sprite_r = s->size[i];
                    su = sprite_r * math_sin(spin_angle - 0x2000);
                    sv = sprite_r * math_sin(spin_angle + 0x2000);
                    quad_b.v[0].pos = view_b;
                    quad_b.v[1].pos = view_b;
                    quad_b.v[2].pos = view_b;
                    quad_b.v[3].pos = view_b;
                    quad_b.v[0].pos.x = quad_b.v[0].pos.x + su;
                    quad_b.v[0].pos.y = quad_b.v[0].pos.y + sv;
                    quad_b.v[1].pos.x = quad_b.v[1].pos.x - sv;
                    quad_b.v[1].pos.y = quad_b.v[1].pos.y + su;
                    quad_b.v[2].pos.x = quad_b.v[2].pos.x - su;
                    quad_b.v[2].pos.y = quad_b.v[2].pos.y - sv;
                    quad_b.v[3].pos.x = quad_b.v[3].pos.x + sv;
                    quad_b.v[3].pos.y = quad_b.v[3].pos.y - su;
                    gfx_submit(&quad_b.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                }
            }
            if (s->alpha2[i] != 0) {
                if (i % 2 != 0) {
                    cr = FX_DIV(w->col2[0] * s->alpha2[i], w->col2_max);
                    cg = FX_DIV(w->col2[1] * s->alpha2[i], w->col2_max);
                    cb = FX_DIV(w->col2[2] * s->alpha2[i], w->col2_max);
                    quad_c.color.r = cr;
                    quad_c.color.g = cg;
                    quad_c.color.b = cb;
                    quad_c.color.a = s->alpha2[i];
                    view_c = proj.pos;
                    sprite_r = 1.5f * s->size[i];
                    su = sprite_r * math_sin(spin_angle - 0x2000);
                    sv = sprite_r * math_sin(spin_angle + 0x2000);
                    quad_c.v[0].pos = view_c;
                    quad_c.v[1].pos = view_c;
                    quad_c.v[2].pos = view_c;
                    quad_c.v[3].pos = view_c;
                    quad_c.v[0].pos.x = quad_c.v[0].pos.x + su;
                    quad_c.v[0].pos.y = quad_c.v[0].pos.y + sv;
                    quad_c.v[1].pos.x = quad_c.v[1].pos.x - sv;
                    quad_c.v[1].pos.y = quad_c.v[1].pos.y + su;
                    quad_c.v[2].pos.x = quad_c.v[2].pos.x - su;
                    quad_c.v[2].pos.y = quad_c.v[2].pos.y - sv;
                    quad_c.v[3].pos.x = quad_c.v[3].pos.x + sv;
                    quad_c.v[3].pos.y = quad_c.v[3].pos.y - su;
                    gfx_submit(&quad_c.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                }
            }
        }
    }
}
