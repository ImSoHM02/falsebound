/*
 * Places the 48 sparkles of the healing aura (z273, fn_46_1F28). Sparkle i rises with its progress progress (clamped to
 * 0..0x4000) to `mheight * progress / 0x4000`, at the radius `mrad + |mrad2 * sin(..)|`, turning round the target at
 * `mspin * frame` plus a wobble of `frame * |mwob * sin(..)|`. Size `msize + sin(progress) * (mgrow + |mwsize *
 * sin(..)|)`, alpha the sparkle colour's alpha fading over the second half. On odd frames 1.5 times larger at half the
 * alpha.
 */
static void fx_heal_motes_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f64 size_wob;
    f32 mote_y;
    f32 radius;
    s32 spin;
    s32 turn_step;
    s32 i;
    s32 progress;
    s32 rad_seed;
    s32 turn_seed;
    s32 wob_seed;
    u8 alpha0;

    alpha0 = w->mc[3] * w->level / 16384;
    rad_seed = 0x5863;
    turn_seed = 0x2356;
    wob_seed = 0x5423;
    for (i = 0, turn_step = 0x5358; i < 48; i++, turn_step += 0x1358, wob_seed += 0x5853, rad_seed += 0x2358) {
        progress = w->mprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        spin = (s32)((f32)(w->mspin * w->frame) + (f32)w->frame * (f32)fx_fabs((f32)w->mwob * math_sin(wob_seed)));
        mote_y = (w->mheight * (f32)progress) / 16384.0f;
        radius = w->mrad + (f32)fx_fabs(w->mrad2 * math_sin(rad_seed));
        spin = turn_seed + spin;
        s->mpos[i].x = radius * math_sin(spin);
        s->mpos[i].y = mote_y;
        s->mpos[i].z = radius * math_sin(spin + 0x4000);
        size_wob = fx_fabs(w->mwsize * math_sin(wob_seed));
        radius = math_sin(progress);
        radius = radius * (w->mgrow + (f32)size_wob);
        s->msz[i] = w->msize + radius;
        if (progress < 0x2000) {
            s->ma[i] = w->mc[3];
        } else {
            s->ma[i] = alpha0 * (0x4000 - progress) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->msz[i] *= 1.5f;
            s->ma[i] /= 2;
        }
        turn_seed += turn_step;
    }
}
