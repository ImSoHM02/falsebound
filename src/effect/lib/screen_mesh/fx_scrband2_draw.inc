/*
 * Screen-space ribbon of the z299 family (fn_50_1E74, z299 and z257): fx_scrband_draw with 12 segments over two rings
 * of 13 points (the tables x[2][13] / y[2][13]: ring [0] and ring [1], written by fx_band2b_place_r3), the anchor
 * at +0x210 of the work area and a draw priority taken from the scratch (4 * (depth - 8 * zr)). Pass 0 draws 6 quads
 * that share the first corner at the anchor, pass 1 draws 12 quads whose corners come from the two rings. The one-pass
 * m loop indexes the rings (x[m], x[m + 1]).
 */
typedef struct FxScrBand2Work {
    /* 0x000 */ u8 pad0[0x210];
    /* 0x210 */ Vec pt;
    /* 0x21C */ u8 pad21C[0x234 - 0x21C];
    /* 0x234 */ u8 ca[4];
    /* 0x238 */ u8 cb[4];
} FxScrBand2Work;

typedef struct FxScrBand2Scratch {
    /* 0x0000 */ u8 pad0[0x247C];
    /* 0x247C */ f32 zr;
    /* 0x2480 */ f32 x[2][13];
    /* 0x24E8 */ f32 y[2][13];
} FxScrBand2Scratch;

static void fx_scrband2_draw(FxWaveHost230* host, FxScrBand2Work* w, FxScrBand2Scratch* s)
{
    FxQuadCP quad;
    FxProjSlot proj;
    GfxPrim dead;
    f32 depth;
    f32 z_bias;
    s32 pass;
    s32 k;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (m = 0; m < 1; m++) {
        math_world_to_view(&w->pt, host->view, &proj.pos, &depth);
        z_bias = 8.0f * s->zr;
        for (pass = 0; pass < 2; pass++) {
            if (pass == 0) {
                quad.v[0].color.r = w->ca[0];
                quad.v[0].color.g = w->ca[1];
                quad.v[0].color.b = w->ca[2];
                quad.v[0].color.a = w->ca[3];
                quad.v[1].color.r = w->cb[0];
                quad.v[1].color.g = w->cb[1];
                quad.v[1].color.b = w->cb[2];
                quad.v[1].color.a = w->cb[3];
                quad.v[2].color.r = w->cb[0];
                quad.v[2].color.g = w->cb[1];
                quad.v[2].color.b = w->cb[2];
                quad.v[2].color.a = w->cb[3];
                quad.v[3].color.r = w->cb[0];
                quad.v[3].color.g = w->cb[1];
                quad.v[3].color.b = w->cb[2];
                quad.v[3].color.a = w->cb[3];
                for (k = 0; k < 12; k += 2) {
                    quad.v[0].pos = proj.pos;
                    quad.v[1].pos = proj.pos;
                    quad.v[2].pos = proj.pos;
                    quad.v[3].pos = proj.pos;
                    quad.v[1].pos.x += s->x[m][k];
                    quad.v[1].pos.y += s->y[m][k];
                    quad.v[2].pos.x += s->x[m][k + 1];
                    quad.v[2].pos.y += s->y[m][k + 1];
                    quad.v[3].pos.x += s->x[m][k + 2];
                    quad.v[3].pos.y += s->y[m][k + 2];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - z_bias)));
                }
            } else {
                quad.v[0].color.r = w->cb[0];
                quad.v[0].color.g = w->cb[1];
                quad.v[0].color.b = w->cb[2];
                quad.v[0].color.a = w->cb[3];
                quad.v[1].color.r = w->cb[0];
                quad.v[1].color.g = w->cb[1];
                quad.v[1].color.b = w->cb[2];
                quad.v[1].color.a = w->cb[3];
                quad.v[2].color.r = w->cb[0];
                quad.v[2].color.g = w->cb[1];
                quad.v[2].color.b = w->cb[2];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->cb[0];
                quad.v[3].color.g = w->cb[1];
                quad.v[3].color.b = w->cb[2];
                quad.v[3].color.a = 0;
                for (k = 0; k < 12; k++) {
                    quad.v[0].pos = proj.pos;
                    quad.v[1].pos = proj.pos;
                    quad.v[2].pos = proj.pos;
                    quad.v[3].pos = proj.pos;
                    quad.v[0].pos.x += s->x[m][k];
                    quad.v[0].pos.y += s->y[m][k];
                    quad.v[1].pos.x += s->x[m][k + 1];
                    quad.v[1].pos.y += s->y[m][k + 1];
                    quad.v[2].pos.x += s->x[m + 1][k + 1];
                    quad.v[2].pos.y += s->y[m + 1][k + 1];
                    quad.v[3].pos.x += s->x[m + 1][k];
                    quad.v[3].pos.y += s->y[m + 1][k];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - z_bias)));
                }
            }
        }
    }
}
