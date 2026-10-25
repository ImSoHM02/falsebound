/*
 * Draws the band of fx_band32_place: for each of the 32 rings, 16 quads between the lower edge (colour 1 and the
 * ring's lower alpha) and the upper edge (colour 2 and the upper alpha), each drawn twice with the texture scrolled
 * by two pairs of rates times the frame (k15C/k164 for the first pass, k160/k168 for the second, which takes the
 * next row of the texture). The blend mode comes from the work's +0x6C (0: prim_set_blend_mode mode 0, else 1).
 */
typedef struct FxBand32DrawWork {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x60 - 0x4];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 pad64[0x6C - 0x64];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x15C - 0x70];
    /* 0x15C */ f32 sa;
    /* 0x160 */ f32 sd;
    /* 0x164 */ f32 sb;
    /* 0x168 */ f32 sc;
    /* 0x16C */ s16 tw;
    /* 0x16E */ s16 th;
    /* 0x170 */ s16 du;
    /* 0x172 */ s16 dv;
    /* 0x174 */ u8 c1[4];
    /* 0x178 */ u8 c2[4];
} FxBand32DrawWork;

static void fx_band32_draw(FxOrbView* view3d, FxBand32DrawWork* w, FxBand32Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    s16 tsa;
    s16 tsb;
    s16 tsc;
    s16 tsd;
    s16 du;
    s16 dv;
    s16 a;
    s16 b;

    ot = fn_800A1998();
    du = w->du;
    dv = w->dv;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
        q.q.v[0].uv.u = 0.0f;
        q.q.v[0].uv.v = 0.0f;
        q.q.v[1].uv.u = 1.0f;
        q.q.v[1].uv.v = 0.0f;
        q.q.v[2].uv.u = 1.0f;
        q.q.v[2].uv.v = 1.0f;
        q.q.v[3].uv.u = 0.0f;
        q.q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&q.q.hdr, 0);
    } else {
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
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    tsa = w->sa * w->frame;
    tsb = w->sb * w->frame;
    tsc = w->sc * w->frame;
    tsd = w->sd * w->frame;
    for (i = 0; i < 32; i++) {
        q.q.v[0].color.r = w->c1[0];
        q.q.v[0].color.g = w->c1[1];
        q.q.v[0].color.b = w->c1[2];
        q.q.v[0].color.a = s->alpha[i][0];
        q.q.v[1].color.r = w->c1[0];
        q.q.v[1].color.g = w->c1[1];
        q.q.v[1].color.b = w->c1[2];
        q.q.v[1].color.a = s->alpha[i][0];
        q.q.v[2].color.r = w->c2[0];
        q.q.v[2].color.g = w->c2[1];
        q.q.v[2].color.b = w->c2[2];
        q.q.v[2].color.a = s->alpha[i][1];
        q.q.v[3].color.r = w->c2[0];
        q.q.v[3].color.g = w->c2[1];
        q.q.v[3].color.b = w->c2[2];
        q.q.v[3].color.a = s->alpha[i][1];
        for (j = 0; j < 16; j++) {
            b = tsb + i * w->dv;
            a = tsa + j * w->du;
            q.q.v[0].uv.u = (f32)a / (f32)w->tw;
            q.q.v[0].uv.v = (f32)b / (f32)w->th;
            q.q.v[1].uv.u = (f32)(a + du) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)b / (f32)w->th;
            q.q.v[2].uv.u = (f32)(a + du) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(b + dv) / (f32)w->th;
            q.q.v[3].uv.u = (f32)a / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(b + dv) / (f32)w->th;
            pts[0] = s->pts[i][j][0];
            pts[1] = s->pts[i][j + 1][0];
            pts[2] = s->pts[i][j + 1][1];
            pts[3] = s->pts[i][j][1];
            math_prim_to_view(pts, view3d->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            b = tsc + (i + 1) * w->dv;
            a = tsd + j * w->du;
            q.q.v[0].uv.u = (f32)a / (f32)w->tw;
            q.q.v[0].uv.v = (f32)b / (f32)w->th;
            q.q.v[1].uv.u = (f32)(a + du) / (f32)w->tw;
            q.q.v[1].uv.v = (f32)b / (f32)w->th;
            q.q.v[2].uv.u = (f32)(a + du) / (f32)w->tw;
            q.q.v[2].uv.v = (f32)(b + dv) / (f32)w->th;
            q.q.v[3].uv.u = (f32)a / (f32)w->tw;
            q.q.v[3].uv.v = (f32)(b + dv) / (f32)w->th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
