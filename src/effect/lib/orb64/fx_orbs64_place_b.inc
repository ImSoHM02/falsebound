/*
 * Positions of the 64 orbs of ring 2 of the double orb ring: like fx_orbs64_place_a with ring 2's own settings,
 * without the trail, and with the orb raised by a constant 10 and the wobble of the height added to the
 * progress term.
 */
static void fx_orbs64_place_b(void* unused, FxOrb64Work* w, FxOrb64Scratch* s)
{
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f64 lift;
    f32 grow;
    f32 flat;
    f32 trig;
    f32 sin_tilt;
    f32 zero = 0.0f;

    for (i = 0; i < 64; i++) {
        progress = w->prog2[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org2[i] = s->org;
        }
        tmp = w->r2a + w->r2b * math_sin(tilt_seed);
        trig = math_sin(progress);
        tmp = trig * tmp;
        trig = math_sin(tilt_seed + 0x4000);
        lift = __fabs(trig * tmp);
        grow = w->r2b * math_sin(progress);
        sin_tilt = math_sin(tilt_seed);
        flat = 10.0f + sin_tilt * grow;
        tmp = w->r2d + w->r2e * math_sin(size_seed);
        trig = math_sin(progress);
        s->scale2[i] = w->r2c + (f32)__fabs(trig * tmp);
        s->pos2[i].x = flat * math_sin(turn_seed);
        s->pos2[i].y = (f32)lift + 40.0f * math_sin(progress);
        s->pos2[i].z = flat * math_sin(turn_seed + 0x4000);
        if (progress < 0x2000) {
            s->alpha2[i] = w->col2[3];
        } else {
            s->alpha2[i] = w->col2[3] * (0x4000 - progress) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->frame % 2 != 0) {
                s->scale2[i] *= 1.2f;
                s->alpha2[i] *= 0.7f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
