/* Retargeted from fx_fnband_draw (same code at other offsets and constants). */
/*
 * Draws the mesh of a funnel (fx_funnel_mesh placed the 9 x 9 grid) as 8 x 8 textured quads, scrolled with the
 * frame counter, coloured from colour 1 (row above) to colour 2; every quad is drawn twice, the second time with
 * the texture mirrored. The view matrix is the one kept in the work area (+0x14); the depth[0] is pushed back by 10.
 */
typedef struct FxFnBandDrawWork_fxfnbanddrawn1 {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0xC];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x94];
    /* 0x0E8 */ s16 su;
    /* 0x0EA */ s16 sv;
    /* 0x0EC */ s16 tw;
    /* 0x0EE */ s16 th;
    /* 0x0F0 */ s16 du;
    /* 0x0F2 */ s16 dv;
    /* 0x0F4 */ u8 c1[4];
    /* 0x0F8 */ u8 c2[4];
} FxFnBandDrawWork_fxfnbanddrawn1;

typedef struct FxFnScratch_fxfnbanddrawn1 {
    /* 0x000 */ u8 pad0[0xF6C];
    /* 0xF6C */ Vec grid[9][9];
} FxFnScratch_fxfnbanddrawn1;

static void fx_fnband_draw_n1(void* unused, FxFnBandDrawWork_fxfnbanddrawn1* w, FxFnScratch_fxfnbanddrawn1* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s32 fr;
    s16 a;
    s16 b;
    s16 c;
    s32 d;
    s16 e;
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
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex0, 0);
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
    q.q.v[0].color.r = w->c1[0];
    q.q.v[0].color.g = w->c1[1];
    q.q.v[0].color.b = w->c1[2];
    q.q.v[0].color.a = w->c1[3];
    q.q.v[1].color.r = w->c1[0];
    q.q.v[1].color.g = w->c1[1];
    q.q.v[1].color.b = w->c1[2];
    q.q.v[1].color.a = w->c1[3];
    q.q.v[2].color.r = w->c2[0];
    q.q.v[2].color.g = w->c2[1];
    q.q.v[2].color.b = w->c2[2];
    q.q.v[2].color.a = w->c2[3];
    q.q.v[3].color.r = w->c2[0];
    q.q.v[3].color.g = w->c2[1];
    q.q.v[3].color.b = w->c2[2];
    q.q.v[3].color.a = w->c2[3];
    for (j = 0; j < 8; j++) {
        c = j * w->dv - tsv;
        d = c + w->dv;
        e = (j + 1) * w->dv - tsv;
        g = e + w->dv;
        for (k = 0; k < 8; k++) {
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
            pts[0] = s->grid[j][k];
            pts[1] = s->grid[j][k + 1];
            pts[2] = s->grid[j + 1][k + 1];
            pts[3] = s->grid[j + 1][k];
            math_prim_to_view(pts, w->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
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
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
