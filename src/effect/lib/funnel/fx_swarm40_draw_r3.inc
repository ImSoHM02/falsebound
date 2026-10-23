/* Retargeted from fx_swarm40_draw (same code at other offsets and constants). */
/*
 * Draws the 40 sparks of a funnel (fx_funnel_orbs40 placed them) whose progress is in (0, 0x4000): each is a
 * textured square (blend 1) round its projected position, turned by an angle that grows with the tick, the spark
 * number and its place in a group of three, of the glow size in the scratch, in colour A with the spark's alpha;
 * odd sparks get a second, additive square (blend 2) at their second position in colour B scaled by the alpha.
 * The depth is reduced by the glow size.
 */
typedef struct FxSwarm40DrawWork_fxswarm40drawr3 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x34];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x9C4];
    /* 0xA04 */ s32 prog[64];
    /* 0xB04 */ u8 padB04[0xC];
    /* 0xB10 */ s32 spin;
    /* 0xB14 */ u8 padB14[0x14];
    /* 0xB28 */ u8 ca[3];
    /* 0xB2B */ u8 amax;
    /* 0xB2C */ u8 cb[3];
} FxSwarm40DrawWork_fxswarm40drawr3;

typedef struct FxFn40Scratch_fxswarm40drawr3 {
    /* 0x000 */ u8 pad0[0x598];
    /* 0x598 */ Vec pos2[64];
    /* 0x898 */ Vec pos3[64];
    /* 0xB98 */ f32 scale[64];
    /* 0xC98 */ u8 alpha[64];
} FxFn40Scratch_fxswarm40drawr3;

static void fx_swarm40_draw_r3(FxWaveHost230* host, FxSwarm40DrawWork_fxswarm40drawr3* w, FxFn40Scratch_fxswarm40drawr3* s)
{
    FxQuad1C q1;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec c1;
    Vec c2;
    f32 depth;
    f32 dy;
    f32 sz;
    f32 dx;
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
    q1.hdr.flags = 0x806;
    q1.hdr.count_m1 = 3;
    q1.hdr.tag = 0x70;
    q1.hdr.tex_layers = 0;
    q1.hdr.vtx_prog = 0x9D9D9D9DBull;
    q1.hdr.next = NULL;
    prim_set_mtx(&q1.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q1.hdr, w->tex, 0);
    q1.v[0].uv.u = 0.0f;
    q1.v[0].uv.v = 0.0f;
    q1.v[1].uv.u = 1.0f;
    q1.v[1].uv.v = 0.0f;
    q1.v[2].uv.u = 1.0f;
    q1.v[2].uv.v = 1.0f;
    q1.v[3].uv.u = 0.0f;
    q1.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q1.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 2);
    prim_set_flag_bits(&q1.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + tk;
            cr = w->ca[0];
            cg = w->ca[1];
            cb = w->ca[2];
            ca = s->alpha[i];
            q1.color.r = cr;
            q1.color.g = cg;
            q1.color.b = cb;
            q1.color.a = ca;
            math_world_to_view(&s->pos2[i], host->view, &dead.pos, &depth);
            c1 = dead.pos;
            sz = s->scale[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q1.v[0].pos = c1;
            q1.v[1].pos = c1;
            q1.v[2].pos = c1;
            q1.v[3].pos = c1;
            q1.v[0].pos.x += dx;
            q1.v[0].pos.y += dy;
            q1.v[1].pos.x -= dy;
            q1.v[1].pos.y += dx;
            q1.v[2].pos.x -= dx;
            q1.v[2].pos.y -= dy;
            q1.v[3].pos.x += dy;
            q1.v[3].pos.y -= dx;
            gfx_submit(&q1.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            if (i % 2 != 0) {
                cr = FX_DIV(w->cb[0] * s->alpha[i], w->amax);
                cg = FX_DIV(w->cb[1] * s->alpha[i], w->amax);
                cb = FX_DIV(w->cb[2] * s->alpha[i], w->amax);
                ca = s->alpha[i];
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->pos3[i], host->view, &dead.pos, &depth);
                c2 = dead.pos;
                sz = s->scale[i];
                dx = sz * fn_800A99F4(a - 0x2000);
                dy = sz * fn_800A99F4(a + 0x2000);
                q2.v[0].pos = c2;
                q2.v[1].pos = c2;
                q2.v[2].pos = c2;
                q2.v[3].pos = c2;
                q2.v[0].pos.x += dx;
                q2.v[0].pos.y += dy;
                q2.v[1].pos.x -= dy;
                q2.v[1].pos.y += dx;
                q2.v[2].pos.x -= dx;
                q2.v[2].pos.y -= dy;
                q2.v[3].pos.x += dy;
                q2.v[3].pos.y -= dx;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            }
        }
    }
}
