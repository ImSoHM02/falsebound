/* Retargeted from fx_orbit64b_draw (same code at other offsets and constants). */
/*
 * The stream drawing of fx_orbit64_draw at the offsets of the b032 family (width k2458, odd frames 0.3 times
 * that, colour at +0x245C, alpha at +0x3160); the depth of every strip is the work area's k14.
 * fx_orbit64c_draw form (lane SL57): FxPrim1 projection slot, `/ 128.0f`, and `vp`/`zp` set at the top of
 * the segment loop so the copies `pe[n] = *vp` read through a register as in the target.
 */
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
    /* 0x1084 */ Vec pts[48][7];
    /* 0x2044 */ u8 pad2044[0x540];
    /* 0x2584 */ u8 alpha[48];
} FxOrbit64bScratch_fxorbit64bdrawr1;

static void fx_orbit64b_draw_r1(FxWaveHost230* host, FxOrbit64bDrawWork_fxorbit64bdrawr1* w, FxOrbit64bScratch_fxorbit64bdrawr1* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec pe[2]; /* view-space ends of the segment */
    Vec a;
    Vec b;
    f32 wd;
    f32 u0;
    f32 u1;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    wd = w->k2458;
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
    if (w->frame % 2 != 0) {
        wd = 0.3f * w->k2458;
    }
    for (i = 0; i < 48; i++) {
        cr = w->col[0];
        cg = w->col[1];
        cb = w->col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 6; k++) {
            vp = &dead.pos;
            zp = &zr[1];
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
            math_world_to_view(&s->pts[i][k], host->view, vp, &zr[0]);
            pe[0] = *vp;
            math_world_to_view(&s->pts[i][k + 1], host->view, vp, zp);
            pe[1] = *vp;
            b = pe[1];
            a = pe[0];
            fx_strip_quad(out, a, b, zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * w->k14));
        }
    }
}
