/*
 * Places the 32 rings of 16 points of the swirl (ring B): ring j at the height base + span * progress[j] /
 * 16384, point k at the radius kb1 + |kb0 * sin(wobble_ang)| round the axis at the angle k / 16 of a turn (turned
 * by 0x7538 per ring), with the glow size kb3 + |kb2 * sin(angle)|.
 */
static void fx_swirl_b_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 progress;
    s32 j;
    s32 k;
    s32 angle;
    s32 wobble_ang = 0x423;
    f32 ring_y;
    f32 radius;
    f64 wobble;

    for (j = 0; j < 32; j++) {
        progress = w->progB[j];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        ring_y = s->base_y + (s->span_y * (f32)progress) / 16384.0f;
        for (k = 0; k < 16; k++) {
            angle = (k * 0x10000) / 16 + j * 0x7538;
            wobble = __fabs(w->kb[2] * math_sin(angle));
            s->sizeB[j][k] = w->kb[3] + (f32)wobble;
            wobble = __fabs(w->kb[0] * math_sin(wobble_ang));
            radius = w->kb[1] + (f32)wobble;
            s->ringB[j][k].x = radius * math_sin(angle);
            s->ringB[j][k].y = ring_y;
            s->ringB[j][k].z = radius * math_sin(angle + 0x4000);
            wobble_ang += 0x453;
        }
    }
}
