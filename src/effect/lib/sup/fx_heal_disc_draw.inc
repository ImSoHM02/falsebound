/*
 * Draws the disc of the healing aura (z273, fn_46_15E8): the four bands between the five rings of fx_heal_disc_place,
 * 32 quads each, in the disc's two colours (unscaled) with the scratch alpha values: colour 2 fading to nothing at the
 * outer edge, colour 2 to colour 1, colour 1 to colour 2, colour 2 fading to nothing at the inner edge.
 */
static void fx_heal_disc_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    FxQuadCP q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s32 j;
    s32 k;

    ot = gfx_get_ot();
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 4; j++) {
        if (j == 0) {
            q.v[0].color.r = w->dc1[0];
            q.v[0].color.g = w->dc1[1];
            q.v[0].color.b = w->dc1[2];
            q.v[0].color.a = 0;
            q.v[1].color.r = w->dc1[0];
            q.v[1].color.g = w->dc1[1];
            q.v[1].color.b = w->dc1[2];
            q.v[1].color.a = 0;
            q.v[2].color.r = w->dc1[0];
            q.v[2].color.g = w->dc1[1];
            q.v[2].color.b = w->dc1[2];
            q.v[2].color.a = s->da[1];
            q.v[3].color.r = w->dc1[0];
            q.v[3].color.g = w->dc1[1];
            q.v[3].color.b = w->dc1[2];
            q.v[3].color.a = s->da[1];
        } else if (j == 1) {
            q.v[0].color.r = w->dc1[0];
            q.v[0].color.g = w->dc1[1];
            q.v[0].color.b = w->dc1[2];
            q.v[0].color.a = s->da[1];
            q.v[1].color.r = w->dc1[0];
            q.v[1].color.g = w->dc1[1];
            q.v[1].color.b = w->dc1[2];
            q.v[1].color.a = s->da[1];
            q.v[2].color.r = w->dc0[0];
            q.v[2].color.g = w->dc0[1];
            q.v[2].color.b = w->dc0[2];
            q.v[2].color.a = s->da[0];
            q.v[3].color.r = w->dc0[0];
            q.v[3].color.g = w->dc0[1];
            q.v[3].color.b = w->dc0[2];
            q.v[3].color.a = s->da[0];
        } else if (j == 2) {
            q.v[0].color.r = w->dc0[0];
            q.v[0].color.g = w->dc0[1];
            q.v[0].color.b = w->dc0[2];
            q.v[0].color.a = s->da[0];
            q.v[1].color.r = w->dc0[0];
            q.v[1].color.g = w->dc0[1];
            q.v[1].color.b = w->dc0[2];
            q.v[1].color.a = s->da[0];
            q.v[2].color.r = w->dc1[0];
            q.v[2].color.g = w->dc1[1];
            q.v[2].color.b = w->dc1[2];
            q.v[2].color.a = s->da[1];
            q.v[3].color.r = w->dc1[0];
            q.v[3].color.g = w->dc1[1];
            q.v[3].color.b = w->dc1[2];
            q.v[3].color.a = s->da[1];
        } else {
            q.v[0].color.r = w->dc1[0];
            q.v[0].color.g = w->dc1[1];
            q.v[0].color.b = w->dc1[2];
            q.v[0].color.a = s->da[1];
            q.v[1].color.r = w->dc1[0];
            q.v[1].color.g = w->dc1[1];
            q.v[1].color.b = w->dc1[2];
            q.v[1].color.a = s->da[1];
            q.v[2].color.r = w->dc1[0];
            q.v[2].color.g = w->dc1[1];
            q.v[2].color.b = w->dc1[2];
            q.v[2].color.a = 0;
            q.v[3].color.r = w->dc1[0];
            q.v[3].color.g = w->dc1[1];
            q.v[3].color.b = w->dc1[2];
            q.v[3].color.a = 0;
        }
        for (k = 0; k < 32; k++) {
            pts[0] = s->disc[j][k];
            pts[1] = s->disc[j][k + 1];
            pts[2] = s->disc[j + 1][k + 1];
            pts[3] = s->disc[j + 1][k];
            math_prim_to_view(pts, ctl->full, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
