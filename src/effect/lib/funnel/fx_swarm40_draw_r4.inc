/* Retargeted from fx_swarm40_draw (same code at other offsets and constants). */
/*
 * Draws the 40 sparks of a funnel (fx_funnel_orbs40 placed them) whose progress is in (0, 0x4000): each is a
 * textured square (blend 1) round its projected position, turned by an angle that grows with the tick, the spark
 * number and its place in a group of three, of the glow size in the scratch, in colour A with the spark's alpha;
 * odd sparks get a second, additive square (blend 2) at their second position in colour B scaled by the alpha.
 * The depth is reduced by the glow size.
 */
typedef struct FxWaveHost230_fxswarm40drawr4 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxswarm40drawr4;

typedef struct FxSwarm40DrawWork_fxswarm40drawr4 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x34];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x2AC];
    /* 0x2EC */ s32 prog[40];
    /* 0x38C */ u8 pad38C[0x2C];
    /* 0x3B8 */ s32 spin;
    /* 0x3BC */ u8 pad3BC[0x14];
    /* 0x3D0 */ u8 ca[3];
    /* 0x3D3 */ u8 amax;
    /* 0x3D4 */ u8 cb[3];
} FxSwarm40DrawWork_fxswarm40drawr4;

typedef struct FxFn40Scratch_fxswarm40drawr4 {
    /* 0x000 */ u8 pad0[0x28];
    /* 0x028 */ Vec pos2[40];
    /* 0x208 */ u8 pad208[0x60];
    /* 0x268 */ Vec pos3[40];
    /* 0x448 */ u8 pad448[0x60];
    /* 0x4A8 */ f32 scale[40];
    /* 0x548 */ u8 pad548[0x20];
    /* 0x568 */ u8 alpha[40];
} FxFn40Scratch_fxswarm40drawr4;

static void fx_swarm40_draw_r4(FxWaveHost230_fxswarm40drawr4* host, FxSwarm40DrawWork_fxswarm40drawr4* w, FxFn40Scratch_fxswarm40drawr4* s)
{
    FxQuad1C q1;
    FxQuad1C q2;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    s32 i;
    s32 a;
    s32 tk;
    s32 al;

    tk = w->spin * w->frame;
    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    q1.hdr.flags = 0x806;
    q1.hdr.count_m1 = 3;
    q1.hdr.tag = 0x70;
    q1.hdr.tex_layers = 0;
    q1.hdr.vtx_prog = 0x9D9D9D9DBull;
    q1.hdr.next = NULL;
    fn_8009FAD4(&q1.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    fn_8009FAD4(&q2.hdr, 1);
    fn_8009F914(&q1.hdr, w->tex, 0);
    q1.v[0].uv.u = 0.0f;
    q1.v[0].uv.v = 0.0f;
    q1.v[1].uv.u = 1.0f;
    q1.v[1].uv.v = 0.0f;
    q1.v[2].uv.u = 1.0f;
    q1.v[2].uv.v = 1.0f;
    q1.v[3].uv.u = 0.0f;
    q1.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q1.hdr, 1);
    fn_8009F914(&q2.hdr, w->tex, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q2.hdr, 2);
    fn_8009FB34(&q1.hdr, 0x40000);
    fn_8009FB34(&q2.hdr, 0x40000);
    for (i = 0; i < 40; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            q1.color.r = w->ca[0];
            q1.color.g = w->ca[1];
            q1.color.b = w->ca[2];
            q1.color.a = s->alpha[i];
            a = (i % 3) * 0x850 + tk + i * 0x1850;
            fn_800A2768(&s->pos2[i], host->view, &vp, &depth);
            sz = s->scale[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q1.v[0].pos = vp;
            q1.v[1].pos = vp;
            q1.v[2].pos = vp;
            q1.v[3].pos = vp;
            q1.v[0].pos.x += dx;
            q1.v[0].pos.y += dy;
            q1.v[1].pos.x -= dy;
            q1.v[1].pos.y += dx;
            q1.v[2].pos.x -= dx;
            q1.v[2].pos.y -= dy;
            q1.v[3].pos.x += dy;
            q1.v[3].pos.y -= dx;
            fn_800A0BE4(&q1.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            if (i % 2 != 0) {
                al = s->alpha[i];
                q2.color.r = (w->cb[0] * al) / w->amax;
                q2.color.g = (w->cb[1] * al) / w->amax;
                q2.color.b = (w->cb[2] * al) / w->amax;
                q2.color.a = al;
                fn_800A2768(&s->pos3[i], host->view, &vp, &depth);
                sz = s->scale[i];
                dx = sz * fn_800A99F4(a - 0x2000);
                dy = sz * fn_800A99F4(a + 0x2000);
                q2.v[0].pos = vp;
                q2.v[1].pos = vp;
                q2.v[2].pos = vp;
                q2.v[3].pos = vp;
                q2.v[0].pos.x += dx;
                q2.v[0].pos.y += dy;
                q2.v[1].pos.x -= dy;
                q2.v[1].pos.y += dx;
                q2.v[2].pos.x -= dx;
                q2.v[2].pos.y -= dy;
                q2.v[3].pos.x += dy;
                q2.v[3].pos.y -= dx;
                fn_800A0BE4(&q2.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            }
        }
    }
}
