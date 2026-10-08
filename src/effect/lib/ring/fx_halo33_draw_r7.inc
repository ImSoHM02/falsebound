/* Retargeted from fx_halo33_draw (same code at other offsets and constants). */
/*
 * Draws the halo of fx_halo33_place while its progress (0x7F0) is in (0, 0x4000): the halo centre is moved to
 * view space and a band of 32 quads between the two circles is drawn, from nothing on the outer circle to
 * colour 1 (with the halo alpha) on the inner. The depth is biased by 1.
 */
typedef struct FxWaveHost230_fxhalo33drawr7 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxhalo33drawr7;

typedef struct FxHalo33DrawWork_fxhalo33drawr7 {
    /* 0x000 */ u8 pad0[0x9F8];
    /* 0x9F8 */ u8 c1[3];
    /* 0x9FB */ u8 c2[3];
    /* 0x9FE */ u8 pad9FE[0x6];
    /* 0xA04 */ s32 prog;
} FxHalo33DrawWork_fxhalo33drawr7;

typedef struct FxHalo33Scratch_fxhalo33drawr7 {
    /* 0x000 */ u8 pad0[0x5F5C];
    /* 0x5F5C */ Vec cen;
    /* 0x5F68 */ f32 xo[33];
    /* 0x5FEC */ f32 xi[33];
    /* 0x6070 */ f32 yo[33];
    /* 0x60F4 */ f32 yi[33];
    /* 0x6178 */ u8 alpha;
} FxHalo33Scratch_fxhalo33drawr7;

static void fx_halo33_draw_r7(FxWaveHost230_fxhalo33drawr7* host, FxHalo33DrawWork_fxhalo33drawr7* w, FxHalo33Scratch_fxhalo33drawr7* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    s32 m;
    s32 k;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x58;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    if (w->prog > 0 && w->prog < 0x4000) {
        fn_800A2768(&s->cen, host->view, &vp, &depth);
        for (m = 0; m < 1; m++) {
            if (m == 0) {
                q.v[0].color.r = w->c2[0];
                q.v[0].color.g = w->c2[1];
                q.v[0].color.b = w->c2[2];
                q.v[0].color.a = 0;
                q.v[1].color.r = w->c2[0];
                q.v[1].color.g = w->c2[1];
                q.v[1].color.b = w->c2[2];
                q.v[1].color.a = 0;
                q.v[2].color.r = w->c1[0];
                q.v[2].color.g = w->c1[1];
                q.v[2].color.b = w->c1[2];
                q.v[2].color.a = s->alpha;
                q.v[3].color.r = w->c1[0];
                q.v[3].color.g = w->c1[1];
                q.v[3].color.b = w->c1[2];
                q.v[3].color.a = s->alpha;
            } else {
                q.v[0].color.r = w->c1[0];
                q.v[0].color.g = w->c1[1];
                q.v[0].color.b = w->c1[2];
                q.v[0].color.a = s->alpha;
                q.v[1].color.r = w->c1[0];
                q.v[1].color.g = w->c1[1];
                q.v[1].color.b = w->c1[2];
                q.v[1].color.a = s->alpha;
                q.v[2].color.r = w->c2[0];
                q.v[2].color.g = w->c2[1];
                q.v[2].color.b = w->c2[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->c2[0];
                q.v[3].color.g = w->c2[1];
                q.v[3].color.b = w->c2[2];
                q.v[3].color.a = 0;
            }
        }
        for (k = 0; k < 32; k++) {
            q.v[0].pos = vp;
            q.v[1].pos = vp;
            q.v[2].pos = vp;
            q.v[3].pos = vp;
            q.v[0].pos.x += s->xo[k];
            q.v[0].pos.y += s->yo[k];
            q.v[1].pos.x += s->xo[k + 1];
            q.v[1].pos.y += s->yo[k + 1];
            q.v[2].pos.x += s->xi[k + 1];
            q.v[2].pos.y += s->yi[k + 1];
            q.v[3].pos.x += s->xi[k];
            q.v[3].pos.y += s->yi[k];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth) - 1);
        }
    }
}
