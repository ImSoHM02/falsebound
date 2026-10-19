/* Retargeted from fx_helix64b_draw (same code at other offsets and constants). */
/*
 * Draws the helix of fx_helix64b_place while it is live: the helix origin is moved to view space and every
 * one of the 64 points becomes a textured strip from the origin to the point (fx_strip_quad, widths ka / kb of
 * the scratch), the colour running from colour A (with the helix alpha) at the origin to colour B (alpha 0) at
 * the point.
 */
typedef struct FxHelix64bDrawWork_fxhelix64bdrawr5 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x9E0];
    /* 0x9E8 */ u8 ca[3];
    /* 0x9EB */ u8 cb[3];
} FxHelix64bDrawWork_fxhelix64bdrawr5;

typedef struct FxHelix64bScratch_fxhelix64bdrawr5 {
    /* 0x000 */ u8 pad0[0x5D00];
    /* 0x5D00 */ Vec org;
    /* 0x5D0C */ Vec pts[48];
    /* 0x5F4C */ s32 live;
    /* 0x5F50 */ u8 alpha;
    /* 0x5F51 */ u8 pad5F51[0x3];
    /* 0x5F54 */ f32 ka;
    /* 0x5F58 */ f32 kb;
} FxHelix64bScratch_fxhelix64bdrawr5;

static void fx_helix64b_draw_r5(FxWaveHost230* host, FxHelix64bDrawWork_fxhelix64bdrawr5* w, FxHelix64bScratch_fxhelix64bdrawr5* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec pe[2]; /* view-space ends: origin, point */
    Vec a;
    Vec b;
    f32 wa;
    f32 wb;
    Vec* vp; /* out-parameter of the origin's projection */
    f32* zp; /* depth out of the points' projections */
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr2;
    u8 cg2;
    u8 cb2;
    u8 ca2;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    vp = &dead.pos;
    zp = &zr[1];
    if (s->live != 0) {
        wa = s->ka;
        wb = s->kb;
        math_world_to_view(&s->org, host->view, vp, &zr[0]);
        pe[0] = dead.pos;
        for (k = 0; k < 48; k++) {
            cr = w->ca[0];
            cg = w->ca[1];
            cb = w->ca[2];
            ca = s->alpha;
            cr2 = w->cb[0];
            cg2 = w->cb[1];
            cb2 = w->cb[2];
            ca2 = 0;
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            q.q.v[2].color.r = cr2;
            q.q.v[2].color.g = cg2;
            q.q.v[2].color.b = cb2;
            q.q.v[2].color.a = ca2;
            q.q.v[3].color.r = cr2;
            q.q.v[3].color.g = cg2;
            q.q.v[3].color.b = cb2;
            q.q.v[3].color.a = ca2;
            math_world_to_view(&s->pts[k], host->view, &dead.pos, zp);
            pe[1] = dead.pos;
            b = pe[1];
            a = pe[0];
            fx_strip_quad(out, a, b, zr, wa, wb);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
