/*
 * Draws the single band of fx_band2d_place (one origin in the scratch, one pair of circles): while the progress is
 * strictly between 0 and 0x4000 the first circle is drawn as eight quads (the origin in colour A, the rim in colour
 * B) and the ring between the two circles as sixteen quads (colour B inside, nothing outside). The depth is reduced
 * by the work area's own bias.
 */
typedef struct FxBand2fDrawWork {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ s32 prog;
    /* 0x068 */ u8 pad68[0x74 - 0x68];
    /* 0x074 */ f32 bias;
    /* 0x078 */ u8 pad78[0x80 - 0x78];
    /* 0x080 */ u8 ca[4];
    /* 0x084 */ u8 pad84[1];
    /* 0x085 */ u8 cb[4];
} FxBand2fDrawWork;

typedef struct FxBand2fDrawScratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec org;
    /* 0x018 */ f32 sin_t[2][17];
    /* 0x0A0 */ f32 cos_t[2][17];
} FxBand2fDrawScratch;

static void fx_band2f_draw(FxWaveHost230* host, FxBand2fDrawWork* w, FxBand2fDrawScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;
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
    math_world_to_view(&s->org, host->view, &vpx.pos, &depth);
    prog = w->prog;
    bias = (s32)w->bias;
    if (prog > 0 && prog < 0x4000) {
        for (m = 0; m < 2; m++) {
            if (m == 0) {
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
                for (i = 0; i < 16; i += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_t[0][i];
                    q.v[1].pos.y += s->cos_t[0][i];
                    q.v[2].pos.x += s->sin_t[0][i + 1];
                    q.v[2].pos.y += s->cos_t[0][i + 1];
                    q.v[3].pos.x += s->sin_t[0][i + 2];
                    q.v[3].pos.y += s->cos_t[0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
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
                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_t[0][i];
                    q.v[0].pos.y += s->cos_t[0][i];
                    q.v[1].pos.x += s->sin_t[0][i + 1];
                    q.v[1].pos.y += s->cos_t[0][i + 1];
                    q.v[2].pos.x += s->sin_t[1][i + 1];
                    q.v[2].pos.y += s->cos_t[1][i + 1];
                    q.v[3].pos.x += s->sin_t[1][i];
                    q.v[3].pos.y += s->cos_t[1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
                }
            }
        }
    }
}
