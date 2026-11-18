/* Same code as fx_surge_streak_draw, with other field offsets and constants. */
/*
 * Draws the streak of the surge effects (placed by fx_streak1_place): a glow square of width glow_width at the start
 * point, turned by streak_spin per frame, and a strip from the start to the end point of width `width` (both times
 * flicker_scale on odd frames), in the colour streak_color, texture 0.
 */
typedef struct FxSurgeStreakDrawR1Work {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padC[0x8];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0xF0];
    /* 0x108 */ f32 width;
    /* 0x10C */ u8 pad10C[0x4];
    /* 0x110 */ f32 glow_width;
    /* 0x114 */ f32 flicker_scale;
    /* 0x118 */ s32 streak_spin;
    /* 0x11C */ u8 streak_color[4];
} FxSurgeStreakDrawR1Work;

static void fx_surge_streak_draw_r1(FxWaveHost230* host, FxSurgeStreakDrawR1Work* w, FxSurgeScratch* s)
{
    GfxOT* ot;
    FxQuad1C quad;
    Vec out[4];
    FxPrim1 dead;
    Vec ends[2];
    f32 z[2];
    f32 glow_w;
    f32 sin_a;
    f32 width;
    f32 cos_a;
    s32 angle;

    ot = gfx_get_ot();
    width = w->width;
    glow_w = w->glow_width;
    angle = w->streak_spin * w->frame;
    if (w->frame % 2 != 0) {
        width = w->width * w->flicker_scale;
        glow_w = w->glow_width * w->flicker_scale;
    }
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
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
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
    math_world_to_view(&s->sp, host->view, &dead.pos, &z[0]);
    ends[0] = dead.pos;
    math_world_to_view(&s->sv, host->view, &dead.pos, &z[1]);
    ends[1] = dead.pos;
    quad.color.r = w->streak_color[0];
    quad.color.g = w->streak_color[1];
    quad.color.b = w->streak_color[2];
    quad.color.a = w->streak_color[3];
    sin_a = glow_w * math_sin(angle - 0x2000);
    cos_a = glow_w * math_sin(angle + 0x2000);
    quad.v[0].pos = ends[0];
    quad.v[1].pos = ends[0];
    quad.v[2].pos = ends[0];
    quad.v[3].pos = ends[0];
    quad.v[0].pos.x += sin_a;
    quad.v[0].pos.y += cos_a;
    quad.v[1].pos.x -= cos_a;
    quad.v[1].pos.y += sin_a;
    quad.v[2].pos.x -= sin_a;
    quad.v[2].pos.y -= cos_a;
    quad.v[3].pos.x += cos_a;
    quad.v[3].pos.y -= sin_a;
    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (z[0] - glow_w)));
    fx_strip_quad(out, ends[0], ends[1], z, width, width);
    quad.v[0].pos = out[0];
    quad.v[1].pos = ends[1];
    quad.v[2].pos = out[1];
    quad.v[3].pos = ends[0];
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    gfx_submit(&quad.hdr, ot, (u32)(4.0f * z[0]));
}
