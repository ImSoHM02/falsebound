/* Retargeted from fx_fnhelix_draw_n3 (same code at other offsets and constants). */
/* Retargeted from fx_fnhelix_draw (same code at other offsets and constants). */
/*
 * Draws the two helices of a funnel (fx_funnel_helix2 placed the 64 points each) while the first one is live:
 * the helix origin is moved to view space and every point becomes a textured strip from the origin to the point
 * (fx_strip_quad; widths k12c[j] / k134[j] times the helix progress), the colour running from colour A (with the
 * helix alpha) at the origin to colour B (alpha 0) at the point.
 */
typedef struct FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn3r1 {
    /* 0x000 */ u8 pad0;
    /* 0x001 */ GameTexBuf* tex;
    /* 0x005 */ u8 pad5[0x117];
    /* 0x11C */ s32 n[2];
    /* 0x124 */ u8 pad124[0x4];
    /* 0x128 */ s32 fade[2];
    /* 0x130 */ u8 pad130[0x1C];
    /* 0x14C */ f32 k12c[2];
    /* 0x154 */ f32 k134[2];
    /* 0x15C */ u8 cw[6][2];
} FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn3r1;

typedef struct FxFnHelixScratch_fxfnhelixdrawn3r1 {
    /* 0x000 */ u8 pad0[0x13A4];
    /* 0x13A4 */ Vec org[2];
    /* 0x13BC */ Vec pts[2][64];
    /* 0x19BC */ u8 alpha[2];
} FxFnHelixScratch_fxfnhelixdrawn3r1;

static void fx_fnhelix_draw_n3_r1(FxWaveHost230* host, FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn3r1* w, FxFnHelixScratch_fxfnhelixdrawn3r1* s)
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
    s32 j;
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
    for (j = 0; j < 2; j++) {
        if (w->n[0] > 0 && w->fade[0] > 0) {
            wa = (w->k12c[j] * (f32)w->n[j]) / 16384.0f;
            wb = (w->k134[j] * (f32)w->n[j]) / 16384.0f;
            fn_800A2768(&s->org[j], host->view, &tmp, &zr[0]);
            vp = tmp;
            pc = vp;
            for (k = 0; k < 64; k++) {
                q.q.v[0].color.r = w->cw[0][j];
                q.q.v[0].color.g = w->cw[1][j];
                q.q.v[0].color.b = w->cw[2][j];
                q.q.v[0].color.a = s->alpha[j];
                q.q.v[1].color.r = w->cw[0][j];
                q.q.v[1].color.g = w->cw[1][j];
                q.q.v[1].color.b = w->cw[2][j];
                q.q.v[1].color.a = s->alpha[j];
                q.q.v[2].color.r = w->cw[3][j];
                q.q.v[2].color.g = w->cw[4][j];
                q.q.v[2].color.b = w->cw[5][j];
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = w->cw[3][j];
                q.q.v[3].color.g = w->cw[4][j];
                q.q.v[3].color.b = w->cw[5][j];
                q.q.v[3].color.a = 0;
                fn_800A2768(&s->pts[j][k], host->view, &tmp, &zr[1]);
                cur = tmp;
                b = tmp;
                a = vp;
                fx_strip_quad(out, a, b, zr, wa, wb);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                fn_800A0BE4(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
            }
        }
    }
}
