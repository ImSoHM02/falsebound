/*
 * Draws the sphere of fx_sphere13_place (z299, z257; fn_50_304C): 12 x 12 textured quads, each drawn twice (two bands
 * of the texture with the two colour sets, the second band shifted by 4 texels and scrolling the other way). The
 * texture window scrolls with the frame (frame modulo the window size).
 */
typedef struct FxSphere13DrawWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x3C - 0x8];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x124 - 0x40];
    /* 0x124 */ u8 cr[2];
    /* 0x126 */ u8 cg[2];
    /* 0x128 */ u8 cb[2];
    /* 0x12A */ u8 ca[2];
    /* 0x12C */ s32 blend;
    /* 0x130 */ s16 tw;
    /* 0x132 */ s16 th;
    /* 0x134 */ s16 u0;
    /* 0x136 */ s16 v0;
    /* 0x138 */ s16 du;
    /* 0x13A */ s16 dv;
} FxSphere13DrawWork;

typedef struct FxSphere13DrawScratch {
    /* 0x000 */ u8 pad0[0xBC0];
    /* 0xBC0 */ Vec pts[13][13];
    /* 0x13AC */ u8 pad13AC[0x13E0 - 0x13AC];
    /* 0x13E0 */ u8 alpha[2];
} FxSphere13DrawScratch;

static void fx_sphere13_draw(FxWaveHost230* host, FxSphere13DrawWork* w, FxSphere13DrawScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s16 v0 = w->v0;
    s16 du = w->du;
    s16 dv = w->dv;
    s32 fm;
    s32 fw;
    s32 blend;
    s32 i;
    s32 c;
    s32 j;
    s16 vv;
    s16 a;
    s16 b;
    s16 uu;
    s32 e;
    s32 g;

    ot = fn_800A1998();
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    fm = FX_MOD(w->frame, w->th);
    vv = v0 - fm;
    prim_set_mtx(&q.q.hdr, 1);
    fw = FX_MOD(w->frame, w->tw);
    blend = w->blend;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.q.hdr, blend);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 12; i++) {
        for (c = 0; c < 12; c++) {
            pts[0] = s->pts[i][c];
            pts[1] = s->pts[i][c + 1];
            pts[2] = s->pts[i + 1][c + 1];
            pts[3] = s->pts[i + 1][c];
            math_prim_to_view(pts, host->view, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                q.q.v[0].color.r = w->cr[j];
                q.q.v[0].color.g = w->cg[j];
                q.q.v[0].color.b = w->cb[j];
                q.q.v[0].color.a = s->alpha[j];
                q.q.v[1].color.r = w->cr[j];
                q.q.v[1].color.g = w->cg[j];
                q.q.v[1].color.b = w->cb[j];
                q.q.v[1].color.a = s->alpha[j];
                q.q.v[2].color.r = w->cr[j];
                q.q.v[2].color.g = w->cg[j];
                q.q.v[2].color.b = w->cb[j];
                q.q.v[2].color.a = s->alpha[j];
                q.q.v[3].color.r = w->cr[j];
                q.q.v[3].color.g = w->cg[j];
                q.q.v[3].color.b = w->cb[j];
                q.q.v[3].color.a = s->alpha[j];
                if (j == 0) {
                    b = vv;
                    uu = w->u0 + fw;
                } else {
                    b = vv + 4;
                    uu = w->u0 - fw;
                }
                a = (s16)((c * 0x40) / 12) + uu;
                e = du + a;
                g = b + dv;
                q.q.v[0].uv.u = (f32)a / (f32)w->tw;
                q.q.v[0].uv.v = (f32)b / (f32)w->th;
                q.q.v[1].uv.u = (f32)e / (f32)w->tw;
                q.q.v[1].uv.v = (f32)b / (f32)w->th;
                q.q.v[2].uv.u = (f32)e / (f32)w->tw;
                q.q.v[2].uv.v = (f32)g / (f32)w->th;
                q.q.v[3].uv.u = (f32)a / (f32)w->tw;
                q.q.v[3].uv.v = (f32)g / (f32)w->th;
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        vv += dv;
    }
}
