/*
 * Draws the ring between the two circles of fx_band2e_place at the effect's centre (z030 family): sixteen quads per
 * frame while the progress is strictly between 0 and 0x4000, the inner pair of corners in colour A, the outer pair in
 * colour B. The body keeps a second pass (the ribbon form of fx_scrband_draw, sixteen quads fading to alpha 0) that
 * the pass test `j < 2` with j = 0 never reaches.
 */
typedef struct FxBand3DrawWork {
    /* 0x000 */ u8 pad0[0x3A0];
    /* 0x3A0 */ Vec org;
    /* 0x3AC */ s32 prog;
    /* 0x3B0 */ u8 pad3B0[0x3C0 - 0x3B0];
    /* 0x3C0 */ u8 ca[3];
    /* 0x3C3 */ u8 pad3C3[2];
    /* 0x3C5 */ u8 cb[3];
} FxBand3DrawWork;

typedef struct FxBand3DrawScratch {
    /* 0x000 */ u8 pad0[0x524];
    /* 0x524 */ f32 pre[17];
    /* 0x568 */ f32 sin_t[2][17];
    /* 0x5F0 */ f32 cos_t[2][17];
    /* 0x678 */ u8 alpha[2];
} FxBand3DrawScratch;

static void fx_band3_draw(FxWaveHost230* host, FxBand3DrawWork* w, FxBand3DrawScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    f32 zero = 0.0f;
    s32 j;
    s32 i;
    s32 k;
    GfxOT* ot;
    s32 prog;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prog = w->prog;
    if (prog > 0 && prog < 0x4000) {
        math_world_to_view(&w->org, host->view, &vpx.pos, &depth);
        j = 0;
        if (j < 2) {
            q.v[0].color.r = w->ca[0];
            q.v[0].color.g = w->ca[1];
            q.v[0].color.b = w->ca[2];
            q.v[0].color.a = s->alpha[0];
            q.v[1].color.r = w->ca[0];
            q.v[1].color.g = w->ca[1];
            q.v[1].color.b = w->ca[2];
            q.v[1].color.a = s->alpha[0];
            q.v[2].color.r = w->cb[0];
            q.v[2].color.g = w->cb[1];
            q.v[2].color.b = w->cb[2];
            q.v[2].color.a = s->alpha[1];
            q.v[3].color.r = w->cb[0];
            q.v[3].color.g = w->cb[1];
            q.v[3].color.b = w->cb[2];
            q.v[3].color.a = s->alpha[1];
            for (i = 0, k = 0; i < 16; i++, k++) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[0].pos.x += s->sin_t[0][i];
                q.v[0].pos.y += s->cos_t[0][i];
                q.v[1].pos.x += s->sin_t[0][i + 1];
                q.v[1].pos.y += s->cos_t[0][i + 1];
                q.v[2].pos.x += s->sin_t[1][k + 1];
                q.v[2].pos.y += s->cos_t[1][k + 1];
                q.v[3].pos.x += s->sin_t[1][k];
                q.v[3].pos.y += s->cos_t[1][k];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zero)));
            }
        } else {
            q.v[0].color.r = w->cb[0];
            q.v[0].color.g = w->cb[1];
            q.v[0].color.b = w->cb[2];
            q.v[0].color.a = s->alpha[1];
            q.v[1].color.r = w->cb[0];
            q.v[1].color.g = w->cb[1];
            q.v[1].color.b = w->cb[2];
            q.v[1].color.a = s->alpha[1];
            q.v[2].color.r = w->cb[0];
            q.v[2].color.g = w->cb[1];
            q.v[2].color.b = w->cb[2];
            q.v[2].color.a = 0;
            q.v[3].color.r = w->cb[0];
            q.v[3].color.g = w->cb[1];
            q.v[3].color.b = w->cb[2];
            q.v[3].color.a = 0;
            for (i = 0; i < 16; i++) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[0].pos.x += s->pre[i];
                q.v[0].pos.y += s->sin_t[1][i];
                q.v[1].pos.x += s->pre[i + 1];
                q.v[1].pos.y += s->sin_t[1][i + 1];
                q.v[2].pos.x += s->sin_t[1][i + 1];
                q.v[2].pos.y += s->cos_t[1][i + 1];
                q.v[3].pos.x += s->sin_t[1][i];
                q.v[3].pos.y += s->cos_t[1][i];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zero)));
            }
        }
    }
}
