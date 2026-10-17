/*
 * Places z298's disc at the screen centre: two rings of 17 points (a full turn in sixteenths); the inner one has radius
 * drad x dprog / 0x4000, the outer one dscale times that (its radius is kept in drad2). On odd frames both turn by
 * dphase and scale by dwob.
 */
static void fx_z298_disc_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 r;
    f32 sc = 1.0f;
    s32 ofs = 0;
    s32 a;
    int k;
    int j;

    if (w->frame % 2 != 0) {
        ofs = w->dphase;
        sc = w->dwob;
    }
    w->dcenter = s->org;
    r = (w->drad * (f32)w->dprog) / 16384.0f;
    for (k = 0; k < 2; k++) {
        if (k != 0) {
            r *= w->dscale;
            s->drad2 = r;
        }
        r *= sc;
        for (j = 0; j <= 0x10; j++) {
            a = ofs + (j * 0x10000) / 16;
            s->dsn[k][j] = r * fn_800A99F4(a);
            s->dcs[k][j] = r * fn_800A99F4(a + 0x4000);
        }
    }
}
