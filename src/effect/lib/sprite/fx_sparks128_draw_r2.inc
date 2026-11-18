/* Same code as fx_sparks128_draw, with other field offsets and constants. */
/*
 * Draws the 128 glow sprites of a spark swarm while their progress is inside (0, 0x4000): every spark is a square of
 * its stored glow size turned by an angle that depends on its number (modulo 3), its index and the spin * frame
 * phase, in the work colour with the spark's alpha, and sorted by its depth minus the glow size.
 */
typedef struct FxSparks128DrawR2Work {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ GameTexBuf* tex;
    /* 0x010 */ u8 pad10[0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x2BD4];
    /* 0x2C14 */ s32 prog[128];
    /* 0x2E14 */ u8 pad2E14[0x110];
    /* 0x2F24 */ s32 spin;
    /* 0x2F28 */ u8 pad2F28[0x10];
    /* 0x2F38 */ u8 col[3];
} FxSparks128DrawR2Work;

typedef struct FxSparks128DrawR2Scratch {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pts[128];
    /* 0x618 */ f32 size[128];
    /* 0x818 */ u8 alpha[128];
} FxSparks128DrawR2Scratch;

static void fx_sparks128_draw_r2(FxWaveHost230* host, FxSparks128DrawR2Work* w, FxSparks128DrawR2Scratch* s)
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
    s32 phase;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 sprite_r;

    ot = gfx_get_ot();
    phase = w->spin * w->frame;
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + phase;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &depth);
            sprite_r = s->size[i];
            cen_view = dead.pos;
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
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
        }
    }
}
