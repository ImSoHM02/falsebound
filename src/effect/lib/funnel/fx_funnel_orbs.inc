/*
 * Positions of the 128 orbs of the funnel effect (the state at +0xC6C of the
 * work area; the same spiral as fx_orbs_place_a/b). The progress prog[e] is
 * clamped to 0x4000; at or below 0 the orb's origin is set to the scratch's
 * origin. In modes 0 and 1 the orb runs backwards (phase = 0x4000 - progress). The radius
 * is kr0 + kr1 * sin(phase), the height kh0 + sin(phase) * (kh1 + kh2 * sin(size_ang)), and
 * the alpha ramps up over the first half. With `flicker` set, odd frames
 * enlarge the scale by 1.2 and dim the alpha to 0.7.
 */
static void fx_funnel_orbs(void* unused, FxFnWork* w, FxFnScratch* s)
{
    s32 orb;
    s32 progress;
    s32 phase;
    s32 turn = 0x5863;
    s32 tilt = 0x2356;
    s32 size_ang = 0x5423;
    f32 radius;
    f32 height;
    f32 ring_r;

    for (orb = 0; orb < 128; orb++) {
        progress = w->prog[orb];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            w->pos[orb] = s->origin;
            progress = 0;
        }
        if (w->mode < 2) {
            w->pos[orb] = s->origin;
            phase = 0x4000 - progress;
        } else {
            phase = progress;
        }
        radius = w->kr0 + w->kr1 * math_sin(phase);
        height = radius * math_sin(turn + 0x4000);
        ring_r = radius * math_sin(turn);
        s->scale[orb] = w->kh0 + math_sin(phase) * (w->kh1 + w->kh2 * math_sin(size_ang));
        s->pos2[orb].x = ring_r * math_sin(tilt);
        s->pos2[orb].y = height;
        s->pos2[orb].z = ring_r * math_sin(tilt + 0x4000);
        PSVECAdd(&w->pos[orb], &s->pos2[orb], &s->pos2[orb]);
        if (phase < 0x2000) {
            s->alpha[orb] = w->alpha;
        } else {
            s->alpha[orb] = w->alpha * (0x4000 - phase) / 8192;
        }
        if (w->flicker && w->frame % 2 != 0) {
            s->scale[orb] *= 1.2f;
            s->alpha[orb] *= 0.7f;
        }
        size_ang += 0x5853;
        turn += 0x2358;
        tilt += 0x5358;
    }
}
