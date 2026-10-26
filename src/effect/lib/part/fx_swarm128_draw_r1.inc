/* Retargeted from fx_swarm128_draw (same code at other offsets and constants). */
/*
 * Draws the live sparks of the 128-spark swarm (fx_swarm128_place): each is a textured square round its
 * projected position, turned by an angle that grows with the tick, the spark number and its place in a group of
 * three, of the glow size in the scratch, using one of up to 8 texture cells (by the spark number modulo
 * k347c) and the swarm colour with the spark's alpha. The depth is reduced by the glow size.
 */
typedef struct FxSwarm128DrawWork_fxswarm128drawr1 {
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
} FxSwarm128DrawWork_fxswarm128drawr1;

typedef struct FxSwarm128Scratch_fxswarm128drawr1 {
    /* 0x000 */ u8 pad0[0x86C];
    /* 0x86C */ Vec pts[128];
    /* 0xE6C */ f32 size[128];
    /* 0x106C */ u8 alpha[128];
} FxSwarm128Scratch_fxswarm128drawr1;

static void fx_swarm128_draw_r1(FxWaveHost230* host, FxSwarm128DrawWork_fxswarm128drawr1* w, FxSwarm128Scratch_fxswarm128drawr1* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot vpx;
    Vec p;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    s32 i;
    s32 a;
    s32 tk;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    tk = w->spin * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = i * 0x1850 + (i % 3) * 0x850 + tk;
            q.v[0].uv.u = (f32)w->cells.u[FX_MOD(i, w->ncell)] / w->tw;
            q.v[0].uv.v = (f32)w->cells.v[FX_MOD(i, w->ncell)] / w->th;
            q.v[1].uv.u = (f32)(w->cells.u[FX_MOD(i, w->ncell)] + w->cells.du[FX_MOD(i, w->ncell)]) / w->tw;
            q.v[1].uv.v = (f32)w->cells.v[FX_MOD(i, w->ncell)] / w->th;
            q.v[2].uv.u = (f32)(w->cells.u[FX_MOD(i, w->ncell)] + w->cells.du[FX_MOD(i, w->ncell)]) / w->tw;
            q.v[2].uv.v = (f32)(w->cells.v[FX_MOD(i, w->ncell)] + w->cells.dv[FX_MOD(i, w->ncell)]) / w->th;
            q.v[3].uv.u = (f32)w->cells.u[FX_MOD(i, w->ncell)] / w->tw;
            q.v[3].uv.v = (f32)(w->cells.v[FX_MOD(i, w->ncell)] + w->cells.dv[FX_MOD(i, w->ncell)]) / w->th;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &vpx.pos, &depth);
            p = vpx.pos;
            sz = s->size[i];
            dx = sz * math_sin(a - 0x2000);
            dy = sz * math_sin(a + 0x2000);
            q.v[0].pos = p;
            q.v[1].pos = p;
            q.v[2].pos = p;
            q.v[3].pos = p;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
        }
    }
}
