/*
 * Draws the rising rings of the support aura (z261, fn_41_1CAC): every ring whose progress is inside (0, 0x4000) as two
 * bands of 16 quads between its three circles, colour 2 at the edges and colour 1 in the middle (scratch alpha values).
 */
static void fx_sup_rings_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    FxQuadCP q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 k;
    u8 col0_r;
    u8 col0_g;
    u8 col0_b;
    u8 col1_r;
    u8 col1_g;
    u8 col1_b;

    ot = gfx_get_ot();
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, w->blend);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        if (w->rprog[i] > 0 && w->rprog[i] < 0x4000) {
            for (j = 0; j < 2; j++) {
                col0_r = FX_DIV(w->rc0[0] * s->ra[0], w->rc0[3]);
                col0_g = FX_DIV(w->rc0[1] * s->ra[0], w->rc0[3]);
                col0_b = FX_DIV(w->rc0[2] * s->ra[0], w->rc0[3]);
                col1_r = FX_DIV(w->rc1[0] * s->ra[1], w->rc1[3]);
                col1_g = FX_DIV(w->rc1[1] * s->ra[1], w->rc1[3]);
                col1_b = FX_DIV(w->rc1[2] * s->ra[1], w->rc1[3]);
                if (j == 0) {
                    q.v[0].color.r = col1_r;
                    q.v[0].color.g = col1_g;
                    q.v[0].color.b = col1_b;
                    q.v[0].color.a = s->ra[1];
                    q.v[1].color.r = col1_r;
                    q.v[1].color.g = col1_g;
                    q.v[1].color.b = col1_b;
                    q.v[1].color.a = s->ra[1];
                    q.v[2].color.r = col0_r;
                    q.v[2].color.g = col0_g;
                    q.v[2].color.b = col0_b;
                    q.v[2].color.a = s->ra[0];
                    q.v[3].color.r = col0_r;
                    q.v[3].color.g = col0_g;
                    q.v[3].color.b = col0_b;
                    q.v[3].color.a = s->ra[0];
                } else {
                    q.v[0].color.r = col0_r;
                    q.v[0].color.g = col0_g;
                    q.v[0].color.b = col0_b;
                    q.v[0].color.a = s->ra[0];
                    q.v[1].color.r = col0_r;
                    q.v[1].color.g = col0_g;
                    q.v[1].color.b = col0_b;
                    q.v[1].color.a = s->ra[0];
                    q.v[2].color.r = col1_r;
                    q.v[2].color.g = col1_g;
                    q.v[2].color.b = col1_b;
                    q.v[2].color.a = s->ra[1];
                    q.v[3].color.r = col1_r;
                    q.v[3].color.g = col1_g;
                    q.v[3].color.b = col1_b;
                    q.v[3].color.a = s->ra[1];
                }
                for (k = 0; k < 16; k++) {
                    pts[0] = s->rings[i][j][k];
                    pts[1] = s->rings[i][j][k + 1];
                    pts[2] = s->rings[i][j + 1][k + 1];
                    pts[3] = s->rings[i][j + 1][k];
                    math_prim_to_view(pts, ctl->full, &q.hdr, &depth);
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}
