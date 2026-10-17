/* Retargeted from fx_fnline_draw (same code at other offsets and constants). */
/*
 * Draws the guide line of a funnel (fx_funnel_line placed the nine points): the points are moved to view space,
 * and every segment is drawn as four bands (fx_ribbon_quads; width kE0, 1.05-fold factor k5C on odd frames,
 * outer band factor kE4) in two colours; the depth of a segment is the larger of its two end depths.
 */
typedef struct FxFnLineDrawWork_fxfnlinedrawn1 {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x8];
    /* 0x05C */ f32 k5c;
    /* 0x060 */ u8 pad60[0xA0];
    /* 0x100 */ f32 ke0;
    /* 0x104 */ f32 ke4;
    /* 0x108 */ u8 pad108[0xC];
    /* 0x114 */ u8 cl1[4];
    /* 0x118 */ u8 cl2[4];
} FxFnLineDrawWork_fxfnlinedrawn1;

typedef struct FxFnLineScratch_fxfnlinedrawn1 {
    /* 0x000 */ u8 pad0[0x1338];
    /* 0x1338 */ Vec pt[9];
} FxFnLineScratch_fxfnlinedrawn1;

static void fx_fnline_draw_n1(FxWaveHost230* host, FxFnLineDrawWork_fxfnlinedrawn1* w, FxFnLineScratch_fxfnlinedrawn1* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxLineOut out;
    f32 depth[8];
    f32 dp[2];
    f32 d;
    FxProjSlot vpx;
    Vec pa;
    Vec pb;
    f32 wl;
    s32 i;
    s32 m;
    GfxOT* ot;

    ot = fn_800A1998();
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
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        math_world_to_view(&s->pt[i], host->view, &vpx.pos, &depth[i]);
    }
    for (i = 0; i < 8; i++) {
        wl = w->ke0;
        if (w->frame % 2 != 0) {
            wl *= w->k5c;
        }
        dp[0] = depth[i];
        dp[1] = depth[i + 1];
        pb = s->pt[i + 1];
        pa = s->pt[i];
        fx_ribbon_quads(out.v, &pa, &pb, dp, wl, wl, w->ke4);
        for (m = 0; m < 4; m++) {
            if (m < 2) {
                if (m >= 0) {
                    q.v[0].color.r = w->cl2[0];
                    q.v[0].color.g = w->cl2[1];
                    q.v[0].color.b = w->cl2[2];
                    q.v[0].color.a = w->cl2[3];
                    q.v[1].color.r = w->cl1[0];
                    q.v[1].color.g = w->cl1[1];
                    q.v[1].color.b = w->cl1[2];
                    q.v[1].color.a = w->cl1[3];
                    q.v[2].color.r = w->cl1[0];
                    q.v[2].color.g = w->cl1[1];
                    q.v[2].color.b = w->cl1[2];
                    q.v[2].color.a = w->cl1[3];
                    q.v[3].color.r = w->cl2[0];
                    q.v[3].color.g = w->cl2[1];
                    q.v[3].color.b = w->cl2[2];
                    q.v[3].color.a = w->cl2[3];
                }
            } else if (m < 4) {
                q.v[0].color.r = 0;
                q.v[0].color.g = 0;
                q.v[0].color.b = 0;
                q.v[0].color.a = 0;
                q.v[1].color.r = w->cl2[0];
                q.v[1].color.g = w->cl2[1];
                q.v[1].color.b = w->cl2[2];
                q.v[1].color.a = w->cl2[3];
                q.v[2].color.r = w->cl2[0];
                q.v[2].color.g = w->cl2[1];
                q.v[2].color.b = w->cl2[2];
                q.v[2].color.a = w->cl2[3];
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
            }
            q.v[0].pos = out.v[m * 4];
            q.v[1].pos = out.v[m * 4 + 1];
            q.v[2].pos = out.v[m * 4 + 2];
            q.v[3].pos = out.v[m * 4 + 3];
            d = depth[i];
            if (d < depth[i + 1]) {
                d = depth[i + 1];
            }
            dp[0] = d;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * d));
        }
    }
}
