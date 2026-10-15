/* Retargeted from fx_fnline_draw (same code at other offsets and constants). */
/*
 * Draws the guide line of a funnel (fx_funnel_line placed the nine points): the points are moved to view space,
 * and every segment is drawn as four bands (fx_ribbon_quads; width kE0, 1.05-fold factor k5C on odd frames,
 * outer band factor kE4) in two colours; the depth of a segment is the larger of its two end depths.
 */
typedef struct FxFnLineDrawWork_fxfnlinedrawn4 {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x8];
    /* 0x05C */ f32 k5c;
    /* 0x060 */ u8 pad60[0xAC];
    /* 0x10C */ f32 ke0;
    /* 0x110 */ f32 ke4;
    /* 0x114 */ u8 pad114[0xC];
    /* 0x120 */ u8 cl1[4];
    /* 0x124 */ u8 cl2[4];
} FxFnLineDrawWork_fxfnlinedrawn4;

static void fx_fnline_draw_n4(FxWaveHost230* host, FxFnLineDrawWork_fxfnlinedrawn4* w, FxFnLineScratch* s)
{
    FxQuadCP q;
    FxLineOut out;
    f32 depth[9]; /* the projection loop fills 8; depth[8] is read uninitialised for the last segment (as in the original) */
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 dp[2];
    Vec pa;
    Vec pb;
    f32 wl;
    s32 i;
    s32 m;
    GfxOT* ot;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    fn_8009FAD4(&dead.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        fn_800A2768(&s->pt[i], host->view, &dead.pos, &depth[i]);
    }
#ifdef TARGET_PC
    depth[8] = depth[7]; /* PC: the console reads stack garbage here (only a sort key of the last segment) */
#endif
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
            switch (m) {
            case 0:
            case 1:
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
                break;
            case 2:
            case 3:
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
                break;
            }
            q.v[0].pos = out.v[m * 4];
            q.v[1].pos = out.v[m * 4 + 1];
            q.v[2].pos = out.v[m * 4 + 2];
            q.v[3].pos = out.v[m * 4 + 3];
            dp[0] = (depth[i] < depth[i + 1]) ? depth[i + 1] : depth[i];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * dp[0]));
        }
    }
}
