/*
 * Places the two cylinders of b117's swirl (FxSwirl4Work): 17 rings of 13 points each (a full turn in 12 steps), the
 * ring j at the height base + span * j / 16. The radii are the family's (cr + wob * sin(angle) for the outer cylinder,
 * cr + 0.7 * wob * cos(angle) for the inner one) plus kx * (1 - cos(j * phase / 16)), a flare towards the far end.
 */
static void fx_swirl_cyl_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    s32 ring_ang;
    s32 phase_c;
    s32 k;
    s32 j;
    s32 scroll;
    s32 pt_ang;
    s32 flare_ang;
    s32 flare_step;
    f32 outer_r;
    f32 span;
    f32 inner_r;
    f32 ring_y;

    phase_c = w->phase;
    scroll = -(w->scroll_rate * w->frame);
    if (phase_c > 0x4000) {
        phase_c = 0x4000;
    }
    if (phase_c < 0) {
        phase_c = 0;
    }
    flare_step = (phase_c << 14) / 16384;
    span = (s->span_y * (f32)phase_c) / 16384.0f;
    for (j = 0; j <= 16; j++) {
        ring_y = s->base_y + span * (f32)j / 16.0f;
        flare_ang = (j * flare_step) / 16;
        ring_ang = j * 0x18000;
        outer_r = w->cr + w->wob * math_sin(ring_ang / 16 + scroll) + w->kx * (1.0f - math_sin(flare_ang + 0x4000));
        inner_r = w->cr + 0.7f * w->wob * math_sin(ring_ang / 16 + scroll + 0x4000) + w->kx * (1.0f - math_sin(flare_ang + 0x4000));
        for (k = 0; k <= 12; k++) {
            pt_ang = (k * 0x10000) / 12;
            s->cylA[j][k].x = outer_r * math_sin(pt_ang);
            s->cylA[j][k].y = ring_y;
            s->cylA[j][k].z = outer_r * math_sin(pt_ang + 0x4000);
            s->cylB[j][k].x = inner_r * math_sin(pt_ang);
            s->cylB[j][k].y = ring_y;
            s->cylB[j][k].z = inner_r * math_sin(pt_ang + 0x4000);
        }
    }
}
