/* Same code as fx_orbs_draw_a, with other field offsets and constants. */
/*
 * Draws the 128 orbs of the large orb ring (FxOrbWorkA / FxOrbScratchA, placed
 * by fx_orbs_place_a) as rotated squares with the whole texture: like
 * fx_orbs_draw, but the texture rectangle is fixed (0..1), the colour comes
 * from the work area, the per-orb alpha from the scratch, and an orb is drawn
 * only while its progress is strictly between 0 and 0x4000.
 */
typedef struct FxOrbsDrawAR1Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xC];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0x1EA4];
    /* 0x1EBC */ s32 prog[256];
    /* 0x22BC */ u8 pad22BC[0x20C];
    /* 0x24C8 */ s32 spin;
    /* 0x24CC */ u8 pad24CC[0xC];
    /* 0x24D8 */ u8 color[3];
} FxOrbsDrawAR1Work;

typedef struct FxOrbsDrawAR1Scratch {
    /* 0x000 */ u8 pad0[0x1500];
    /* 0x1500 */ Vec pos[256];
    /* 0x2100 */ f32 scale[256];
    /* 0x2500 */ u8 pad2500[0x400];
    /* 0x2900 */ u8 alpha[256];
} FxOrbsDrawAR1Scratch;

static void fx_orbs_draw_a_r1(FxOrbView* view3d, FxOrbsDrawAR1Work* w, FxOrbsDrawAR1Scratch* sc)
{
    FxQuad1C quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    s32 progress;
    GfxOT* ot;
    s32 i;
    s32 base;
    s32 spin_angle;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 su;
    f32 sprite_r;
    f32 sv;

    ot = gfx_get_ot();
    base = w->spin * w->frame;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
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
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 256; i++) {
        progress = w->prog[i];
        if (progress > 0 && progress < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&sc->pos[i], view3d->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = sc->scale[i];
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
