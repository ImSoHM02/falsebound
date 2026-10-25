/*
 * Places the two spiral helices of the rite (64 points each): the points lie on a circle of radius
 * rad_w[i] * progress (1.05 times that on even frames) at angles that advance by fixed steps per point (and
 * keep counting over the second helix), and are moved to the helix origin (the controller's position for the
 * first, the end point for the second). A helix is live from progress 0; its alpha is the effect's.
 */
static void fx_rite_w_place(FxWaveCtl* ctl, FxRiteWork* w, FxRiteScratch* s)
{
    s32 tt;
    s32 a1;
    s32 a2;
    s32 i;
    s32 k;
    s32 p;
    s32 n;
    f32 rr;
    f32 y;
    f32 x;
    f32 f;

    tt = w->spin_w * w->frame;
    a1 = tt + 0x2B8A3;
    a2 = tt + 0x407BC;
    n = 0;
    for (i = 0; i < 2; i++) {
        if (w->frame % 2 != 0) {
            rr = w->rad_w[i];
        } else {
            rr = 1.05f * w->rad_w[i];
        }
        p = w->prog_w[i];
        if (p < 0) {
            p = 0;
            s->live_w[i] = 0;
        } else {
            s->live_w[i] = 1;
        }
        if (i == 0) {
            s->org_w[i] = ctl->pos;
        } else {
            s->org_w[i] = s->dst;
        }
        for (k = 0; k < 64; k++) {
            f = (rr * (f32)p) / 16384.0f;
            y = f * fn_800A99F4(a1 + n * 0x6385);
            x = f * fn_800A99F4(a1 + n * 0x6385 + 0x4000);
            s->helix_w[i][k].x = x * fn_800A99F4(a2 + n * 0x9364);
            s->helix_w[i][k].y = y;
            s->helix_w[i][k].z = x * fn_800A99F4(a2 + n * 0x9364 + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            n++;
        }
        s->alpha_w[i] = w->amax_w;
    }
}
