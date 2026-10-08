/*
 * Draws the 32 strands of the b008 family's closing effect: every strand is 9 points (eight textured strips), the
 * strip widths taper to zero at both ends (width wd in between), the strand colour is the work colour with the
 * strand's own alpha, the texture runs 32 texels down each strip.
 */
typedef struct FxStrands32DrawWork {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x644 - 0xC];
    /* 0x644 */ Mtx view;
    /* 0x674 */ u8 pad674[0x79C - 0x674];
    /* 0x79C */ f32 wd;
    /* 0x7A0 */ u8 col[3];
} FxStrands32DrawWork;

typedef struct FxStrands32Scratch {
    /* 0x0000 */ u8 pad0[0x4C3C];
    /* 0x4C3C */ Vec pts[32][9];
    /* 0x5E3C */ u8 alpha[32];
} FxStrands32Scratch;

static void fx_strands32_draw(void* unused, FxStrands32DrawWork* w, FxStrands32Scratch* s)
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
    for (i = 0; i < 32; i++) {
        q.color.r = w->col[0];
        q.color.g = w->col[1];
        q.color.b = w->col[2];
        q.color.a = s->alpha[i];
        for (k = 0; k < 8; k++) {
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
            fn_800A2768(&s->pts[i][k], w->view, &tmp, &zr[0]);
            pc = tmp;
            fn_800A2768(&s->pts[i][k + 1], w->view, &tmp, &zr[1]);
            cur = tmp;
            if (k == 0) {
                fx_strip_quad(out, pc, cur, zr, 0.0f, w->wd);
            } else if (k + 1 == 8) {
                fx_strip_quad(out, pc, cur, zr, w->wd, 0.0f);
            } else {
                fx_strip_quad(out, pc, cur, zr, w->wd, w->wd);
            }
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
