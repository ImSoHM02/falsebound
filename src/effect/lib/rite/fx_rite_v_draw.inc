/*
 * Draws the eight columns of the rite (fx_rite_v_place) whose progress is in (0, 0x4000): between neighbouring
 * rings of a column 16 quads, coloured by the ring pair (the two outer pairs fade towards nothing, the inner
 * ones are colour 1 / colour 2 mixes). The depth is biased by 1.
 */
static void fx_rite_v_draw(FxWaveHost* host, FxRiteWork* w, FxRiteScratch* s)
{
    FxQuadCP q;
    Vec pts[4];
    FxPrim1 dead;
    f32 depth;
    s32 ring;
    s32 band;
    s32 k;
    GfxOT* ot;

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
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (ring = 0; ring < 8; ring++) {
        for (band = 0; band < 5; band++) {
            if (w->prog_v[ring] > 0 && w->prog_v[ring] < 0x4000) {
                if (band == 0) {
                    q.v[0].color.r = 0;
                    q.v[0].color.g = 0;
                    q.v[0].color.b = 0;
                    q.v[0].color.a = 0;
                    q.v[1].color.r = 0;
                    q.v[1].color.g = 0;
                    q.v[1].color.b = 0;
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->cv2[0];
                    q.v[2].color.g = w->cv2[1];
                    q.v[2].color.b = w->cv2[2];
                    q.v[2].color.a = w->cv2[3];
                    q.v[3].color.r = w->cv2[0];
                    q.v[3].color.g = w->cv2[1];
                    q.v[3].color.b = w->cv2[2];
                    q.v[3].color.a = w->cv2[3];
                } else if (band == 1) {
                    q.v[0].color.r = w->cv2[0];
                    q.v[0].color.g = w->cv2[1];
                    q.v[0].color.b = w->cv2[2];
                    q.v[0].color.a = w->cv2[3];
                    q.v[1].color.r = w->cv2[0];
                    q.v[1].color.g = w->cv2[1];
                    q.v[1].color.b = w->cv2[2];
                    q.v[1].color.a = w->cv2[3];
                    q.v[2].color.r = w->cv1[0];
                    q.v[2].color.g = w->cv1[1];
                    q.v[2].color.b = w->cv1[2];
                    q.v[2].color.a = w->cv1[3];
                    q.v[3].color.r = w->cv1[0];
                    q.v[3].color.g = w->cv1[1];
                    q.v[3].color.b = w->cv1[2];
                    q.v[3].color.a = w->cv1[3];
                } else if (band == 2) {
                    q.v[0].color.r = w->cv1[0];
                    q.v[0].color.g = w->cv1[1];
                    q.v[0].color.b = w->cv1[2];
                    q.v[0].color.a = w->cv1[3];
                    q.v[1].color.r = w->cv1[0];
                    q.v[1].color.g = w->cv1[1];
                    q.v[1].color.b = w->cv1[2];
                    q.v[1].color.a = w->cv1[3];
                    q.v[2].color.r = w->cv2[0];
                    q.v[2].color.g = w->cv2[1];
                    q.v[2].color.b = w->cv2[2];
                    q.v[2].color.a = w->cv2[3];
                    q.v[3].color.r = w->cv2[0];
                    q.v[3].color.g = w->cv2[1];
                    q.v[3].color.b = w->cv2[2];
                    q.v[3].color.a = w->cv2[3];
                } else {
                    q.v[0].color.r = w->cv2[0];
                    q.v[0].color.g = w->cv2[1];
                    q.v[0].color.b = w->cv2[2];
                    q.v[0].color.a = w->cv2[3];
                    q.v[1].color.r = w->cv2[0];
                    q.v[1].color.g = w->cv2[1];
                    q.v[1].color.b = w->cv2[2];
                    q.v[1].color.a = w->cv2[3];
                    q.v[2].color.r = 0;
                    q.v[2].color.g = 0;
                    q.v[2].color.b = 0;
                    q.v[2].color.a = 0;
                    q.v[3].color.r = 0;
                    q.v[3].color.g = 0;
                    q.v[3].color.b = 0;
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 16; k++) {
                    pts[0] = s->ring_v[ring][band][k];
                    pts[1] = s->ring_v[ring][band][k + 1];
                    pts[2] = s->ring_v[ring][band + 1][k + 1];
                    pts[3] = s->ring_v[ring][band + 1][k];
                    math_prim_to_view(pts, host->view, &q.hdr, &depth);
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}
