/* Same code as fx_discs16_draw, with other field offsets and constants. */
/*
 * Draws the 16 small discs of fx_discs16_place: each disc origin is moved to view space. The first circle is
 * drawn as eight quads (the origin in colour A, the rim in colour B), the ring between the two circles as
 * sixteen quads (colour B inside, nothing outside). The colours carry the disc's own alphas. The depth is
 * reduced by twice the second circle's radius.
 */
typedef struct FxDiscs16DrawR1Work {
    /* 0x000 */ u8 pad0[0x650];
    /* 0x650 */ Vec org[16];
    /* 0x710 */ u8 pad710[0xD0];
    /* 0x7E0 */ u8 centre_color[3];
    /* 0x7E3 */ u8 pad7E3;
    /* 0x7E4 */ u8 rim_color[3];
} FxDiscs16DrawR1Work;

typedef struct FxDiscs16DrawR1Scratch {
    /* 0x000 */ u8 pad0[0x51D0];
    /* 0x51D0 */ f32 zr[16];
    /* 0x5210 */ f32 sin_t[16][2][17];
    /* 0x5A90 */ f32 cos_t[16][2][17];
    /* 0x6310 */ u8 alpha_a[16];
    /* 0x6320 */ u8 alpha_b[16];
} FxDiscs16DrawR1Scratch;

static void fx_discs16_draw_r1(FxWaveHost230* host, FxDiscs16DrawR1Work* w, FxDiscs16DrawR1Scratch* s)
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
    for (j = 0; j < 16; j++) {
        math_world_to_view(&w->org[j], host->view, &org_proj.pos, &depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                quad.v[0].color.r = w->centre_color[0];
                quad.v[0].color.g = w->centre_color[1];
                quad.v[0].color.b = w->centre_color[2];
                quad.v[0].color.a = s->alpha_a[j];
                quad.v[1].color.r = w->rim_color[0];
                quad.v[1].color.g = w->rim_color[1];
                quad.v[1].color.b = w->rim_color[2];
                quad.v[1].color.a = s->alpha_b[j];
                quad.v[2].color.r = w->rim_color[0];
                quad.v[2].color.g = w->rim_color[1];
                quad.v[2].color.b = w->rim_color[2];
                quad.v[2].color.a = s->alpha_b[j];
                quad.v[3].color.r = w->rim_color[0];
                quad.v[3].color.g = w->rim_color[1];
                quad.v[3].color.b = w->rim_color[2];
                quad.v[3].color.a = s->alpha_b[j];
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
                quad.v[0].color.a = s->alpha_b[j];
                quad.v[1].color.r = w->rim_color[0];
                quad.v[1].color.g = w->rim_color[1];
                quad.v[1].color.b = w->rim_color[2];
                quad.v[1].color.a = s->alpha_b[j];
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
