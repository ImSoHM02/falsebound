/* Retargeted from fx_orbit64b_draw (same code at other offsets and constants). */
/*
 * The stream drawing of fx_orbit64_draw at the offsets of the b032 family (width k2458, odd frames 0.3 times
 * that, colour at +0x245C, alpha at +0x3160); the depth of every strip is the work area's k14.
 */
typedef struct FxWaveHost230_fxorbit64bdrawr1 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxorbit64bdrawr1;

typedef struct FxOrbit64bDrawWork_fxorbit64bdrawr1 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ f32 k14;
    /* 0x018 */ u8 pad18[0x28];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x25C4];
    /* 0x2608 */ f32 k2458;
    /* 0x260C */ u8 col[3];
} FxOrbit64bDrawWork_fxorbit64bdrawr1;

typedef struct FxOrbit64bScratch_fxorbit64bdrawr1 {
    /* 0x000 */ u8 pad0[0x1084];
    /* 0x1084 */ Vec pts[64][7];
    /* 0x2584 */ u8 alpha[64];
} FxOrbit64bScratch_fxorbit64bdrawr1;

static void fx_orbit64b_draw_r1(FxWaveHost230_fxorbit64bdrawr1* host, FxOrbit64bDrawWork_fxorbit64bdrawr1* w, FxOrbit64bScratch_fxorbit64bdrawr1* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    Vec vp;
    Vec pc;
    Vec tmp;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    f32 wd;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;

    wd = w->k2458;
    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    fn_8009F914(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    if (w->frame % 2 != 0) {
        wd = 0.3f * w->k2458;
    }
    for (i = 0; i < 64; i++) {
        q.color.r = w->col[0];
        q.color.g = w->col[1];
        q.color.b = w->col[2];
        q.color.a = s->alpha[i];
        for (k = 0; k < 6; k++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            u0 = (f32)(k * 0x20) * 0.0078125f;
            u1 = (f32)(k * 0x20 + 0x20) * 0.0078125f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.v = u1;
            fn_800A2768(&s->pts[i][k], host->view, &tmp, &zr[0]);
            pc = tmp;
            a = tmp;
            fn_800A2768(&s->pts[i][k + 1], host->view, &tmp, &zr[1]);
            cur = tmp;
            b = tmp;
            fx_strip_quad(out, a, b, zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * w->k14));
        }
    }
}
