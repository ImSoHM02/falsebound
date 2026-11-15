/*
 * Places the two spiral helices of the rite (64 points each): the points lie on a circle of radius
 * rad_w[i] * progress (1.05 times that on even frames) at angles that advance by fixed steps per point (and
 * keep counting over the second helix), and are moved to the helix origin (the controller's position for the
 * first, the end point for the second). A helix is live from progress 0; its alpha is the effect's.
 */
static void fx_rite_w_place(FxWaveCtl* ctl, FxRiteWork* w, FxRiteScratch* s)
{
    s32 spin;
    s32 turn_a;
    s32 turn_b;
    s32 i;
    s32 k;
    s32 progress;
    s32 pt_seed;
    f32 radius_w;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;

    spin = w->spin_w * w->frame;
    turn_a = spin + 0x2B8A3;
    turn_b = spin + 0x407BC;
    pt_seed = 0;
    for (i = 0; i < 2; i++) {
        if (w->frame % 2 != 0) {
            radius_w = w->rad_w[i];
        } else {
            radius_w = 1.05f * w->rad_w[i];
        }
        progress = w->prog_w[i];
        if (progress < 0) {
            progress = 0;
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
            radius = (radius_w * (f32)progress) / 16384.0f;
            pt_y = radius * math_sin(turn_a + pt_seed * 0x6385);
            pt_xz = radius * math_sin(turn_a + pt_seed * 0x6385 + 0x4000);
            s->helix_w[i][k].x = pt_xz * math_sin(turn_b + pt_seed * 0x9364);
            s->helix_w[i][k].y = pt_y;
            s->helix_w[i][k].z = pt_xz * math_sin(turn_b + pt_seed * 0x9364 + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            pt_seed++;
        }
        s->alpha_w[i] = w->amax_w;
    }
}
