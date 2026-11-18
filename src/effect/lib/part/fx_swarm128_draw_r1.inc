/* Same code as fx_swarm128_draw, with other field offsets and constants. */
/*
 * Draws the live sparks of the 128-spark swarm (fx_swarm128_place): each is a textured square round its
 * projected position, turned by an angle that grows with the tick, the spark number and its place in a group of
 * three, of the glow size in the scratch, using one of up to 8 texture cells (by the spark number modulo
 * k347c) and the swarm colour with the spark's alpha. The depth is reduced by the glow size.
 */
typedef struct FxSwarm128DrawR1Work {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x10];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0x71C];
    /* 0x744 */ s32 prog[128];
    /* 0x944 */ u8 pad944[0x114];
    /* 0xA58 */ s32 spin;
    /* 0xA5C */ u8 padA5C[0x18];
    /* 0xA74 */ u8 col[3];
    /* 0xA77 */ u8 padA77;
    /* 0xA78 */ s32 ncell;
    /* 0xA7C */ f32 tw;
    /* 0xA80 */ f32 th;
    /* 0xA84 */ struct { s16 u[4]; s16 v[4]; s16 du[4]; s16 dv[4]; } cells; /* texture cells in texels */
} FxSwarm128DrawR1Work;

typedef struct FxSwarm128DrawR1Scratch {
    /* 0x000 */ u8 pad0[0x86C];
    /* 0x86C */ Vec pts[128];
    /* 0xE6C */ f32 size[128];
    /* 0x106C */ u8 alpha[128];
} FxSwarm128DrawR1Scratch;

static void fx_swarm128_draw_r1(FxWaveHost230* host, FxSwarm128DrawR1Work* w, FxSwarm128DrawR1Scratch* s)
{
    FxQuad1C quad;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot proj;
    Vec cen_view;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sprite_r;
    s32 i;
    s32 angle;
    s32 phase;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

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
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            angle = i * 0x1850 + (i % 3) * 0x850 + phase;
            quad.v[0].uv.u = (f32)w->cells.u[FX_MOD(i, w->ncell)] / w->tw;
            quad.v[0].uv.v = (f32)w->cells.v[FX_MOD(i, w->ncell)] / w->th;
            quad.v[1].uv.u = (f32)(w->cells.u[FX_MOD(i, w->ncell)] + w->cells.du[FX_MOD(i, w->ncell)]) / w->tw;
            quad.v[1].uv.v = (f32)w->cells.v[FX_MOD(i, w->ncell)] / w->th;
            quad.v[2].uv.u = (f32)(w->cells.u[FX_MOD(i, w->ncell)] + w->cells.du[FX_MOD(i, w->ncell)]) / w->tw;
            quad.v[2].uv.v = (f32)(w->cells.v[FX_MOD(i, w->ncell)] + w->cells.dv[FX_MOD(i, w->ncell)]) / w->th;
            quad.v[3].uv.u = (f32)w->cells.u[FX_MOD(i, w->ncell)] / w->tw;
            quad.v[3].uv.v = (f32)(w->cells.v[FX_MOD(i, w->ncell)] + w->cells.dv[FX_MOD(i, w->ncell)]) / w->th;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = s->size[i];
            dx = sprite_r * math_sin(angle - 0x2000);
            dy = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x += dx;
            quad.v[0].pos.y += dy;
            quad.v[1].pos.x -= dy;
            quad.v[1].pos.y += dx;
            quad.v[2].pos.x -= dx;
            quad.v[2].pos.y -= dy;
            quad.v[3].pos.x += dy;
            quad.v[3].pos.y -= dx;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
        }
    }
}
