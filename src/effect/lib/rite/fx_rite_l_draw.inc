/*
 * Draws the guide line of the rite (fx_rite_l_place): the nine points are moved to view space, and every
 * segment is drawn as four bands (fx_ribbon_quads, width wl, outer band factor kl) in two colours: the inner
 * bands in colour 2 fading to colour 1, the outer ones from nothing.
 */
static void fx_rite_l_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s)
{
    FxQuadCP q;
    FxLineOut out;
    f32 depth[9];
    FxPrim1 dead;
    f32 seg_depth[2];
    Vec end_a;
    Vec end_b;
    f32 width;
    s32 i;
    s32 m;
    GfxOT* ot;

    width = w->wl;
    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        math_world_to_view(&s->line_l[i], host->view, &dead.pos, &depth[i]);
    }
    if (w->frame % 2 != 0) {
        width *= 1.05f;
    }
    for (i = 0; i < 8; i++) {
        seg_depth[0] = depth[i];
        seg_depth[1] = depth[i + 1];
        end_b = s->line_l[i + 1];
        end_a = s->line_l[i];
        fx_ribbon_quads(out.v, &end_a, &end_b, seg_depth, width, width, w->kl);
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}
