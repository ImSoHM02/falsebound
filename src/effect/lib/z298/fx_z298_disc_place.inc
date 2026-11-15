/*
 * Places z298's disc at the screen centre: two rings of 17 points (a full turn in sixteenths); the inner one has radius
 * drad x dprog / 0x4000, the outer one dscale times that (its radius is kept in drad2). On odd frames both turn by
 * dphase and scale by dwob. The body is a library body for N discs instantiated for one (`drad2[1]`, the n loop).
 */
static void fx_z298_disc_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 ring_r;
    f32 wob_scale = 1.0f;
    s32 phase = 0;
    int n;
    int k;
    int j;
    s32 angle;

    if (w->frame % 2 != 0) {
        phase = w->dphase;
        wob_scale = w->dwob;
    }
    w->dcenter = s->org;
    for (n = 0; n < 1; n++) {
        ring_r = (w->drad * (f32)w->dprog) / 16384.0f;
        for (k = 0; k < 2; k++) {
            if (k != 0) {
                ring_r *= w->dscale;
                s->drad2[n] = ring_r;
            }
            ring_r *= wob_scale;
            for (j = 0; j <= 0x10; j++) {
                angle = phase + (j * 0x10000) / 16;
                s->dsn[k][j] = ring_r * math_sin(angle);
                s->dcs[k][j] = ring_r * math_sin(angle + 0x4000);
            }
        }
    }
}
