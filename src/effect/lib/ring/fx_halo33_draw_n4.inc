/* Same code as fx_halo33_draw, with other field offsets and constants. */
/* b017: the halo is drawn for any positive progress (no upper bound test). */
/*
 * Draws the halo of fx_halo33_place while its progress (0x7F0) is in (0, 0x4000): the halo centre is moved to
 * view space and a band of 32 quads between the two circles is drawn, from nothing on the outer circle to
 * colour 1 (with the halo alpha) on the inner. The depth is biased by 1.
 */
typedef struct FxHalo33DrawN4Work {
    /* 0x000 */ u8 pad0[0x10C];
    /* 0x10C */ u8 c1[3];
    /* 0x10F */ u8 c2[3];
    /* 0x112 */ u8 pad112[0x6];
    /* 0x118 */ s32 prog;
} FxHalo33DrawN4Work;

typedef struct FxHalo33DrawN4Scratch {
    /* 0x000 */ u8 pad0[0x908];
    /* 0x908 */ Vec cen;
    /* 0x914 */ f32 x[2][33]; /* [0] outer circle, [1] inner circle */
    /* 0xA1C */ f32 y[2][33];
    /* 0xB24 */ u8 alpha;
} FxHalo33DrawN4Scratch;

static void fx_halo33_draw_n4(FxWaveHost230* host, FxHalo33DrawN4Work* w, FxHalo33DrawN4Scratch* s)
{
    FxQuadCP quad;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot cen_proj;
    f32 depth;
    Vec* cen_view;
    s32 m;
    s32 k;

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
    cen_view = &cen_proj.pos;
    if (w->prog > 0) {
        math_world_to_view(&s->cen, host->view, cen_view, &depth);
        for (m = 0; m < 1; m++) {
            if (m == 0) {
                quad.v[0].color.r = w->c2[0];
                quad.v[0].color.g = w->c2[1];
                quad.v[0].color.b = w->c2[2];
                quad.v[0].color.a = 0;
                quad.v[1].color.r = w->c2[0];
                quad.v[1].color.g = w->c2[1];
                quad.v[1].color.b = w->c2[2];
                quad.v[1].color.a = 0;
                quad.v[2].color.r = w->c1[0];
                quad.v[2].color.g = w->c1[1];
                quad.v[2].color.b = w->c1[2];
                quad.v[2].color.a = s->alpha;
                quad.v[3].color.r = w->c1[0];
                quad.v[3].color.g = w->c1[1];
                quad.v[3].color.b = w->c1[2];
                quad.v[3].color.a = s->alpha;
            } else {
                quad.v[0].color.r = w->c1[0];
                quad.v[0].color.g = w->c1[1];
                quad.v[0].color.b = w->c1[2];
                quad.v[0].color.a = s->alpha;
                quad.v[1].color.r = w->c1[0];
                quad.v[1].color.g = w->c1[1];
                quad.v[1].color.b = w->c1[2];
                quad.v[1].color.a = s->alpha;
                quad.v[2].color.r = w->c2[0];
                quad.v[2].color.g = w->c2[1];
                quad.v[2].color.b = w->c2[2];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->c2[0];
                quad.v[3].color.g = w->c2[1];
                quad.v[3].color.b = w->c2[2];
                quad.v[3].color.a = 0;
            }
            for (k = 0; k < 32; k++) {
                quad.v[0].pos = cen_proj.pos;
                quad.v[1].pos = cen_proj.pos;
                quad.v[2].pos = cen_proj.pos;
                quad.v[3].pos = cen_proj.pos;
                quad.v[0].pos.x += s->x[m][k];
                quad.v[0].pos.y += s->y[m][k];
                quad.v[1].pos.x += s->x[m][k + 1];
                quad.v[1].pos.y += s->y[m][k + 1];
                quad.v[2].pos.x += s->x[m + 1][k + 1];
                quad.v[2].pos.y += s->y[m + 1][k + 1];
                quad.v[3].pos.x += s->x[m + 1][k];
                quad.v[3].pos.y += s->y[m + 1][k];
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth) - 1);
            }
        }
    }
}
