/* Retargeted from fx_orbs256_draw (same code at other offsets and constants). */
/*
 * Draws the 256 orbs of the b091 family as rotated textured squares while their progress is inside
 * (0, 0x4000): the same drawing as fx_orbs_draw (one texture rectangle for all, size and alpha from the scratch,
 * angle from the orb number and the frame, sorted by depth), with the liveness taken from the work area's
 * progress counters. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs256Work_fxorbs256drawn4 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xBC];
    /* 0x0C4 */ s32 frame;
    /* 0x0C8 */ u8 padC8[0x223C];
    /* 0x2304 */ s32 prog[128];
    /* 0x2504 */ u8 pad2504[0x110];
    /* 0x2614 */ s32 spin;
    /* 0x2618 */ u8 pad2618[0x10];
    /* 0x2628 */ u8 color[3];
    /* 0x262B */ u8 pad262B;
    /* 0x262C */ f32 tex_w;
    /* 0x2630 */ f32 tex_h;
    /* 0x2634 */ s16 tx;
    /* 0x2636 */ s16 ty;
    /* 0x2638 */ s16 tw;
    /* 0x263A */ s16 th;
} FxOrbs256Work_fxorbs256drawn4;

typedef struct FxOrbs256Scratch_fxorbs256drawn4 {
    /* 0x000 */ u8 pad0[0x1200];
    /* 0x1200 */ Vec pos[128];
    /* 0x1800 */ f32 scale[128];
    /* 0x1A00 */ u8 pad1A00[0x200];
    /* 0x1C00 */ u8 alpha[128];
} FxOrbs256Scratch_fxorbs256drawn4;

static void fx_orbs256_draw_n4(FxOrbView* view3d, FxOrbs256Work_fxorbs256drawn4* w, FxOrbs256Scratch_fxorbs256drawn4* sc)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    struct {
        GfxPrim hdr;
        u8 pad[0x18];
    } p2;
    FxProjSlot vpx;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 base;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    f32 u0, u1, v0, v1;

    ot = fn_800A1998();
    q.hdr.flags = 0x806;
    base = w->spin * w->frame;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    u0 = (f32)w->tx / w->tex_w;
    u1 = (f32)(w->tx + w->tw) / w->tex_w;
    v0 = (f32)w->ty / w->tex_h;
    v1 = (f32)(w->ty + w->th) / w->tex_h;
    fn_8009F914(&q.hdr, w->tex, 0);
    q.v[0].uv.u = u0;
    q.v[0].uv.v = v0;
    q.v[1].uv.u = u1;
    q.v[1].uv.v = v0;
    q.v[2].uv.u = u1;
    q.v[2].uv.v = v1;
    q.v[3].uv.u = u0;
    q.v[3].uv.v = v1;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    p2.hdr.flags = 0;
    p2.hdr.count_m1 = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    fn_8009FAD4(&p2.hdr, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = (i % 3) * 0x850 + base + i * 0x1850;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            fn_800A2768(&sc->pos[i], view3d->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = sc->scale[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp2;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos = vp2;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos = vp2;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos = vp2;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
