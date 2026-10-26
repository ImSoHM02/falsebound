/*
 * Draws z298's disc: the inner ring as eight fans of three rim points round the centre (centre in dcol0, rim in
 * dcol1), then the band between the inner and the outer ring as 16 quads that fade to alpha 0 outwards. A one-vertex
 * prim is set up and never drawn. The one-pass n loop is a loop over the bands between consecutive rings (dsn[n],
 * dsn[n + 1]; one band here); with n in the address the j walkers start from one copy of s, as in the target.
 */
static void fx_z298_disc_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadCP q;
    FxPrim1 p2;
    int k;
    int j;
    int n;
    GfxOT* ot;

    ot = gfx_get_ot();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9B;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (n = 0; n < 1; n++) {
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                q.v[0].color.r = w->dcol0[0];
                q.v[0].color.g = w->dcol0[1];
                q.v[0].color.b = w->dcol0[2];
                q.v[0].color.a = w->dcol0[3];
                q.v[1].color.r = w->dcol1[0];
                q.v[1].color.g = w->dcol1[1];
                q.v[1].color.b = w->dcol1[2];
                q.v[1].color.a = w->dcol1[3];
                q.v[2].color.r = w->dcol1[0];
                q.v[2].color.g = w->dcol1[1];
                q.v[2].color.b = w->dcol1[2];
                q.v[2].color.a = w->dcol1[3];
                q.v[3].color.r = w->dcol1[0];
                q.v[3].color.g = w->dcol1[1];
                q.v[3].color.b = w->dcol1[2];
                q.v[3].color.a = w->dcol1[3];
                for (j = 0; j < 16; j += 2) {
                    q.v[0].pos = w->dcenter;
                    q.v[1].pos = w->dcenter;
                    q.v[2].pos = w->dcenter;
                    q.v[3].pos = w->dcenter;
                    q.v[1].pos.x = q.v[1].pos.x + s->dsn[n][j];
                    q.v[1].pos.y = q.v[1].pos.y + s->dcs[n][j];
                    q.v[2].pos.x = q.v[2].pos.x + s->dsn[n][j + 1];
                    q.v[2].pos.y = q.v[2].pos.y + s->dcs[n][j + 1];
                    q.v[3].pos.x = q.v[3].pos.x + s->dsn[n][j + 2];
                    q.v[3].pos.y = q.v[3].pos.y + s->dcs[n][j + 2];
                    gfx_submit(&q.hdr, ot, 0);
                }
            } else {
                q.v[0].color.r = w->dcol1[0];
                q.v[0].color.g = w->dcol1[1];
                q.v[0].color.b = w->dcol1[2];
                q.v[0].color.a = w->dcol1[3];
                q.v[1].color.r = w->dcol1[0];
                q.v[1].color.g = w->dcol1[1];
                q.v[1].color.b = w->dcol1[2];
                q.v[1].color.a = w->dcol1[3];
                q.v[2].color.r = w->dcol1[0];
                q.v[2].color.g = w->dcol1[1];
                q.v[2].color.b = w->dcol1[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->dcol1[0];
                q.v[3].color.g = w->dcol1[1];
                q.v[3].color.b = w->dcol1[2];
                q.v[3].color.a = 0;
                for (j = 0; j < 16; j++) {
                    q.v[0].pos = w->dcenter;
                    q.v[1].pos = w->dcenter;
                    q.v[2].pos = w->dcenter;
                    q.v[3].pos = w->dcenter;
                    q.v[0].pos.x = q.v[0].pos.x + s->dsn[n][j];
                    q.v[0].pos.y = q.v[0].pos.y + s->dcs[n][j];
                    q.v[1].pos.x = q.v[1].pos.x + s->dsn[n][j + 1];
                    q.v[1].pos.y = q.v[1].pos.y + s->dcs[n][j + 1];
                    q.v[2].pos.x = q.v[2].pos.x + s->dsn[n + 1][j + 1];
                    q.v[2].pos.y = q.v[2].pos.y + s->dcs[n + 1][j + 1];
                    q.v[3].pos.x = q.v[3].pos.x + s->dsn[n + 1][j];
                    q.v[3].pos.y = q.v[3].pos.y + s->dcs[n + 1][j];
                    gfx_submit(&q.hdr, ot, 0);
                }
            }
        }
    }
}
