/* Retargeted from fx_rite_u_draw (same code at other offsets and constants). */
/*
 * Draws the nine stacked rings of the rite (fx_rite_u_place): 8 x 16 textured quads between neighbouring
 * rings, scrolled with the frame counter, coloured from colour 1 on the lower ring to colour 2 on the upper
 * ring; every quad is drawn twice, the second time with the texture mirrored.
 */
typedef struct FxWaveHost_fxriteudrawr1 {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ Mtx view;
} FxWaveHost_fxriteudrawr1;

typedef struct FxRiteWork_fxriteudrawr1 {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x1C];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x20];
    /* 0x044 */ s16 su;
    /* 0x046 */ u8 pad46[0x2];
    /* 0x048 */ s16 tw;
    /* 0x04A */ u8 pad4A[0x8];
    /* 0x052 */ s16 sv;
    /* 0x054 */ u8 pad54[0x2];
    /* 0x056 */ s16 th;
    /* 0x058 */ s16 du;
    /* 0x05A */ s16 dv;
    /* 0x05C */ u8 cu1[4];
    /* 0x060 */ u8 cu2[4];
} FxRiteWork_fxriteudrawr1;

typedef struct FxRiteScratch_fxriteudrawr1 {
    /* 0x000 */ u8 pad0[0x1C4C];
    /* 0x1C4C */ Vec ring_u[9][17];
} FxRiteScratch_fxriteudrawr1;

static void fx_rite_u_draw_r1(FxWaveHost_fxriteudrawr1* host, FxRiteWork_fxriteudrawr1* w, FxRiteScratch_fxriteudrawr1* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s32 j;
    s32 k;
    s32 tsu;
    s32 tsv;
    s32 fr;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 g;

    fr = w->frame;
    ot = fn_800A1998();
    tsu = w->su * fr;
    tsv = w->sv * fr;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    fn_8009FAD4(&q.q.hdr, 1);
    fn_8009F914(&q.q.hdr, w->tex0, 0);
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
    q.q.v[0].color.r = w->cu1[0];
    q.q.v[0].color.g = w->cu1[1];
    q.q.v[0].color.b = w->cu1[2];
    q.q.v[0].color.a = w->cu1[3];
    q.q.v[1].color.r = w->cu1[0];
    q.q.v[1].color.g = w->cu1[1];
    q.q.v[1].color.b = w->cu1[2];
    q.q.v[1].color.a = w->cu1[3];
    q.q.v[2].color.r = w->cu2[0];
    q.q.v[2].color.g = w->cu2[1];
    q.q.v[2].color.b = w->cu2[2];
    q.q.v[2].color.a = w->cu2[3];
    q.q.v[3].color.r = w->cu2[0];
    q.q.v[3].color.g = w->cu2[1];
    q.q.v[3].color.b = w->cu2[2];
    q.q.v[3].color.a = w->cu2[3];
    for (j = 0; j < 8; j++) {
        c = j * w->dv - tsv;
        d = c + w->dv;
        e = (j + 1) * w->dv - tsv;
        g = e + w->dv;
        for (k = 0; k < 16; k++) {
            a = tsu + k * w->du;
            b = a + w->du;
            q.q.v[0].uv.u = (f32)a / (f32)w->tw;
            q.q.v[0].uv.v = (f32)c / (f32)w->th;
            q.q.v[1].uv.u = (f32)b / (f32)w->tw;
            q.q.v[1].uv.v = (f32)c / (f32)w->th;
            q.q.v[2].uv.u = (f32)b / (f32)w->tw;
            q.q.v[2].uv.v = (f32)d / (f32)w->th;
            q.q.v[3].uv.u = (f32)a / (f32)w->tw;
            q.q.v[3].uv.v = (f32)d / (f32)w->th;
            pts[0] = s->ring_u[j][k];
            pts[1] = s->ring_u[j][k + 1];
            pts[2] = s->ring_u[j + 1][k + 1];
            pts[3] = s->ring_u[j + 1][k];
            fn_800A2598(pts, host->view, &q.q.hdr, &depth);
            fn_800A0BE4(&q.q.hdr, ot, (u32)(4.0f * depth));
            a = k * w->du - tsu;
            b = a + w->du;
            q.q.v[0].uv.u = (f32)a / (f32)w->tw;
            q.q.v[0].uv.v = (f32)e / (f32)w->th;
            q.q.v[1].uv.u = (f32)b / (f32)w->tw;
            q.q.v[1].uv.v = (f32)e / (f32)w->th;
            q.q.v[2].uv.u = (f32)b / (f32)w->tw;
            q.q.v[2].uv.v = (f32)g / (f32)w->th;
            q.q.v[3].uv.u = (f32)a / (f32)w->tw;
            q.q.v[3].uv.v = (f32)g / (f32)w->th;
            fn_800A0BE4(&q.q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
