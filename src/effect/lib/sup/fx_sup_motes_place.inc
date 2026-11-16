/*
 * Places the 60 sparkles of the support aura (z261, fn_41_25E4). Sparkle i rises with its progress (clamped to
 * 0..0x4000, remaining = 0x4000 - progress): its radius is `(10 + mrad * sin(remaining)) * cos(..) + mrad2`, its height
 * the absolute value of that radius times a sine, and it turns round the target at `mspin * frame` plus a wobble of
 * `frame * |mwob * sin(..)|`. Size `msize + sin(remaining) * (mgrow + |mwsize * sin(..)|)` times the model size; alpha
 * the sparkle colour's alpha, fading out over the second half. On odd frames every sparkle is 1.5 times larger at half
 * the alpha (the twinkle). The three angle sequences per sparkle are counters whose steps grow every sparkle (seeded by
 * the current target's number).
 */
static void fx_sup_motes_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    f64 mote_y;
    f64 size_wob;
    f32 radius;
    s32 spin;
    s32 progress;
    s32 wob_step;
    s32 elev_step;
    s32 turn_step;
    s32 i;
    s32 remaining;
    s32 elev_seed;
    s32 turn_seed;
    s32 wob_seed;
    u8 alpha0;

    alpha0 = w->mc[3] * w->level / 16384;
    elev_seed = (w->cur + 1) * 0x5863;
    turn_seed = (w->cur + 5) * 0x2356;
    wob_seed = (w->cur + 7) * 0x5423;
    for (i = 0, wob_step = 0x5853, elev_step = 0x2358, turn_step = 0x5358; i < 60; i++, wob_step += 0x3358, elev_step += 0x2358, turn_step += 0x1358) {
        progress = w->mprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remaining = 0x4000 - progress;
        spin = (s32)((f32)(w->mspin * w->frame) + (f32)w->frame * (f32)fx_fabs((f32)w->mwob * math_sin(wob_seed)));
        radius = 10.0f + w->mrad * math_sin(remaining);
        mote_y = fx_fabs(radius * math_sin(elev_seed));
        radius = (radius + w->mrad2) * math_sin(elev_seed + 0x4000);
        spin = turn_seed + spin;
        s->mpos[i].x = radius * math_sin(spin);
        s->mpos[i].y = mote_y;
        s->mpos[i].z = radius * math_sin(spin + 0x4000);
        size_wob = fx_fabs(w->mwsize * math_sin(wob_seed));
        radius = math_sin(remaining);
        radius = radius * (w->mgrow + (f32)size_wob);
        s->msz[i] = w->msize + radius;
        s->msz[i] = s->msz[i] * w->size;
        if (remaining < 0x2000) {
            s->ma[i] = w->mc[3];
        } else {
            s->ma[i] = alpha0 * (0x4000 - remaining) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->msz[i] *= 1.5f;
            s->ma[i] /= 2;
        }
        wob_seed += wob_step;
        elev_seed += elev_step;
        turn_seed += turn_step;
    }
}
