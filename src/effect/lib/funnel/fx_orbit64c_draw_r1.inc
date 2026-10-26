/* Retargeted from fx_orbit64c_draw (same code at other offsets and constants). */
/*
 * The stream drawing of fx_orbit64_draw at the offsets of the b008 family (one width k244, colour at +0x248,
 * texture at +8).
 */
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

static void fx_orbit64c_draw_r1(FxWaveHost230* host, FxOrbit64cDrawWork_fxorbit64cdrawr1* w, FxOrbit64cScratch_fxorbit64cdrawr1* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead;
    Vec pe[2];
    f32 zr[2];
    GfxOT* ot;
    f32 u0;
    f32 u1;
    s16 v;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s32 i;
    s32 k;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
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
    for (i = 0; i < 96; i++) {
        r = w->col[0];
        g = w->col[1];
        b = w->col[2];
        a = s->alpha[i];
        q.color.r = r;
        q.color.g = g;
        q.color.b = b;
        q.color.a = a;
        for (k = 0; k < 6; k++) {
            q.v[0].uv.u = 0.0f;
            v = k * 0x20;
            u0 = (f32)v / 128.0f;
            u1 = (f32)(v + 0x20) / 128.0f;
            q.v[0].uv.v = u0;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = u0;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = u1;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts[i][k], host->view, &dead.pos, &zr[0]);
            pe[0] = dead.pos;
            math_world_to_view(&s->pts[i][k + 1], host->view, &dead.pos, &zr[1]);
            pe[1] = dead.pos;
            fx_strip_quad(out, pe[0], pe[1], zr, w->k244, w->k244);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
