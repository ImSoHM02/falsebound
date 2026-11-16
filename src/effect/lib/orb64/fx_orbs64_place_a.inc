/*
 * Positions of the 64 orbs of ring 1 of the double orb ring (FxOrb64Work / FxOrb64Scratch). An orb with progress 0
 * (not started) is born at the origin of the scratch; progress is clamped to 0..0x4000. The orb is on a
 * flattened spiral: radius from a wobble of angle shape_seed, height from the progress, scale from the wobble of angle
 * size_seed and the progress; the trail point is 1.2 times further out, shifted by a fixed angle. The alpha is the
 * ring's alpha up to half progress and then fades; with `flick1` set the odd frames enlarge and dim the orbs.
 */
static void fx_orbs64_place_a(void* unused, FxOrb64Work* w, FxOrb64Scratch* s)
{
    s32 i;
    s32 shape_seed = 0x4863;
    f32 zero = 0.0f;
    f32 tmp;
    f32 lift;
    f64 wobble;
    s32 progress;
    s32 turn_seed = 0x3356;
    s32 size_seed = 0x5423;
    f32 flat;
    f32 tmp2;

    for (i = 0; i < 64; i++) {
        progress = w->prog1[i];
        if (progress <= 0) {
            progress = 0;
            w->org1[i] = s->org;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        tmp = w->r1a + w->r1b * math_sin(shape_seed);
        tmp2 = math_sin(progress);
        lift = fx_fabs(tmp2 * tmp);
        tmp = w->r1b * math_sin(progress);
        tmp2 = math_sin(shape_seed);
        tmp2 = tmp2 * tmp;
        flat = w->r1c + tmp2;
        wobble = __fabs(w->r1f * math_sin(size_seed));
        tmp = math_sin(progress);
        tmp = tmp * (w->r1e + (f32)wobble);
        s->scale1[i] = w->r1d + tmp;
        s->pos1[i].x = flat * math_sin(turn_seed);
        s->pos1[i].y = lift;
        s->pos1[i].z = flat * math_sin(turn_seed + 0x4000);
        s->trail1[i].x = 1.2f * (flat * math_sin(turn_seed + 0x4853));
        s->trail1[i].y = 1.2f * lift;
        s->trail1[i].z = 1.2f * (flat * math_sin(turn_seed + 0x8853));
        if (progress < 0x2000) {
            s->alpha1[i] = w->col1[3];
        } else {
            s->alpha1[i] = w->col1[3] * (0x4000 - progress) / 8192;
        }
        if (w->flick1 != zero) {
            if (w->frame % 2 != 0) {
                s->scale1[i] *= 1.2f;
                s->alpha1[i] *= 0.7f;
            }
        }
        size_seed += 0x4853;
        shape_seed += 0x3358;
        turn_seed += 0x5358;
    }
}
