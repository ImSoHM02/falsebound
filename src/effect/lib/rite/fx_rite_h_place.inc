/*
 * Places the five glowing helices of the rite: the five centres sit at the centre of the effect; the 25
 * angles of a turn give, for every helix, three radii (kh0, kh0 + kh1, kh0 + 2 kh1, scaled by the
 * helix progress) as x and y offsets. The alpha of a helix is full until its progress reaches 0x2000, then
 * fades.
 */
static void fx_rite_h_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 i;
    s32 k;
    s32 off;
    s32 p;
    s32 a;
    f32 sn;
    f32 cs;
    f32 f4;
    f32 f5;
    f32 z0 = 0.0f;
    f32 z1 = 1.0f;
    f32 z2 = 2.0f;
    f32 r1;
    f32 r0;
    f32 r2;

    if (w->frame % 2 != 0) {
        off = w->ph_h;
    } else {
        off = 0;
    }
    for (i = 0; i < 5; i++) {
        s->cen_h[i].x = z0;
        s->cen_h[i].y = z0;
        s->cen_h[i].z = z0;
        PSVECAdd(&w->center, &s->cen_h[i], &s->cen_h[i]);
    }
    for (k = 0; k <= 24; k++) {
        a = off + (k * 0x10000) / 24;
        sn = fn_800A99F4(a);
        cs = fn_800A99F4(a + 0x4000);
        for (i = 0; i < 5; i++) {
            p = w->prog_h[i];
            f4 = (w->kh1 * (f32)p) / 16384.0f;
            f5 = (w->kh0 * (f32)p) / 16384.0f;
            if (p < 0x2000) {
                s->alpha_h[i] = w->amax_h[i];
            } else {
                s->alpha_h[i] = (w->amax_h[i] * (0x2000 - (p - 0x2000))) / 8192;
            }
            r0 = f5 + z0 * f4;
            r1 = f5 + z1 * f4;
            r2 = f5 + z2 * f4;
            s->x_h[i][0][k] = sn * r0;
            s->y_h[i][0][k] = cs * r0;
            s->x_h[i][1][k] = sn * r1;
            s->y_h[i][1][k] = cs * r1;
            s->x_h[i][2][k] = sn * r2;
            s->y_h[i][2][k] = cs * r2;
        }
    }
}
