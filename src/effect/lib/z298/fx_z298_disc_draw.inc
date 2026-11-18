/*
 * Draws z298's disc: the inner ring as eight fans of three rim points round the centre (centre in dcol0, rim in
 * dcol1), then the band between the inner and the outer ring as 16 quads that fade to alpha 0 outwards. A one-vertex
 * prim is set up and never drawn. The one-pass n loop is a loop over the bands between consecutive rings (dsn[n],
 * dsn[n + 1]; one band here).
 */
static void fx_z298_disc_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadCP quad;
    FxPrim1 dead;
    int k;
    int j;
    int n;
    GfxOT* ot;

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
    quad.hdr.vtx_prog = 0x9B9B9B9B;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (n = 0; n < 1; n++) {
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                quad.v[0].color.r = w->dcol0[0];
                quad.v[0].color.g = w->dcol0[1];
                quad.v[0].color.b = w->dcol0[2];
                quad.v[0].color.a = w->dcol0[3];
                quad.v[1].color.r = w->dcol1[0];
                quad.v[1].color.g = w->dcol1[1];
                quad.v[1].color.b = w->dcol1[2];
                quad.v[1].color.a = w->dcol1[3];
                quad.v[2].color.r = w->dcol1[0];
                quad.v[2].color.g = w->dcol1[1];
                quad.v[2].color.b = w->dcol1[2];
                quad.v[2].color.a = w->dcol1[3];
                quad.v[3].color.r = w->dcol1[0];
                quad.v[3].color.g = w->dcol1[1];
                quad.v[3].color.b = w->dcol1[2];
                quad.v[3].color.a = w->dcol1[3];
                for (j = 0; j < 16; j += 2) {
                    quad.v[0].pos = w->dcenter;
                    quad.v[1].pos = w->dcenter;
                    quad.v[2].pos = w->dcenter;
                    quad.v[3].pos = w->dcenter;
                    quad.v[1].pos.x = quad.v[1].pos.x + s->dsn[n][j];
                    quad.v[1].pos.y = quad.v[1].pos.y + s->dcs[n][j];
                    quad.v[2].pos.x = quad.v[2].pos.x + s->dsn[n][j + 1];
                    quad.v[2].pos.y = quad.v[2].pos.y + s->dcs[n][j + 1];
                    quad.v[3].pos.x = quad.v[3].pos.x + s->dsn[n][j + 2];
                    quad.v[3].pos.y = quad.v[3].pos.y + s->dcs[n][j + 2];
                    gfx_submit(&quad.hdr, ot, 0);
                }
            } else {
                quad.v[0].color.r = w->dcol1[0];
                quad.v[0].color.g = w->dcol1[1];
                quad.v[0].color.b = w->dcol1[2];
                quad.v[0].color.a = w->dcol1[3];
                quad.v[1].color.r = w->dcol1[0];
                quad.v[1].color.g = w->dcol1[1];
                quad.v[1].color.b = w->dcol1[2];
                quad.v[1].color.a = w->dcol1[3];
                quad.v[2].color.r = w->dcol1[0];
                quad.v[2].color.g = w->dcol1[1];
                quad.v[2].color.b = w->dcol1[2];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->dcol1[0];
                quad.v[3].color.g = w->dcol1[1];
                quad.v[3].color.b = w->dcol1[2];
                quad.v[3].color.a = 0;
                for (j = 0; j < 16; j++) {
                    quad.v[0].pos = w->dcenter;
                    quad.v[1].pos = w->dcenter;
                    quad.v[2].pos = w->dcenter;
                    quad.v[3].pos = w->dcenter;
                    quad.v[0].pos.x = quad.v[0].pos.x + s->dsn[n][j];
                    quad.v[0].pos.y = quad.v[0].pos.y + s->dcs[n][j];
                    quad.v[1].pos.x = quad.v[1].pos.x + s->dsn[n][j + 1];
                    quad.v[1].pos.y = quad.v[1].pos.y + s->dcs[n][j + 1];
                    quad.v[2].pos.x = quad.v[2].pos.x + s->dsn[n + 1][j + 1];
                    quad.v[2].pos.y = quad.v[2].pos.y + s->dcs[n + 1][j + 1];
                    quad.v[3].pos.x = quad.v[3].pos.x + s->dsn[n + 1][j];
                    quad.v[3].pos.y = quad.v[3].pos.y + s->dcs[n + 1][j];
                    gfx_submit(&quad.hdr, ot, 0);
                }
            }
        }
    }
}
