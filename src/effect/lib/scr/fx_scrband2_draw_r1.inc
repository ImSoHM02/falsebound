/* Retargeted from fx_scrband2_draw (same code at other offsets and constants). */
/* z269: 17 points per ring (x[2][17] / y[2][17]), 16 segments. */
/*
 * Screen-space ribbon of the z299 family (fn_50_1E74, z299 and z257): fx_scrband_draw with 12 segments over two rings
 * of 13 points (the tables x[] / y[] hold 26 entries each, written by fx_band2b_place_r3), the anchor at +0x210 of the
 * work area and a draw priority taken from the scratch (4 * (depth - 8 * zr)). Pass 0 draws 6 quads that share the
 * first corner at the anchor, pass 1 draws 12 quads whose corners come from the two rings.
 */
typedef struct FxScrBand2Work_fxscrband2drawr1 {
    /* 0x000 */ u8 pad0[0x3E0];
    /* 0x3E0 */ Vec pt;
    /* 0x3EC */ u8 pad3EC[0x18];
    /* 0x404 */ u8 ca[4];
    /* 0x408 */ u8 cb[4];
} FxScrBand2Work_fxscrband2drawr1;

typedef struct FxScrBand2Scratch_fxscrband2drawr1 {
    /* 0x000 */ u8 pad0[0x4E44];
    /* 0x4E44 */ f32 zr;
    /* 0x4E48 */ f32 x[2][17];
    /* 0x4ED0 */ f32 y[2][17];
} FxScrBand2Scratch_fxscrband2drawr1;

static void fx_scrband2_draw_r1(FxWaveHost230* host, FxScrBand2Work_fxscrband2drawr1* w, FxScrBand2Scratch_fxscrband2drawr1* s)
{
    FxQuadCP q;
    FxProjSlot vpx;
    GfxPrim dead;
    f32 depth;
    f32 zb;
    s32 pass;
    s32 k;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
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
    for (m = 0; m < 1; m++) {
        math_world_to_view(&w->pt, host->view, &vpx.pos, &depth);
        zb = 8.0f * s->zr;
        for (pass = 0; pass < 2; pass++) {
            if (pass == 0) {
                q.v[0].color.r = w->ca[0];
                q.v[0].color.g = w->ca[1];
                q.v[0].color.b = w->ca[2];
                q.v[0].color.a = w->ca[3];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = w->cb[3];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = w->cb[3];
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = w->cb[3];
                for (k = 0; k < 16; k += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->x[m][k];
                    q.v[1].pos.y += s->y[m][k];
                    q.v[2].pos.x += s->x[m][k + 1];
                    q.v[2].pos.y += s->y[m][k + 1];
                    q.v[3].pos.x += s->x[m][k + 2];
                    q.v[3].pos.y += s->y[m][k + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zb)));
                }
            } else {
                q.v[0].color.r = w->cb[0];
                q.v[0].color.g = w->cb[1];
                q.v[0].color.b = w->cb[2];
                q.v[0].color.a = w->cb[3];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = w->cb[3];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = 0;
                for (k = 0; k < 16; k++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->x[m][k];
                    q.v[0].pos.y += s->y[m][k];
                    q.v[1].pos.x += s->x[m][k + 1];
                    q.v[1].pos.y += s->y[m][k + 1];
                    q.v[2].pos.x += s->x[m + 1][k + 1];
                    q.v[2].pos.y += s->y[m + 1][k + 1];
                    q.v[3].pos.x += s->x[m + 1][k];
                    q.v[3].pos.y += s->y[m + 1][k];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zb)));
                }
            }
        }
    }
}
