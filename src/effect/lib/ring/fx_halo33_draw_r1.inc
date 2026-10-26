/* Retargeted from fx_halo33_draw (same code at other offsets and constants). */
/*
 * Draws the halo of fx_halo33_place while its progress (0x7F0) is in (0, 0x4000): the halo centre is moved to
 * view space and a band of 32 quads between the two circles is drawn, from nothing on the outer circle to
 * colour 1 (with the halo alpha) on the inner. The depth is biased by 1.
 */
typedef struct FxHalo33DrawWork_fxhalo33drawr1 {
    /* 0x000 */ u8 pad0[0xEA0];
    /* 0xEA0 */ u8 c1[3];
    /* 0xEA3 */ u8 c2[3];
    /* 0xEA6 */ u8 padEA6[0x6];
    /* 0xEAC */ s32 prog;
} FxHalo33DrawWork_fxhalo33drawr1;

typedef struct FxHalo33Scratch_fxhalo33drawr1 {
    /* 0x000 */ u8 pad0[0x41A4];
    /* 0x41A4 */ Vec cen;
    /* 0x41B0 */ f32 x[2][33]; /* [0] outer circle, [1] inner circle */
    /* 0x42B8 */ f32 y[2][33];
    /* 0x43C0 */ u8 alpha;
} FxHalo33Scratch_fxhalo33drawr1;

static void fx_halo33_draw_r1(FxWaveHost230* host, FxHalo33DrawWork_fxhalo33drawr1* w, FxHalo33Scratch_fxhalo33drawr1* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot vpx;
    f32 depth;
    Vec* vp;
    s32 m;
    s32 k;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    vp = &vpx.pos;
    if (w->prog > 0 && w->prog < 0x4000) {
        math_world_to_view(&s->cen, host->view, vp, &depth);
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
            for (k = 0; k < 32; k++) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[0].pos.x += s->x[m][k];
                q.v[0].pos.y += s->y[m][k];
                q.v[1].pos.x += s->x[m][k + 1];
                q.v[1].pos.y += s->y[m][k + 1];
                q.v[2].pos.x += s->x[m + 1][k + 1];
                q.v[2].pos.y += s->y[m + 1][k + 1];
                q.v[3].pos.x += s->x[m + 1][k];
                q.v[3].pos.y += s->y[m + 1][k];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
            }
        }
    }
}
