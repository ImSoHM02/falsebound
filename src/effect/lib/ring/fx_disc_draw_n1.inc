/* Same code as fx_disc_draw_r1, with other field offsets and constants. */
/* Same code as fx_disc_draw, with other field offsets and constants. */
/*
 * Draws the glowing disc of the b027 family: a fan of eight quads from the projected centre to a circle of 16
 * corners (colour A in the centre, colour B at the rim) and a ring of sixteen quads from that circle to a
 * second one (colour B fading to transparent). The circles are the scratch's two 17-point tables (x offsets
 * then y offsets); the sort depth is 0. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxDiscDrawR1N1Work {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ Mtx view;
    /* 0x0CC */ u8 padCC[0xDC - 0xCC];
    /* 0x0DC */ Vec pos;
    /* 0x0E8 */ u8 padE8[0x100 - 0xE8];
    /* 0x100 */ u8 centre_color[4];
    /* 0x104 */ u8 rim_color[4];
} FxDiscDrawR1N1Work;

typedef struct FxDiscDrawR1N1Scratch {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ f32 tx[2][13];
    /* 0x07C */ f32 ty[2][13];
} FxDiscDrawR1N1Scratch;

static void fx_disc_draw_n1(void* unused, FxDiscDrawR1N1Work* w, void* sv)
{
    FxDiscDrawR1N1Scratch* s = sv;
    FxQuadCP quad;
    FxPrim1 cen_prim;
    f32 depth;
    s32 k;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
    cen_prim.hdr.flags = GFX_PRIM_POINTS;
    cen_prim.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    cen_prim.hdr.count_m1 = 0;
    cen_prim.hdr.tex_layers = 0;
    cen_prim.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    cen_prim.hdr.next = NULL;
    prim_set_mtx(&cen_prim.hdr, 1);
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    math_world_to_view(&w->pos, w->view, &cen_prim.pos, &depth);
    for (k = 0; k < 2; k++) {
        if (k == 0) {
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
            for (m = 0; m < 12; m += 2) {
                quad.v[0].pos = cen_prim.pos;
                quad.v[1].pos = cen_prim.pos;
                quad.v[2].pos = cen_prim.pos;
                quad.v[3].pos = cen_prim.pos;
                quad.v[1].pos.x = quad.v[1].pos.x + s->tx[0][m];
                quad.v[1].pos.y = quad.v[1].pos.y + s->ty[0][m];
                quad.v[2].pos.x = quad.v[2].pos.x + s->tx[0][m + 1];
                quad.v[2].pos.y = quad.v[2].pos.y + s->ty[0][m + 1];
                quad.v[3].pos.x = quad.v[3].pos.x + s->tx[0][m + 2];
                quad.v[3].pos.y = quad.v[3].pos.y + s->ty[0][m + 2];
                gfx_submit(&quad.hdr, ot, 0);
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
            for (m = 0; m < 12; m++) {
                quad.v[0].pos = cen_prim.pos;
                quad.v[1].pos = cen_prim.pos;
                quad.v[2].pos = cen_prim.pos;
                quad.v[3].pos = cen_prim.pos;
                quad.v[0].pos.x = quad.v[0].pos.x + s->tx[0][m];
                quad.v[0].pos.y = quad.v[0].pos.y + s->ty[0][m];
                quad.v[1].pos.x = quad.v[1].pos.x + s->tx[0][m + 1];
                quad.v[1].pos.y = quad.v[1].pos.y + s->ty[0][m + 1];
                quad.v[2].pos.x = quad.v[2].pos.x + s->tx[1][m + 1];
                quad.v[2].pos.y = quad.v[2].pos.y + s->ty[1][m + 1];
                quad.v[3].pos.x = quad.v[3].pos.x + s->tx[1][m];
                quad.v[3].pos.y = quad.v[3].pos.y + s->ty[1][m];
                gfx_submit(&quad.hdr, ot, 0);
            }
        }
    }
}
