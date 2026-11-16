/*
 * Places the two cylinders of the swirl: 33 rings of 13 points each (a full turn in 12 steps), the ring j at
 * the height base + span * progress * j / 32, with radii that wobble with the ring number
 * (cr + wob * sin(angle) for the outer cylinder, cr + 0.7 * wob * cos(angle) for the inner one).
 */
static void fx_swirl_cyl_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 ring_ang;
    s32 phase_c;
    s32 k;
    s32 j;
    s32 scroll;
    s32 pt_ang;
    f32 span;
    f32 outer_r;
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
    span = (s->span_y * (f32)phase_c) / 16384.0f;
    for (j = 0; j <= 32; j++) {
        ring_y = s->base_y + span * (f32)j / 32.0f;
        ring_ang = j * 0x18000;
        ring_ang = ring_ang / 32 + scroll;
        outer_r = w->cr + w->wob * math_sin(ring_ang);
        inner_r = w->cr + 0.7f * w->wob * math_sin(ring_ang + 0x4000);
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
