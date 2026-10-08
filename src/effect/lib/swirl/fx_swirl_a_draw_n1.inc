/* Retargeted from fx_swirl_a_draw (same code at other offsets and constants). */
/*
 * Draws the points of the swirl's two A rings (one while the phase is 0 or less): 48 textured squares per
 * ring for the points whose progress is in (0, 0x4000), like ring C but with the colour A; only quads farther
 * than zmin are drawn, their depth shifted by zoffA.
 */
typedef struct FxSwirlWork_fxswirladrawn1 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x28];
    /* 0x034 */ f32 zmin;
    /* 0x038 */ u8 pad38[0xC];
    /* 0x044 */ s32 phase;
    /* 0x048 */ u8 pad48[0x180];
    /* 0x1C8 */ f32 zoffA;
    /* 0x1CC */ s32 progA[48];
    /* 0x28C */ u8 pad28C[0x28];
    /* 0x2B4 */ u8 colA[4];
} FxSwirlWork_fxswirladrawn1;

typedef struct FxSwirlScratch_fxswirladrawn1 {
    /* 0x000 */ u8 pad0[0x4500];
    /* 0x4500 */ Vec ringA[2][48];
    /* 0x4980 */ f32 sizeA[2][48];
} FxSwirlScratch_fxswirladrawn1;

static void fx_swirl_a_draw_n1(FxWaveHost* host, FxSwirlWork_fxswirladrawn1* w, FxSwirlScratch_fxswirladrawn1* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    f32 u0;
    f32 u1;
    s32 j;
    s32 k;
    s32 r;
    s32 a;
    s32 n;

    ot = fn_800A1998();
    n = 2;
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
    q.v[0].uv.u = 0.75f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.75f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    q.color.r = w->colA[0];
    q.color.g = w->colA[1];
    q.color.b = w->colA[2];
    q.color.a = w->colA[3];
    if (w->phase <= 0) {
        n = 1;
    }
    for (j = 0; j < n; j++) {
        for (k = 0; k < 48; k++) {
            if (w->progA[k] > 0 && w->progA[k] < 0x4000) {
                r = (((7 + j + 7 + k) % 3) << 5) + 0x20;
                q.v[0].uv.v = 0.0f;
                q.v[1].uv.v = 0.0f;
                q.v[2].uv.v = 1.0f;
                q.v[3].uv.v = 1.0f;
                u0 = (f32)r * 0.0078125f;
                u1 = (f32)(r + 0x20) * 0.0078125f;
                q.v[0].uv.u = u0;
                q.v[1].uv.u = u1;
                q.v[2].uv.u = u1;
                q.v[3].uv.u = u0;
                a = (k % 3) * 0x850 + (7 + j + 7 + k) * 0x4850;
                fn_800A2768(&s->ringA[j][k], host->view, &vp, &depth);
                sz = s->sizeA[j][k];
                dx = sz * fn_800A99F4(a - 0x2000);
                dy = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp;
                q.v[1].pos = vp;
                q.v[2].pos = vp;
                q.v[3].pos = vp;
                q.v[0].pos.x += dx;
                q.v[0].pos.y += dy;
                q.v[1].pos.x -= dy;
                q.v[1].pos.y += dx;
                q.v[2].pos.x -= dx;
                q.v[2].pos.y -= dy;
                q.v[3].pos.x += dy;
                q.v[3].pos.y -= dx;
                if (w->zmin < depth) {
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * (depth - w->zoffA)));
                }
            }
        }
    }
}
