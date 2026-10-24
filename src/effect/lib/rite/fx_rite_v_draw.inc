/*
 * Draws the eight columns of the rite (fx_rite_v_place) whose progress is in (0, 0x4000): between neighbouring
 * rings of a column 16 quads, coloured by the ring pair (the two outer pairs fade towards nothing, the inner
 * ones are colour 1 / colour 2 mixes). The depth is biased by 1.
 */
static void fx_rite_v_draw(FxWaveHost* host, FxRiteWork* w, FxRiteScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    Vec pts[4];
    f32 depth;
    s32 e;
    s32 r;
    s32 k;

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
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 8; e++) {
        for (r = 0; r < 5; r++) {
            if (w->prog_v[e] > 0 && w->prog_v[e] < 0x4000) {
                switch (r) {
                case 0:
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
                    break;
                case 1:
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
                    break;
                case 2:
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
                    break;
                default:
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
                    break;
                }
                for (k = 0; k < 16; k++) {
                    pts[0] = s->ring_v[e][r][k];
                    pts[1] = s->ring_v[e][r][k + 1];
                    pts[2] = s->ring_v[e][r + 1][k + 1];
                    pts[3] = s->ring_v[e][r + 1][k];
                    math_prim_to_view(pts, host->view, &q.hdr, &depth);
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}
