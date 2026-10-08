/* Retargeted from fx_swirl_c_draw (same code at other offsets and constants). */
/*
 * Draws the points of the 16 C rings of the swirl whose progress is in (0, 0x4000): like ring B, but the
 * colour is the ring colour C with the ring's own alpha and only quads farther than zmin are drawn.
 */
typedef struct FxWaveHost_fxswirlcdrawr1 {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ Mtx view;
} FxWaveHost_fxswirlcdrawr1;

typedef struct FxSwirlWork_fxswirlcdrawr1 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x28];
    /* 0x034 */ f32 zmin;
    /* 0x038 */ u8 pad38[0xE4];
    /* 0x11C */ s32 progC[16];
    /* 0x15C */ u8 pad15C[0x68];
    /* 0x1C4 */ u8 colC[3];
} FxSwirlWork_fxswirlcdrawr1;

typedef struct FxSwirlScratch_fxswirlcdrawr1 {
    /* 0x000 */ u8 pad0[0x34F0];
    /* 0x34F0 */ Vec ringC[16][16];
    /* 0x40F0 */ f32 sizeC[16][16];
    /* 0x44F0 */ u8 alphaC[16];
} FxSwirlScratch_fxswirlcdrawr1;

static void fx_swirl_c_draw_r1(FxWaveHost_fxswirlcdrawr1* host, FxSwirlWork_fxswirlcdrawr1* w, FxSwirlScratch_fxswirlcdrawr1* s)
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
    for (j = 0; j < 16; j++) {
        if (w->progC[j] > 0 && w->progC[j] < 0x4000) {
            q.color.r = w->colC[0];
            q.color.g = w->colC[1];
            q.color.b = w->colC[2];
            q.color.a = s->alphaC[j];
            for (k = 0; k < 16; k++) {
                q.v[0].uv.v = 0.0f;
                q.v[1].uv.v = 0.0f;
                q.v[2].uv.v = 1.0f;
                q.v[3].uv.v = 1.0f;
                r = (((7 + j + 7 + k) % 3) << 5) + 0x20;
                u0 = (f32)r * 0.0078125f;
                u1 = (f32)(r + 0x20) * 0.0078125f;
                q.v[0].uv.u = u0;
                q.v[1].uv.u = u1;
                q.v[2].uv.u = u1;
                q.v[3].uv.u = u0;
                a = (k % 3) * 0x850 + (7 + j + 7 + k) * 0x4850;
                fn_800A2768(&s->ringC[j][k], host->view, &vp, &depth);
                sz = s->sizeC[j][k];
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
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}
