/* Same code as fx_swarm128f_draw, with other field offsets and constants. */
/*
 * The 128-spark swarm drawing of fx_swarm128_draw at the offsets of a funnel: the sparks' progress, the cell
 * table, the colour and the scratch tables sit elsewhere. The depth is reduced by the glow size.
 */
typedef struct FxSwarm128fDrawT1Work {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ GameTexBuf* tex;
    /* 0x010 */ u8 pad10[0x38];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x3F8];
    /* 0x444 */ s32 prog[32];
    /* 0x4C4 */ u8 pad4C4[0x4C];
    /* 0x510 */ s32 spin;
    /* 0x514 */ u8 pad514[0x14];
    /* 0x528 */ u8 col[3];
    /* 0x52B */ u8 pad52B;
    /* 0x52C */ s32 ncell;
    /* 0x530 */ f32 tw;
    /* 0x534 */ f32 th;
    /* 0x538 */ s16 cx[8];
    /* 0x548 */ s16 cw[8];
} FxSwarm128fDrawT1Work;

typedef struct FxSwarm128fDrawT1Scratch {
    /* 0x000 */ u8 pad0[0x3BC];
    /* 0x3BC */ Vec pts[32];
    /* 0x53C */ f32 size[32];
    /* 0x5BC */ u8 alpha[32];
} FxSwarm128fDrawT1Scratch;

static void fx_swarm128f_draw_t1(FxWaveHost230* host, FxSwarm128fDrawT1Work* w, FxSwarm128fDrawT1Scratch* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec center;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 glow_size;
    s32 i;
    s32 spin_ang;
    s32 spin_step;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin_step = w->spin * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
    for (i = 0; i < 32; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_ang = (i * 0x1850 + (i % 3) * 0x850) + spin_step;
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
            center = dead.pos;
            glow_size = s->size[i];
            dx = glow_size * math_sin(spin_ang - 0x2000);
            dy = glow_size * math_sin(spin_ang + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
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
