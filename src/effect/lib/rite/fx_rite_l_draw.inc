/*
 * Draws the guide line of the rite (fx_rite_l_place): the nine points are moved to view space, and every
 * segment is drawn as four bands (fx_ribbon_quads, width wl, outer band factor kl) in two colours: the inner
 * bands in colour 2 fading to colour 1, the outer ones from nothing.
 */
static void fx_rite_l_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxLineOut out;
    f32 depth[9];
    f32 dp[2];
    FxProjSlot vpx;
    Vec pa;
    Vec pb;
    f32 wl;
    s32 i;
    s32 m;
    GfxOT* ot;

    wl = w->wl;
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
        math_world_to_view(&s->line_l[i], host->view, &vpx.pos, &depth[i]);
    }
    if (w->frame % 2 != 0) {
        wl *= 1.05f;
    }
    for (i = 0; i < 8; i++) {
        dp[0] = depth[i];
        dp[1] = depth[i + 1];
        pb = s->line_l[i + 1];
        pa = s->line_l[i];
        fx_ribbon_quads(out.v, &pa, &pb, dp, wl, wl, w->kl);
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * dp[0]));
        }
    }
}
