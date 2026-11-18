/* fx_spire_rings_draw at the b019 family's offsets (b019, z010). */
/*
 * Draws the two flat rings of the b019 family (placed by fx_rings2x2b_place: two circles of 17 points each) round their
 * centres, which are moved to view space: the inner disc as a fan of eight double triangles from the centre (the
 * first colour in the middle, the second at the rim) and the band between the two circles as sixteen quads that fade
 * out towards the outer circle. Each quad is drawn 2 * radius units nearer.
 */
typedef struct FxB19RingsWork {
    /* 0x000 */ u8 pad0[0xDB8];
    /* 0xDB8 */ Vec org[2];
    /* 0xDD0 */ u8 padDD0[0xDF0 - 0xDD0];
    /* 0xDF0 */ u8 col_ca[4];
    /* 0xDF4 */ u8 col_cb[4];
} FxB19RingsWork;

typedef struct FxB19RingsScratch {
    /* 0x0000 */ u8 pad0[0x3B4C];
    /* 0x3B4C */ f32 rad[2];
    /* 0x3B54 */ f32 x[2][2][17];
    /* 0x3C64 */ f32 z[2][2][17];
} FxB19RingsScratch;

static void fx_b19_rings_draw(FxWaveHost230* host, FxB19RingsWork* w, FxB19RingsScratch* s)
{
    FxQuadCP quad;
    FxPrim1 dead;
    f32 depth;
    s32 i;
    s32 j;
    s32 k;
    GfxOT* ot;
    s32 n;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 2; i++) {
        math_world_to_view(&w->org[i], host->view, &dead.pos, &depth);
        n = (s32)(2.0f * s->rad[i]);
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                quad.v[0].color.r = w->col_ca[0];
                quad.v[0].color.g = w->col_ca[1];
                quad.v[0].color.b = w->col_ca[2];
                quad.v[0].color.a = w->col_ca[3];
                quad.v[1].color.r = w->col_cb[0];
                quad.v[1].color.g = w->col_cb[1];
                quad.v[1].color.b = w->col_cb[2];
                quad.v[1].color.a = w->col_cb[3];
                quad.v[2].color.r = w->col_cb[0];
                quad.v[2].color.g = w->col_cb[1];
                quad.v[2].color.b = w->col_cb[2];
                quad.v[2].color.a = w->col_cb[3];
                quad.v[3].color.r = w->col_cb[0];
                quad.v[3].color.g = w->col_cb[1];
                quad.v[3].color.b = w->col_cb[2];
                quad.v[3].color.a = w->col_cb[3];
                for (k = 0; k < 16; k += 2) {
                    quad.v[0].pos = dead.pos;
                    quad.v[1].pos = dead.pos;
                    quad.v[2].pos = dead.pos;
                    quad.v[3].pos = dead.pos;
                    quad.v[1].pos.x += s->x[i][0][k];
                    quad.v[1].pos.y += s->z[i][0][k];
                    quad.v[2].pos.x += s->x[i][0][k + 1];
                    quad.v[2].pos.y += s->z[i][0][k + 1];
                    quad.v[3].pos.x += s->x[i][0][k + 2];
                    quad.v[3].pos.y += s->z[i][0][k + 2];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - (f32)n)));
                }
            } else {
                quad.v[0].color.r = w->col_cb[0];
                quad.v[0].color.g = w->col_cb[1];
                quad.v[0].color.b = w->col_cb[2];
                quad.v[0].color.a = w->col_cb[3];
                quad.v[1].color.r = w->col_cb[0];
                quad.v[1].color.g = w->col_cb[1];
                quad.v[1].color.b = w->col_cb[2];
                quad.v[1].color.a = w->col_cb[3];
                quad.v[2].color.r = w->col_cb[0];
                quad.v[2].color.g = w->col_cb[1];
                quad.v[2].color.b = w->col_cb[2];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->col_cb[0];
                quad.v[3].color.g = w->col_cb[1];
                quad.v[3].color.b = w->col_cb[2];
                quad.v[3].color.a = 0;
                for (k = 0; k < 16; k++) {
                    quad.v[0].pos = dead.pos;
                    quad.v[1].pos = dead.pos;
                    quad.v[2].pos = dead.pos;
                    quad.v[3].pos = dead.pos;
                    quad.v[0].pos.x += s->x[i][0][k];
                    quad.v[0].pos.y += s->z[i][0][k];
                    quad.v[1].pos.x += s->x[i][0][k + 1];
                    quad.v[1].pos.y += s->z[i][0][k + 1];
                    quad.v[2].pos.x += s->x[i][1][k + 1];
                    quad.v[2].pos.y += s->z[i][1][k + 1];
                    quad.v[3].pos.x += s->x[i][1][k];
                    quad.v[3].pos.y += s->z[i][1][k];
                    gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - (f32)n)));
                }
            }
        }
    }
}
