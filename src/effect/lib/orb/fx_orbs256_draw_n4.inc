/* Same code as fx_orbs256_draw, with other field offsets and constants. */
/*
 * Draws the 256 orbs of the b091 family as rotated textured squares while their progress is inside
 * (0, 0x4000): the same drawing as fx_orbs_draw (one texture rectangle for all, size and alpha from the scratch,
 * angle from the orb number and the frame, sorted by depth), with the liveness taken from the work area's
 * progress counters. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs256DrawN4Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xBC];
    /* 0x0C4 */ s32 frame;
    /* 0x0C8 */ u8 padC8[0x223C];
    /* 0x2304 */ s32 prog[128];
    /* 0x2504 */ u8 pad2504[0x110];
    /* 0x2614 */ s32 spin;
    /* 0x2618 */ u8 pad2618[0x10];
    /* 0x2628 */ u8 color[3];
    /* 0x262B */ u8 pad262B;
    /* 0x262C */ f32 tex_w;
    /* 0x2630 */ f32 tex_h;
    /* 0x2634 */ s16 tx;
    /* 0x2636 */ s16 ty;
    /* 0x2638 */ s16 tw;
    /* 0x263A */ s16 th;
} FxOrbs256DrawN4Work;

typedef struct FxOrbs256DrawN4Scratch {
    /* 0x000 */ u8 pad0[0x1200];
    /* 0x1200 */ Vec pos[128];
    /* 0x1800 */ f32 scale[128];
    /* 0x1A00 */ u8 pad1A00[0x200];
    /* 0x1C00 */ u8 alpha[128];
} FxOrbs256DrawN4Scratch;

static void fx_orbs256_draw_n4(FxOrbView* view3d, FxOrbs256DrawN4Work* w, FxOrbs256DrawN4Scratch* sc)
{
    GfxOT* ot;
    FxQuad1C quad;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin_angle;
    f32 su;
    f32 sv;
    f32 sprite_r;
    f32 v1, u1, v0, u0;

    ot = gfx_get_ot();
    base = w->spin * w->frame;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    v1 = (f32)(w->ty + w->th) / w->tex_h;
    u0 = (f32)w->tx / w->tex_w;
    u1 = (f32)(w->tx + w->tw) / w->tex_w;
    v0 = (f32)w->ty / w->tex_h;
    prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
    quad.v[0].uv.u = u0;
    quad.v[0].uv.v = v0;
    quad.v[1].uv.u = u1;
    quad.v[1].uv.v = v0;
    quad.v[2].uv.u = u1;
    quad.v[2].uv.v = v1;
    quad.v[3].uv.u = u0;
    quad.v[3].uv.v = v1;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&sc->pos[i], view3d->view, &dead.pos, &depth);
            cen_view = dead.pos;
            sprite_r = sc->scale[i];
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
