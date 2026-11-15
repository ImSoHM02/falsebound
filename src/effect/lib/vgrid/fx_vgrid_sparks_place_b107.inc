/*
 * b107's 128 sparks (fx_orbs_place_a round the controller's source point instead of a centre in the work area): spark i
 * sits on a sphere whose radius shrinks with its progress, scaled by the sine of the remaining progress and a wobble;
 * it fades in over the first half.
 */
static void fx_vgrid_sparks_place_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* s)
{
    s32 i;
    s32 progress;
    s32 remaining;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 radius;
    f32 pt_y;
    f32 h;
    f32 pt_xz;

    for (i = 0; i < 128; i++) {
        progress = w->sp_prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        remaining = 0x4000 - progress;
        radius = w->sp_r * math_sin(remaining);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        s->sp_size[i] = math_sin(remaining) * (w->sp_s0 + w->sp_s1 * math_sin(wob_seed));
        s->sp_pts[i].x = pt_xz * math_sin(turn_seed);
        s->sp_pts[i].y = pt_y;
        s->sp_pts[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&ctl->src, &s->sp_pts[i], &s->sp_pts[i]);
        if (progress < 0x2000) {
            s->sp_alpha[i] = w->sp_col[3] * progress / 8192;
        } else {
            s->sp_alpha[i] = w->sp_col[3];
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
