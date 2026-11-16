/*
 * Places the 16 rings of 16 points of the swirl (ring C): point k of ring j lies on a circle round the axis at
 * the radius sin(progress) * (kc1 + |kc0 * sin(wobble_ang)|), at a height that adds a wave of the progress progress, and is
 * pushed in z by kc5 * sin(1.7 progress); the glow size is kc3 + |kc2 * sin(angle)|. The ring's alpha is full until
 * p reaches 0x3000, then fades out.
 */
static void fx_swirl_c_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 j;
    s32 k;
    s32 tilt_ang;
    s32 angle;
    s32 progress;
    s32 wobble_ang = 0x423;
    f32 tilt_rate = 1.7f;
    f64 wobble;
    f32 radius;
    f32 tilt_z;
    f32 lift;

    for (j = 0; j < 16; j++) {
        progress = w->progC[j];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        tilt_ang = (s32)(tilt_rate * (f32)progress);
        for (k = 0; k < 16; k++) {
            angle = (k * 0x10000) / 16 + j * 0x7538;
            wobble = __fabs(w->kc[2] * math_sin(angle));
            s->sizeC[j][k] = w->kc[3] + (f32)wobble;
            wobble = __fabs(w->kc[0] * math_sin(wobble_ang));
            radius = math_sin(progress);
            radius = radius * (w->kc[1] + (f32)wobble);
            lift = w->kc[0] * math_sin(progress);
            s->ringC[j][k].x = radius * math_sin(angle);
            s->ringC[j][k].y = s->base_y + (s->span_y + (lift * math_sin(wobble_ang) + w->kc[4] * math_sin(progress)));
            tilt_z = w->kc[5] * math_sin(tilt_ang);
            s->ringC[j][k].z = radius * math_sin(angle + 0x4000) - tilt_z;
            wobble_ang += 0x1853;
        }
        if (progress < 0x3000) {
            s->alphaC[j] = w->amaxC;
        } else {
            s->alphaC[j] = (w->amaxC * (0x4000 - progress)) / 4096;
        }
    }
}
