/*
 * Screen-space ribbon of the b032 family (fn_82_44FC, 5 modules): the effect's anchor point (w->pt) is projected
 * with the view matrix and two sets of 16 quads are drawn round it, with corner offsets taken from the scratch
 * tables x[2][17] / y[2][17] (two rings of 17): pass 0 draws 8 quads that share the first corner at the anchor
 * (v0 stays on it, v1..v3 are offset by the next three table entries, two entries per quad), pass 1 draws 16 quads
 * whose corners come from the two rings (x[m][k], x[m][k + 1], x[m + 1][k + 1], x[m + 1][k]; a one-pass m loop) and
 * whose last two corners fade to alpha 0. Colours: w->ca for the first corner of pass 0, w->cb for the rest.
 */
typedef struct FxScrBandWork {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ f32 prio;
    /* 0x18 */ u8 pad18[0x64 - 0x18];
    /* 0x64 */ Vec pt;
    /* 0x70 */ u8 pad70[0x88 - 0x70];
    /* 0x88 */ u8 ca[4];
    /* 0x8C */ u8 cb[4];
} FxScrBandWork;

typedef struct FxScrBandScratch {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ f32 x[2][17];
    /* 0x9C */ f32 y[2][17];
} FxScrBandScratch;

static void fx_scrband_draw(FxWaveHost230* host, FxScrBandWork* w, FxScrBandScratch* s)
{
    FxQuadCP quad;
    FxProjSlot proj;
    GfxPrim dead;
    f32 depth;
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
                for (k = 0; k < 16; k += 2) {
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
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * w->prio));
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
                for (k = 0; k < 16; k++) {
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
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * w->prio));
                }
            }
        }
    }
}
