/*
 * Places the 32 rings of 16 points of b117's swirl (ring B, FxSwirl4Work): as fx_swirl_b_place, but the radius also
 * grows by kx * (1 - cos(progress)) of the ring's own progress.
 */
static void fx_swirl_b_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    s32 j;
    s32 progress;
    s32 k;
    s32 angle;
    s32 flare_ang;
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
        flare_ang = (progress << 14) / 16384;
        for (k = 0; k < 16; k++) {
            angle = (k * 0x10000) / 16 + j * 0x7538;
            wobble = fx_fabs(w->kb[2] * math_sin(angle));
            s->sizeB[j][k] = w->kb[3] + (f32)wobble;
            wobble = fx_fabs(w->kb[0] * math_sin(wobble_ang));
            radius = w->kb[1] + (f32)wobble + w->kx * (1.0f - math_sin(flare_ang + 0x4000));
            s->ringB[j][k].x = radius * math_sin(angle);
            s->ringB[j][k].y = ring_y;
            s->ringB[j][k].z = radius * math_sin(angle + 0x4000);
            wobble_ang += 0x453;
        }
    }
}
