/* Retargeted from fx_orbit64c_draw (same code at other offsets and constants). */
/*
 * The stream drawing of fx_orbit64_draw at the offsets of the b008 family (one width k244, colour at +0x248,
 * texture at +8).
 */
typedef struct FxWaveHost230_fxorbit64cdrawr1 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxorbit64cdrawr1;

typedef struct FxOrbit64cDrawWork_fxorbit64cdrawr1 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0xDA4];
    /* 0xDB0 */ f32 k244;
    /* 0xDB4 */ u8 col[3];
} FxOrbit64cDrawWork_fxorbit64cdrawr1;

typedef struct FxOrbit64cScratch_fxorbit64cdrawr1 {
    /* 0x000 */ u8 pad0[0x10EC];
    /* 0x10EC */ Vec pts[96][7];
    /* 0x306C */ u8 pad306C[0xA80];
    /* 0x3AEC */ u8 alpha[96];
} FxOrbit64cScratch_fxorbit64cdrawr1;

static void fx_orbit64c_draw_r1(FxWaveHost230_fxorbit64cdrawr1* host, FxOrbit64cDrawWork_fxorbit64cdrawr1* w, FxOrbit64cScratch_fxorbit64cdrawr1* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    Vec vp;
    Vec pc;
    Vec tmp;
    Vec cur;
    Vec out[4];
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;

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
    for (i = 0; i < 96; i++) {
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
            fn_800A2768(&s->pts[i][k + 1], host->view, &tmp, &zr[1]);
            cur = tmp;
            fx_strip_quad(out, pc, cur, zr, w->k244, w->k244);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
