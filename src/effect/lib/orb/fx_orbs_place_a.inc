/*
 * Positions of the 128 orbs of the large orb ring (variant A: the state at
 * +0x330 of the work area). Each orb has a progress value (0..0x4000, clamped)
 * that moves it from the centre outwards on a spiral: the angles advance by
 * fixed steps per orb, the radius follows the sine of the remaining progress
 * and wobbles; the position is stored relative to the centre. Its scale is
 * sin(remaining) times the wobbling height, and its alpha ramps up over the
 * first half of the progress.
 */
static void fx_orbs_place_a(void* unused, FxOrbWorkA* w, FxOrbScratchA* s)
{
    s32 i;
    s32 progress;
    s32 remain;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 dist;
    f32 lift;
    f32 h;
    f32 flat;

    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        remain = 0x4000 - progress;
        dist = w->radius * math_sin(remain);
        lift = dist * math_sin(tilt_seed + 0x4000);
        flat = dist * math_sin(tilt_seed);
        s->scale[i] = math_sin(remain) * (w->height + w->wobble * math_sin(size_seed));
        s->pos[i].x = flat * math_sin(turn_seed);
        s->pos[i].y = lift;
        s->pos[i].z = flat * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->center, &s->pos[i], &s->pos[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->alpha * progress / 8192;
        } else {
            s->alpha[i] = w->alpha;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
