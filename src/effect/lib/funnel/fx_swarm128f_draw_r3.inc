/* Retargeted from fx_swarm128f_draw (same code at other offsets and constants). */
/*
 * The 128-spark swarm drawing of fx_swarm128_draw at the offsets of a funnel: the sparks' progress, the cell
 * table, the colour and the scratch tables sit elsewhere; the depth is reduced by the glow size.
 */
typedef struct FxSwarm128fWork_fxswarm128fdrawr3 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ GameTexBuf* tex;
    /* 0x010 */ u8 pad10[0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x111C];
    /* 0x115C */ s32 prog[64];
    /* 0x125C */ u8 pad125C[0x8C];
    /* 0x12E8 */ s32 spin;
    /* 0x12EC */ u8 pad12EC[0x14];
    /* 0x1300 */ u8 col[3];
    /* 0x1303 */ u8 pad1303;
    /* 0x1304 */ s32 ncell;
    /* 0x1308 */ f32 tw;
    /* 0x130C */ f32 th;
    /* 0x1310 */ s16 cx[8];
    /* 0x1320 */ s16 cw[8];
} FxSwarm128fWork_fxswarm128fdrawr3;

typedef struct FxSwarm128fScratch_fxswarm128fdrawr3 {
    /* 0x000 */ u8 pad0[0xCD8];
    /* 0xCD8 */ Vec pts[64];
    /* 0xFD8 */ f32 size[64];
    /* 0x10D8 */ u8 alpha[64];
} FxSwarm128fScratch_fxswarm128fdrawr3;

static void fx_swarm128f_draw_r3(FxWaveHost230* host, FxSwarm128fWork_fxswarm128fdrawr3* w, FxSwarm128fScratch_fxswarm128fdrawr3* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec c1;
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

    ot = fn_800A1998();
    tk = w->spin * w->frame;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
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
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + tk;
            q.v[0].uv.u = (f32)w->cx[FX_MOD(i, w->ncell)] / w->tw;
            q.v[0].uv.v = (f32)w->cx[FX_MOD(i, w->ncell) + 4] / w->th;
            q.v[1].uv.u = (f32)(w->cx[FX_MOD(i, w->ncell)] + w->cw[FX_MOD(i, w->ncell)]) / w->tw;
            q.v[1].uv.v = (f32)w->cx[FX_MOD(i, w->ncell) + 4] / w->th;
            q.v[2].uv.u = (f32)(w->cx[FX_MOD(i, w->ncell)] + w->cw[FX_MOD(i, w->ncell)]) / w->tw;
            q.v[2].uv.v = (f32)(w->cx[FX_MOD(i, w->ncell) + 4] + w->cw[FX_MOD(i, w->ncell) + 4]) / w->th;
            q.v[3].uv.u = (f32)w->cx[FX_MOD(i, w->ncell)] / w->tw;
            q.v[3].uv.v = (f32)(w->cx[FX_MOD(i, w->ncell) + 4] + w->cw[FX_MOD(i, w->ncell) + 4]) / w->th;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &depth);
            c1 = dead.pos;
            sz = s->size[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = c1;
            q.v[1].pos = c1;
            q.v[2].pos = c1;
            q.v[3].pos = c1;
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
