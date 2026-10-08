/*
 * Draws the helix of fx_helix64_place while its progress (k90) is above 0: the helix origin is moved to view
 * space and every one of the 64 points becomes a textured strip from the origin to the point (fx_strip_quad,
 * widths ka / kb of the scratch), the colour running from colour A (with the helix alpha) at the origin to
 * colour B (alpha 0) at the point. The depth of every quad is the work area's k14.
 */
typedef struct FxHelix64DrawWork {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ f32 k14;
    /* 0x18 */ u8 pad18[0x90 - 0x18];
    /* 0x90 */ s32 k90;
    /* 0x94 */ u8 pad94[0xC0 - 0x94];
    /* 0xC0 */ u8 ca[3];
    /* 0xC3 */ u8 cb[3];
} FxHelix64DrawWork;

static void fx_helix64_draw(FxWaveHost230* host, FxHelix64DrawWork* w, FxHelix64Scratch* s)
{
    FxQuadT q;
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
    f32 wa;
    f32 wb;
    s32 k;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    fn_8009FAD4(&q.q.hdr, 1);
    fn_8009F914(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.q.hdr, 1);
    fn_8009FB34(&q.q.hdr, 0x40000);
    if (w->k90 > 0) {
        wa = s->ka;
        wb = s->kb;
        fn_800A2768(&s->org, host->view, &tmp, &zr[0]);
        vp = tmp;
        pc = vp;
        for (k = 0; k < 64; k++) {
            q.q.v[0].color.r = w->ca[0];
            q.q.v[0].color.g = w->ca[1];
            q.q.v[0].color.b = w->ca[2];
            q.q.v[0].color.a = s->alpha;
            q.q.v[1].color.r = w->ca[0];
            q.q.v[1].color.g = w->ca[1];
            q.q.v[1].color.b = w->ca[2];
            q.q.v[1].color.a = s->alpha;
            q.q.v[2].color.r = w->cb[0];
            q.q.v[2].color.g = w->cb[1];
            q.q.v[2].color.b = w->cb[2];
            q.q.v[2].color.a = 0;
            q.q.v[3].color.r = w->cb[0];
            q.q.v[3].color.g = w->cb[1];
            q.q.v[3].color.b = w->cb[2];
            q.q.v[3].color.a = 0;
            fn_800A2768(&s->pts[k], host->view, &tmp, &zr[1]);
            cur = tmp;
            b = tmp;
            a = vp;
            fx_strip_quad(out, &a, &b, zr, wa, wb);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            fn_800A0BE4(&q.q.hdr, ot, (u32)(4.0f * w->k14));
        }
    }
}
