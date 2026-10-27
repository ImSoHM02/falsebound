/*
 * Places z298's disc at the screen centre: two rings of 17 points (a full turn in sixteenths); the inner one has radius
 * drad x dprog / 0x4000, the outer one dscale times that (its radius is kept in drad2). On odd frames both turn by
 * dphase and scale by dwob. The body is a library body for N discs instantiated for one (`drad2[1]`, the n loop): the
 * target computes &drad2[n] (`addis r26,r5,1`) in the n preheader beside the ring IV.
 */
static void fx_z298_disc_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 r;
    f32 sc = 1.0f;
    s32 ofs = 0;
    int n;
    int k;
    int j;
    s32 a;

    if (w->frame % 2 != 0) {
        ofs = w->dphase;
        sc = w->dwob;
    }
    w->dcenter = s->org;
    for (n = 0; n < 1; n++) {
        r = (w->drad * (f32)w->dprog) / 16384.0f;
        for (k = 0; k < 2; k++) {
            if (k != 0) {
                r *= w->dscale;
                s->drad2[n] = r;
            }
            r *= sc;
            for (j = 0; j <= 0x10; j++) {
                a = ofs + (j * 0x10000) / 16;
                s->dsn[k][j] = r * math_sin(a);
                s->dcs[k][j] = r * math_sin(a + 0x4000);
            }
        }
    }
}
