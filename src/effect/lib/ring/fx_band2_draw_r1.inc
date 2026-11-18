/* Same code as fx_band2_draw, with other field offsets and constants. */
/*
 * Draws the two bands of fx_band2_place: each band origin is moved to view space. The first circle is drawn as
 * eight quads (the origin in colour A, the rim in colour B), the ring between the two circles as sixteen quads
 * (colour B inside, nothing outside). The depth is reduced by twice the second circle's radius.
 */
typedef struct FxBand2DrawR1Work {
    /* 0x000 */ u8 pad0[0x610];
    /* 0x610 */ Vec org[2];
    /* 0x628 */ u8 pad628[0x20];
    /* 0x648 */ u8 centre_color[4];
    /* 0x64C */ u8 rim_color[4];
} FxBand2DrawR1Work;

typedef struct FxBand2DrawR1Scratch {
    /* 0x000 */ u8 pad0[0x4FA8];
    /* 0x4FA8 */ f32 zr[2];
    /* 0x4FB0 */ f32 sin_t[2][2][17];
    /* 0x50C0 */ f32 cos_t[2][2][17];
} FxBand2DrawR1Scratch;

static void fx_band2_draw_r1(FxWaveHost230* host, FxBand2DrawR1Work* w, FxBand2DrawR1Scratch* s)
{
    FxQuadCP quad;
    GfxPrim dead;
    FxProjSlot org_proj;
    f32 depth;
    f32 bias;
    s32 j;
    s32 m;
    s32 i;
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
    for (j = 0; j < 2; j++) {
        math_world_to_view(&w->org[j], host->view, &org_proj.pos, &depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                quad.v[0].color.r = w->centre_color[0];
                quad.v[0].color.g = w->centre_color[1];
                quad.v[0].color.b = w->centre_color[2];
                quad.v[0].color.a = w->centre_color[3];
                quad.v[1].color.r = w->rim_color[0];
                quad.v[1].color.g = w->rim_color[1];
                quad.v[1].color.b = w->rim_color[2];
                quad.v[1].color.a = w->rim_color[3];
                quad.v[2].color.r = w->rim_color[0];
                quad.v[2].color.g = w->rim_color[1];
                quad.v[2].color.b = w->rim_color[2];
                quad.v[2].color.a = w->rim_color[3];
                quad.v[3].color.r = w->rim_color[0];
                quad.v[3].color.g = w->rim_color[1];
                quad.v[3].color.b = w->rim_color[2];
                quad.v[3].color.a = w->rim_color[3];
                for (i = 0; i < 16; i += 2) {
                    quad.v[0].pos = org_proj.pos;
                    quad.v[1].pos = org_proj.pos;
                    quad.v[2].pos = org_proj.pos;
                    quad.v[3].pos = org_proj.pos;
                    quad.v[1].pos.x += s->sin_t[j][0][i];
                    quad.v[1].pos.y += s->cos_t[j][0][i];
                    quad.v[2].pos.x += s->sin_t[j][0][i + 1];
                    quad.v[2].pos.y += s->cos_t[j][0][i + 1];
                    quad.v[3].pos.x += s->sin_t[j][0][i + 2];
                    quad.v[3].pos.y += s->cos_t[j][0][i + 2];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            } else {
                quad.v[0].color.r = w->rim_color[0];
                quad.v[0].color.g = w->rim_color[1];
                quad.v[0].color.b = w->rim_color[2];
                quad.v[0].color.a = w->rim_color[3];
                quad.v[1].color.r = w->rim_color[0];
                quad.v[1].color.g = w->rim_color[1];
                quad.v[1].color.b = w->rim_color[2];
                quad.v[1].color.a = w->rim_color[3];
                quad.v[2].color.r = w->rim_color[0];
                quad.v[2].color.g = w->rim_color[1];
                quad.v[2].color.b = w->rim_color[2];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->rim_color[0];
                quad.v[3].color.g = w->rim_color[1];
                quad.v[3].color.b = w->rim_color[2];
                quad.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    quad.v[0].pos = org_proj.pos;
                    quad.v[1].pos = org_proj.pos;
                    quad.v[2].pos = org_proj.pos;
                    quad.v[3].pos = org_proj.pos;
                    quad.v[0].pos.x += s->sin_t[j][0][i];
                    quad.v[0].pos.y += s->cos_t[j][0][i];
                    quad.v[1].pos.x += s->sin_t[j][0][i + 1];
                    quad.v[1].pos.y += s->cos_t[j][0][i + 1];
                    quad.v[2].pos.x += s->sin_t[j][1][i + 1];
                    quad.v[2].pos.y += s->cos_t[j][1][i + 1];
                    quad.v[3].pos.x += s->sin_t[j][1][i];
                    quad.v[3].pos.y += s->cos_t[j][1][i];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            }
        }
    }
}
