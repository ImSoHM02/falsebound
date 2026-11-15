/*
 * The same spiral placement for the 128 orbs of the small orb ring (variant
 * B: the state at +0x0 of the work area); when the frame counter is odd the
 * scale is multiplied by a constant.
 */
static void fx_orbs_place_b(void* unused, FxOrbWorkB* w, FxOrbScratchB* s)
{
    s32 i;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    s32 progress;
    s32 remain;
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
        if (w->frame % 2 != 0) {
            s->scale[i] *= 1.4f;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
