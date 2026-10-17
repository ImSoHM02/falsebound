/*
 * Draws the disc of the support aura (z261, fn_41_17C0): the four bands between the five rings of fx_sup_disc_place,
 * 16 quads each, coloured from the disc's two colours at the scratch alpha values: the outer band fades from colour 2
 * to nothing outwards, then colour 2 to colour 1, colour 1 to colour 2, and the inner band colour 2 to nothing.
 */
static void fx_sup_disc_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    FxQuadCP q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s32 j;
    s32 k;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;

    ot = fn_800A1998();
    q.hdr.flags = 0x86;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x58;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, w->blend);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 4; j++) {
        r0 = FX_DIV(w->dc0[0] * s->da[0], w->dc0[3]);
        g0 = FX_DIV(w->dc0[1] * s->da[0], w->dc0[3]);
        b0 = FX_DIV(w->dc0[2] * s->da[0], w->dc0[3]);
        r1 = FX_DIV(w->dc1[0] * s->da[1], w->dc1[3]);
        g1 = FX_DIV(w->dc1[1] * s->da[1], w->dc1[3]);
        b1 = FX_DIV(w->dc1[2] * s->da[1], w->dc1[3]);
        if (j == 0) {
            q.v[0].color.r = r1;
            q.v[0].color.g = g1;
            q.v[0].color.b = b1;
            q.v[0].color.a = 0;
            q.v[1].color.r = r1;
            q.v[1].color.g = g1;
            q.v[1].color.b = b1;
            q.v[1].color.a = 0;
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = s->da[1];
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = s->da[1];
        } else if (j == 1) {
            q.v[0].color.r = r1;
            q.v[0].color.g = g1;
            q.v[0].color.b = b1;
            q.v[0].color.a = s->da[1];
            q.v[1].color.r = r1;
            q.v[1].color.g = g1;
            q.v[1].color.b = b1;
            q.v[1].color.a = s->da[1];
            q.v[2].color.r = r0;
            q.v[2].color.g = g0;
            q.v[2].color.b = b0;
            q.v[2].color.a = s->da[0];
            q.v[3].color.r = r0;
            q.v[3].color.g = g0;
            q.v[3].color.b = b0;
            q.v[3].color.a = s->da[0];
        } else if (j == 2) {
            q.v[0].color.r = r0;
            q.v[0].color.g = g0;
            q.v[0].color.b = b0;
            q.v[0].color.a = s->da[0];
            q.v[1].color.r = r0;
            q.v[1].color.g = g0;
            q.v[1].color.b = b0;
            q.v[1].color.a = s->da[0];
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = s->da[1];
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = s->da[1];
        } else {
            q.v[0].color.r = r1;
            q.v[0].color.g = g1;
            q.v[0].color.b = b1;
            q.v[0].color.a = s->da[1];
            q.v[1].color.r = r1;
            q.v[1].color.g = g1;
            q.v[1].color.b = b1;
            q.v[1].color.a = s->da[1];
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = 0;
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = 0;
        }
        for (k = 0; k < 16; k++) {
            pts[0] = s->disc[j][k];
            pts[1] = s->disc[j][k + 1];
            pts[2] = s->disc[j + 1][k + 1];
            pts[3] = s->disc[j + 1][k];
            math_prim_to_view(pts, ctl->full, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
