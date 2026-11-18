/* Same code as fx_sprites64_draw, with other field offsets and constants. */
/*
 * Draws the 64 glow sprites of fx_motes64_place while their progress is inside (0, 0x4000): the point is moved
 * to view space and the quad is a square of the stored glow size turned by an angle that depends on the mote
 * number and the mote's running seed (0x6580 per mote, 0x6983 per number modulo 5). The second textured prim
 * (texture at +8) is set up but never drawn.
 */
typedef struct FxSprites64DrawR2Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x4];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padC[0x12A4];
    /* 0x12B0 */ s32 prog[192];
    /* 0x15B0 */ u8 pad15B0[0x1C];
    /* 0x15CC */ u8 col[3];
} FxSprites64DrawR2Work;

typedef struct FxSprites64DrawR2Scratch {
    /* 0x000 */ Vec pts[192];
    /* 0x900 */ f32 size[192];
    /* 0xC00 */ u8 alpha[192];
} FxSprites64DrawR2Scratch;

static void fx_sprites64_draw_r2(FxWaveHost230* host, FxSprites64DrawR2Work* w, FxSprites64DrawR2Scratch* s)
{
    FxQuad1C quad;
    f32 sin_a;
    FxQuad1C quad2;
    FxProjSlot tmpx;
    GfxPrim dead;
    s32 i;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    f32 sprite_r;
    f32 cos_a;
    s32 angle;
    s32 seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    quad2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad2.hdr.count_m1 = 3;
    quad2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad2.hdr.tex_layers = 0;
    quad2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad2.hdr.next = NULL;
    prim_set_mtx(&quad2.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex0, 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad2.hdr, w->tex1, 0);
    quad2.v[0].uv.u = 0.0f;
    quad2.v[0].uv.v = 0.0f;
    quad2.v[1].uv.u = 1.0f;
    quad2.v[1].uv.v = 0.0f;
    quad2.v[2].uv.u = 1.0f;
    quad2.v[2].uv.v = 1.0f;
    quad2.v[3].uv.u = 0.0f;
    quad2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad2.hdr, 0);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&quad2.hdr, 0x40000);
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 192; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            seed = i * 0x6580;
            angle = seed + (i % 5) * 0x6983;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &tmpx.pos, &depth);
            cen_view = tmpx.pos;
            sprite_r = s->size[i];
            sin_a = sprite_r * math_sin(angle - 0x2000);
            cos_a = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x += sin_a;
            quad.v[0].pos.y += cos_a;
            quad.v[1].pos.x -= cos_a;
            quad.v[1].pos.y += sin_a;
            quad.v[2].pos.x -= sin_a;
            quad.v[2].pos.y -= cos_a;
            quad.v[3].pos.x += cos_a;
            quad.v[3].pos.y -= sin_a;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
