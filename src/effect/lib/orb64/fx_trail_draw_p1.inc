/*
 * Draws the trail of the orb ring of the z064 family: for each of the 32 segments of the history the ribbon of
 * fx_ribbon_quads_n1 (four quads: two halves in the colour pair and two outer edges fading out), transformed to the
 * screen. A segment whose ribbon was too short (flag 0) is not drawn, and a quad that follows a drawn segment takes
 * the edge of the previous one as its first edge so the trail has no gaps.
 */
typedef struct FxTrailDrawWork {
    /* 0x000 */ u8 pad0[0x558];
    /* 0x558 */ Vec h[33];
    /* 0x6E4 */ s32 ok[32];
    /* 0x764 */ u8 pad764[0x76C - 0x764];
    /* 0x76C */ f32 width_scale;
    /* 0x770 */ u8 col[4][2]; /* colour A bytes at even offsets, colour B at odd */
} FxTrailDrawWork;

typedef struct FxTrailDrawScratch {
    /* 0x000 */ u8 pad0[0x5DC];
    /* 0x5DC */ f32 width[33];
} FxTrailDrawScratch;

static void fx_trail_draw_p1(FxWaveHost230* host, FxTrailDrawWork* w, FxTrailDrawScratch* s)
{
    FxQuadCP quad;
    Vec sv[4][4];
    Vec out[16];
    Vec end_a;
    Vec end_b;
    f32 depth[2];
    s32 j;
    s32 i;
    GfxOT* ot;

    ot = gfx_get_ot();
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 32; i++) {
        end_b = w->h[i + 1];
        end_a = w->h[i];
        w->ok[i] = fx_ribbon_quads_n1(out, &end_a, &end_b, s->width[i], s->width[i + 1], w->width_scale);
        for (j = 0; j < 4; j++) {
            if (j < 2) {
                quad.v[0].color.r = w->col[0][1];
                quad.v[0].color.g = w->col[1][1];
                quad.v[0].color.b = w->col[2][1];
                quad.v[0].color.a = w->col[3][1];
                quad.v[1].color.r = w->col[0][0];
                quad.v[1].color.g = w->col[1][0];
                quad.v[1].color.b = w->col[2][0];
                quad.v[1].color.a = w->col[3][0];
                quad.v[2].color.r = w->col[0][0];
                quad.v[2].color.g = w->col[1][0];
                quad.v[2].color.b = w->col[2][0];
                quad.v[2].color.a = w->col[3][0];
                quad.v[3].color.r = w->col[0][1];
                quad.v[3].color.g = w->col[1][1];
                quad.v[3].color.b = w->col[2][1];
                quad.v[3].color.a = w->col[3][1];
            } else {
                quad.v[0].color.r = w->col[0][1];
                quad.v[0].color.g = w->col[1][1];
                quad.v[0].color.b = w->col[2][1];
                quad.v[0].color.a = 0;
                quad.v[1].color.r = w->col[0][1];
                quad.v[1].color.g = w->col[1][1];
                quad.v[1].color.b = w->col[2][1];
                quad.v[1].color.a = w->col[3][1];
                quad.v[2].color.r = w->col[0][1];
                quad.v[2].color.g = w->col[1][1];
                quad.v[2].color.b = w->col[2][1];
                quad.v[2].color.a = w->col[3][1];
                quad.v[3].color.r = w->col[0][1];
                quad.v[3].color.g = w->col[1][1];
                quad.v[3].color.b = w->col[2][1];
                quad.v[3].color.a = 0;
            }
            math_prim_to_view(&out[j * 4], host->view, &quad.hdr, depth);
            if (i > 0 && w->ok[i - 1] != 0) {
                quad.v[0].pos = sv[j][3];
                quad.v[1].pos = sv[j][2];
            }
            sv[j][0] = quad.v[0].pos;
            sv[j][1] = quad.v[1].pos;
            sv[j][2] = quad.v[2].pos;
            sv[j][3] = quad.v[3].pos;
            if (w->ok[i] != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
}
